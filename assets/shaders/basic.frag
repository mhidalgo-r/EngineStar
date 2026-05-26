#version 330 core

in vec3 vNormal;
in vec3 vFragPos;

uniform vec3 uColor;
uniform vec3 uLightPos;
uniform vec3 uViewPos;

out vec4 FragColor;

void main()
{
    // Ambient
    float ambientStrength = 0.15;
    vec3 ambient = ambientStrength * vec3(1.0);

    // Diffuse
    vec3 norm     = normalize(vNormal);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    float diff    = max(dot(norm, lightDir), 0.0);
    vec3 diffuse  = diff * vec3(1.0);

    // Specular
    float specularStrength = 0.5;
    vec3 viewDir    = normalize(uViewPos - vFragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec      = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular   = specularStrength * spec * vec3(1.0);

    vec3 result = (ambient + diffuse + specular) * uColor;
    FragColor   = vec4(result, 1.0);
}