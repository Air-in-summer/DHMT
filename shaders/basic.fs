#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLightSpace;

uniform vec3 objectColor;
uniform vec3 u_lightPos;
uniform vec3 u_viewPos;
uniform vec3 u_lightColor;
uniform sampler2D texture1;
uniform sampler2D shadowMap;
uniform bool useTexture;
uniform bool useLighting;
uniform float u_ambientStrength;

// Point lights for lanterns
#define MAX_POINT_LIGHTS 24
uniform int numPointLights;
uniform vec3 pointLightPositions[MAX_POINT_LIGHTS];
uniform vec3 pointLightColors[MAX_POINT_LIGHTS];
uniform float pointLightIntensity;  // Global intensity multiplier

float ShadowCalculation(vec4 fragPosLightSpace)
{
    // Perform perspective divide
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    // Transform to [0,1] range
    projCoords = projCoords * 0.5 + 0.5;
    // Get closest depth value from light's perspective
    float closestDepth = texture(shadowMap, projCoords.xy).r;
    // Get depth of current fragment from light's perspective
    float currentDepth = projCoords.z;
    
    // Dynamic bias based on surface angle to light
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(u_lightPos - FragPos);
    float bias = max(0.002 * (1.0 - dot(norm, lightDir)), 0.0005);
    
    // PCF (Percentage-Closer Filtering) for softer shadows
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
    
    // Keep shadow at 0.0 when outside far plane
    if(projCoords.z > 1.0)
        shadow = 0.0;
    
    return shadow;
}

vec3 CalculatePointLight(int index, vec3 norm, vec3 viewDir)
{
    vec3 lightPos = pointLightPositions[index];
    vec3 lightColor = pointLightColors[index];
    
    // Calculate distance and attenuation
    vec3 lightDir = lightPos - FragPos;
    float distance = length(lightDir);
    lightDir = normalize(lightDir);
    
    // Larger range: weaker attenuation for more visible light
    // Range ~100m, slower falloff
    float attenuation = 1.0 / (1.0 + 0.045 * distance + 0.0075 * distance * distance);
    
    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    // Specular (soft)
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16);
    vec3 specular = 0.3 * spec * lightColor;
    
    return (diffuse + specular) * attenuation * pointLightIntensity;
}

void main()
{
    // Ambient
    vec3 ambient = u_ambientStrength * u_lightColor;
    
    // Diffuse (main directional light)
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(u_lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * u_lightColor;
    
    // Specular (main directional light)
    float specularStrength = 0.5;
    vec3 viewDir = normalize(u_viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * u_lightColor;
    
    // Calculate shadow
    float shadow = ShadowCalculation(FragPosLightSpace);
    
    // Get base color (texture combined with object color tint)
    vec3 baseColor = objectColor;
    if (useTexture) {
        baseColor *= texture(texture1, TexCoords).rgb;
    }
    
    if (useLighting) {
        // Main directional light with shadow
        vec3 lighting = ambient + (1.0 - shadow) * (diffuse + specular);
        
        // Add point lights (no shadows for performance)
        for(int i = 0; i < numPointLights; i++) {
            lighting += CalculatePointLight(i, norm, viewDir);
        }
        
        vec3 result = lighting * baseColor;
        FragColor = vec4(result, 1.0);
    } else {
        FragColor = vec4(baseColor, 1.0);
    }
}

