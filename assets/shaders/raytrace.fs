#version 330 core
out vec4 FragColor;

in vec2 UV;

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

uniform vec3 viewPos;
uniform mat4 invView;
uniform mat4 invProjection;
uniform int maxBounces;
uniform float exposure;
uniform float gamma;

const int MAX_LIGHTS = 8;
uniform Light lights[MAX_LIGHTS];
uniform int lightCount;

const float PI = 3.14159265359;
const float FLOOR_Y = -1.45;
const int SPHERE_COUNT = 6;
const int FLOOR_MATERIAL = SPHERE_COUNT;

// Test rig: mirror, gold, brushed copper, matte ceramic, dark chrome, emissive orb.
const vec3 SPHERE_CENTERS[SPHERE_COUNT] = vec3[SPHERE_COUNT](
    vec3(-2.7, -0.55, 0.6),
    vec3(-0.9, -0.65, 0.7),
    vec3( 0.9, -0.55, 0.6),
    vec3( 2.7, -0.85, 0.5),
    vec3( 0.0,  0.45, 1.6),
    vec3(-1.7,  0.55, -0.9)
);
const float SPHERE_RADII[SPHERE_COUNT] = float[SPHERE_COUNT](0.9, 0.8, 0.9, 0.6, 0.4, 0.25);

const vec3 MATERIAL_ALBEDO[SPHERE_COUNT + 1] = vec3[SPHERE_COUNT + 1](
    vec3(0.95, 0.96, 1.0),
    vec3(1.0, 0.72, 0.32),
    vec3(0.95, 0.48, 0.32),
    vec3(0.88, 0.90, 0.94),
    vec3(0.14, 0.18, 0.24),
    vec3(0.02, 0.02, 0.02),
    vec3(0.05, 0.055, 0.07)
);
const float MATERIAL_METALLIC[SPHERE_COUNT + 1] = float[SPHERE_COUNT + 1](1.0, 1.0, 1.0, 0.0, 1.0, 0.0, 0.1);
const float MATERIAL_ROUGHNESS[SPHERE_COUNT + 1] = float[SPHERE_COUNT + 1](0.01, 0.08, 0.4, 0.6, 0.05, 1.0, 0.18);
const vec3 MATERIAL_EMISSION[SPHERE_COUNT + 1] = vec3[SPHERE_COUNT + 1](
    vec3(0.0),
    vec3(0.0),
    vec3(0.0),
    vec3(0.0),
    vec3(0.0),
    vec3(0.25, 1.4, 1.8),
    vec3(0.0)
);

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

vec3 skyColor(vec3 rd) {
    vec3 top = vec3(0.012, 0.018, 0.045);
    vec3 horizon = vec3(0.10, 0.13, 0.24);
    vec3 ground = vec3(0.02, 0.022, 0.035);

    float y = clamp(rd.y, -1.0, 1.0);
    vec3 color = mix(ground, horizon, smoothstep(-0.15, 0.05, y));
    color = mix(color, top, smoothstep(0.05, 0.7, y));

    float glow = pow(clamp(1.0 - abs(y), 0.0, 1.0), 6.0);
    color += vec3(0.35, 0.22, 0.12) * glow * 0.5;
    return color;
}

float hitSphere(vec3 ro, vec3 rd, vec3 center, float radius) {
    vec3 oc = ro - center;
    float b = dot(oc, rd);
    float c = dot(oc, oc) - radius * radius;
    float h = b * b - c;
    if (h < 0.0)
        return -1.0;
    float t = -b - sqrt(h);
    return t > 0.001 ? t : -1.0;
}

float hitFloor(vec3 ro, vec3 rd) {
    if (rd.y >= -0.0001)
        return -1.0;
    float t = (FLOOR_Y - ro.y) / rd.y;
    return t > 0.001 ? t : -1.0;
}

float traceScene(vec3 ro, vec3 rd, out int materialId) {
    float closest = 1e20;
    materialId = -1;

    for (int i = 0; i < SPHERE_COUNT; ++i) {
        float t = hitSphere(ro, rd, SPHERE_CENTERS[i], SPHERE_RADII[i]);
        if (t > 0.0 && t < closest) {
            closest = t;
            materialId = i;
        }
    }

    float floorT = hitFloor(ro, rd);
    if (floorT > 0.0 && floorT < closest) {
        closest = floorT;
        materialId = FLOOR_MATERIAL;
    }

    return materialId >= 0 ? closest : -1.0;
}

vec3 hitNormal(vec3 hitPos, int materialId) {
    if (materialId == FLOOR_MATERIAL)
        return vec3(0.0, 1.0, 0.0);
    return normalize(hitPos - SPHERE_CENTERS[materialId]);
}

bool occluded(vec3 origin, vec3 dir, float maxDist) {
    for (int i = 0; i < SPHERE_COUNT; ++i) {
        float t = hitSphere(origin, dir, SPHERE_CENTERS[i], SPHERE_RADII[i]);
        if (t > 0.001 && t < maxDist)
            return true;
    }

    float floorT = hitFloor(origin, dir);
    return floorT > 0.001 && floorT < maxDist;
}

vec3 shadeDirect(vec3 hitPos, vec3 N, vec3 V, vec3 albedo, float metallic, float roughness) {
    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    float NdotV = max(dot(N, V), 0.001);
    vec3 Lo = vec3(0.0);

    for (int i = 0; i < lightCount && i < MAX_LIGHTS; ++i) {
        Light light = lights[i];
        vec3 L;
        float maxDist = 1e6;
        float attenuation = light.intensity;

        if (light.type == 0) {
            L = normalize(-light.direction);
        } else {
            vec3 toLight = light.position - hitPos;
            float d = length(toLight);
            L = d > 0.0 ? toLight / d : vec3(0.0, 1.0, 0.0);
            maxDist = max(d - 0.01, 0.0);

            float rangeFade = clamp(1.0 - d / max(light.range, 0.001), 0.0, 1.0);
            attenuation *= rangeFade * rangeFade;

            if (light.type == 2) {
                vec3 fragmentToLight = normalize(hitPos - light.position);
                float theta = dot(fragmentToLight, normalize(light.direction));
                float innerCos = cos(radians(light.innerCutoff));
                float outerCos = cos(radians(light.outerCutoff));
                attenuation *= clamp((theta - outerCos) / max(innerCos - outerCos, 0.0001), 0.0, 1.0);
            }
        }

        if (attenuation <= 0.0)
            continue;

        float NdotL = dot(N, L);
        if (NdotL <= 0.0)
            continue;

        if (occluded(hitPos + N * 0.002, L, maxDist))
            continue;

        vec3 H = normalize(V + L);
        vec3 radiance = light.diffuse * attenuation;
        float NDF = distributionGGX(N, H, roughness);
        float G = geometrySmith(N, V, L, roughness);
        vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

        vec3 specular = (NDF * G * F) / max(4.0 * NdotV * NdotL, 0.001);
        vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
        Lo += (kD * albedo / PI + specular) * radiance * NdotL;
    }

    vec3 ambient = albedo * (1.0 - metallic) * vec3(0.04, 0.05, 0.08);
    return Lo + ambient;
}

// GLSL has no recursion, so bounces are done in a loop with a throughput weight.
vec3 trace(vec3 ro, vec3 rd) {
    vec3 color = vec3(0.0);
    vec3 throughput = vec3(1.0);

    for (int bounce = 0; bounce <= maxBounces; ++bounce) {
        int materialId;
        float t = traceScene(ro, rd, materialId);
        if (materialId < 0) {
            color += throughput * skyColor(rd);
            break;
        }

        vec3 hitPos = ro + rd * t;
        vec3 N = hitNormal(hitPos, materialId);
        vec3 V = -rd;
        if (dot(N, V) < 0.0)
            N = -N;

        vec3 albedo = MATERIAL_ALBEDO[materialId];
        if (materialId == FLOOR_MATERIAL) {
            float checker = mod(floor(hitPos.x) + floor(hitPos.z), 2.0);
            albedo = mix(vec3(0.035, 0.04, 0.055), vec3(0.18, 0.2, 0.24), checker);
        }
        float metallic = MATERIAL_METALLIC[materialId];
        float roughness = clamp(MATERIAL_ROUGHNESS[materialId], 0.04, 1.0);

        color += throughput * MATERIAL_EMISSION[materialId];
        color += throughput * shadeDirect(hitPos, N, V, albedo, metallic, roughness);

        if (bounce == maxBounces)
            break;

        vec3 F0 = mix(vec3(0.04), albedo, metallic);
        float NdotV = max(dot(N, V), 0.0);
        vec3 F = fresnelSchlick(NdotV, F0);
        throughput *= F * (1.0 - roughness * 0.85);
        if (max(throughput.r, max(throughput.g, throughput.b)) < 0.01)
            break;

        ro = hitPos + N * 0.002;
        rd = reflect(rd, N);
    }

    return color;
}

void main() {
    vec2 ndc = UV * 2.0 - 1.0;
    vec4 viewRay = invProjection * vec4(ndc, -1.0, 1.0);
    viewRay = vec4(viewRay.xy, -1.0, 0.0);
    vec3 rd = normalize((invView * viewRay).xyz);

    vec3 color = trace(viewPos, rd);
    color *= exposure;
    color = acesToneMap(color);
    color = pow(color, vec3(1.0 / gamma));
    FragColor = vec4(color, 1.0);
}
