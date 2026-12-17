#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D albedoMap;
    vec3 albedo;
    bool hasAlbedoMap;

    sampler2D normalMap;
    bool hasNormalMap;

    sampler2D roughnessMap;
    float roughness;
    bool hasRoughnessMap;

    sampler2D aoMap;
    bool hasAoMap;

    float metallic;
};

struct Light {
    int type;
    vec3 direction;
    vec3 position;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float intensity;
    float range;
    float innerCutoff;
    float outerCutoff;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 viewPos;
uniform Material material;
const int MAX_LIGHTS = 8;
uniform Light lights[MAX_LIGHTS];
uniform int lightCount;

const float PI = 3.14159265359;

// Tangent frame from screen-space derivatives, so no tangent vertex attribute is needed.
mat3 computeTBN(vec3 N, vec3 p, vec2 uv) {
    vec3 dp1 = dFdx(p);
    vec3 dp2 = dFdy(p);
    vec2 duv1 = dFdx(uv);
    vec2 duv2 = dFdy(uv);

    vec3 dp2perp = cross(dp2, N);
    vec3 dp1perp = cross(N, dp1);
    vec3 T = dp2perp * duv1.x + dp1perp * duv2.x;
    vec3 B = dp2perp * duv1.y + dp1perp * duv2.y;

    float invMax = inversesqrt(max(dot(T, T), dot(B, B)));
    return mat3(T * invMax, B * invMax, N);
}

float distributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float denom = NdotH2 * (a2 - 1.0) + 1.0;
    return a2 / max(PI * denom * denom, 0.0001);
}

float geometrySchlickGGX(float NdotV, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotV / max(NdotV * (1.0 - k) + k, 0.0001);
}

float geometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    return geometrySchlickGGX(NdotV, roughness) *
           geometrySchlickGGX(NdotL, roughness);
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

vec3 acesToneMap(vec3 x) {
    return clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), 0.0, 1.0);
}

void main() {
    vec3 albedo = material.albedo;
    if (material.hasAlbedoMap)
        albedo *= pow(texture(material.albedoMap, TexCoords).rgb, vec3(2.2));

    float roughness = material.roughness;
    if (material.hasRoughnessMap)
        roughness *= texture(material.roughnessMap, TexCoords).r;
    roughness = clamp(roughness, 0.04, 1.0);

    float ao = 1.0;
    if (material.hasAoMap)
        ao = texture(material.aoMap, TexCoords).r;

    vec3 N = normalize(Normal);
    if (material.hasNormalMap) {
        vec3 tangentNormal = texture(material.normalMap, TexCoords).xyz * 2.0 - 1.0;
        N = normalize(computeTBN(N, FragPos, TexCoords) * tangentNormal);
    }

    vec3 V = normalize(viewPos - FragPos);
    vec3 F0 = mix(vec3(0.04), albedo, material.metallic);

    // Cheap environment approximation: hemisphere gradient + Fresnel reflection.
    vec3 R = reflect(-V, N);
    vec3 skyReflection = mix(vec3(0.03, 0.035, 0.05),
                             vec3(0.22, 0.28, 0.42),
                             clamp(R.y * 0.5 + 0.5, 0.0, 1.0));
    vec3 Fenv = fresnelSchlick(max(dot(N, V), 0.0), F0);
    vec3 ambient = (1.0 - material.metallic) * albedo * ao * vec3(0.05, 0.06, 0.08)
                 + skyReflection * Fenv * ao * (1.0 - roughness * 0.75);
    vec3 Lo = vec3(0.0);

    for (int i = 0; i < lightCount; ++i) {
        Light light = lights[i];
        vec3 L;
        float attenuation = light.intensity;

        if (light.type == 0) {
            L = normalize(-light.direction);
        } else {
            vec3 toLight = light.position - FragPos;
            float distanceToLight = length(toLight);
            L = distanceToLight > 0.0
                ? toLight / distanceToLight
                : vec3(0.0, 1.0, 0.0);

            float rangeFade = clamp(1.0 - distanceToLight / light.range, 0.0, 1.0);
            attenuation *= rangeFade * rangeFade;

            if (light.type == 2) {
                vec3 fragmentToLight = normalize(FragPos - light.position);
                float theta = dot(fragmentToLight, normalize(light.direction));
                float innerCos = cos(radians(light.innerCutoff));
                float outerCos = cos(radians(light.outerCutoff));
                float coneFactor = clamp(
                    (theta - outerCos) / max(innerCos - outerCos, 0.001),
                    0.0, 1.0);
                attenuation *= coneFactor;
            }
        }

        vec3 radiance = light.diffuse * attenuation;

        float NdotL = max(dot(N, L), 0.0);
        if (NdotL <= 0.0)
            continue;

        vec3 H = normalize(V + L);
        float NDF = distributionGGX(N, H, roughness);
        float G = geometrySmith(N, V, L, roughness);
        vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

        vec3 kS = F;
        vec3 kD = (1.0 - kS) * (1.0 - material.metallic);

        vec3 numerator = NDF * G * F;
        float denominator = max(4.0 * max(dot(N, V), 0.0) * NdotL, 0.001);
        vec3 specular = numerator / denominator;

        Lo += (kD * albedo / PI + specular) * radiance * NdotL;
    }

    vec3 color = ambient + Lo;
    color = acesToneMap(color * 1.1);
    color = pow(color, vec3(1.0 / 2.2));
    FragColor = vec4(color, 1.0);
}
