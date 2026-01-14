#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in mat3 TBN;
in vec4 FragPosLightSpace;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_normal1;
uniform sampler2D shadowMap;

uniform bool hasNormalMap;
uniform bool hasTexture;

uniform vec3 objectColor;
uniform float materialShininess;
uniform float materialSpecular;

uniform vec3 lightDir;
uniform vec3 lightColor;
uniform float lightIntensity;
uniform vec3 viewPos; 

float ShadowCalculation(vec4 fragPosLightSpace, vec3 normal, vec3 lightDir)
{
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;

    if(projCoords.z > 1.0)
        return 0.0;

    float currentDepth = projCoords.z;
    float bias = max(0.05 * (1.0 - dot(normal, lightDir)), 0.005);
    
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r; 
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
        }    
    }
    shadow /= 9.0;
    
    return shadow;
}

void main()
{
    vec3 norm;
    if (hasNormalMap) {
        norm = texture(texture_normal1, TexCoords).rgb;
        norm = norm * 2.0 - 1.0;   
        norm = normalize(TBN * norm); 
    } else {
        norm = normalize(Normal);
    }

    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * lightColor;
    
    vec3 lightDirection = normalize(-lightDir); 
    
    float diff = max(dot(norm, lightDirection), 0.0);
    vec3 diffuse = diff * lightColor * lightIntensity;
    
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 halfwayDir = normalize(lightDirection + viewDir); 
    
    float spec = 0.0;
    if(diff > 0.0) 
    {
        spec = pow(max(dot(norm, halfwayDir), 0.0), materialShininess);
    }
    vec3 specular = vec3(materialSpecular) * spec * lightIntensity; 
    
    float shadow = ShadowCalculation(FragPosLightSpace, norm, lightDirection);
    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * objectColor;

    vec4 texColor = vec4(1.0);
    if (hasTexture) {
        texColor = texture(texture_diffuse1, TexCoords);
        if(texColor.a < 0.1) discard;
    }

    vec3 result = lighting * texColor.rgb;
    FragColor = vec4(result, 1.0);
}
