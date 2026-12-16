#version 330 core
out vec4 FragColor;

struct Material {
    vec3 ambient;
    sampler2D diffuse;
    vec3 diffuseColor;
    bool hasDiffuseTexture;
    sampler2D specular;    
    vec3 specularValue;
    bool hasSpecularTexture;
    float shininess;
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

void main()
{
    vec3 albedo = material.diffuseColor;
    if (material.hasDiffuseTexture)
        albedo *= texture(material.diffuse, TexCoords).rgb;

    vec3 specularAlbedo = material.specularValue;
    if (material.hasSpecularTexture)
        specularAlbedo *= texture(material.specular, TexCoords).rgb;

    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 result = vec3(0.0);

    for (int i = 0; i < lightCount; ++i) {
        Light light = lights[i];
        vec3 lightDir;
        float attenuation = light.intensity;

        if (light.type == 0) {
            lightDir = normalize(-light.direction);
        } else {
            vec3 toLight = light.position - FragPos;
            float distanceToLight = length(toLight);
            lightDir = normalize(toLight);

            float rangeFade = clamp(1.0 - distanceToLight / light.range, 0.0, 1.0);
            attenuation *= rangeFade * rangeFade;

            if (light.type == 2) {
                vec3 fragmentToLight = normalize(FragPos - light.position);
                float theta = dot(fragmentToLight, normalize(light.direction));
                float innerCos = cos(radians(light.innerCutoff));
                float outerCos = cos(radians(light.outerCutoff));
                float coneFactor = clamp((theta - outerCos) / max(innerCos - outerCos, 0.001), 0.0, 1.0);
                attenuation *= coneFactor;
            }
        }

        float diff = max(dot(norm, lightDir), 0.0);
        vec3 ambient = light.ambient * material.ambient * albedo;
        vec3 diffuse = light.diffuse * diff * attenuation * albedo;

        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
        vec3 specular = light.specular * spec * attenuation * specularAlbedo;

        result += ambient + diffuse + specular;
    }
    FragColor = vec4(result, 1.0);
} 