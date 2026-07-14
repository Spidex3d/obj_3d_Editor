#version 460
in vec3 vFragPos;
in vec3 vNormal;
in vec2 vTexCoord;

uniform sampler2D myTexture;
uniform vec3 u_ambient;

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 color;
    float cutoffCos;
    int enabled;
};

uniform SpotLight u_spotLights[8];

uniform int u_selected;
uniform vec3 u_highlightColor;

out vec4 FragColor;

void main() {
    vec3 albedo = texture(myTexture, vTexCoord).rgb;

    // simple ambient
    vec3 color = albedo * u_ambient;

    vec3 N = normalize(vNormal);
    vec3 viewDir = normalize(-vFragPos);

    for (int i = 0; i < 8; ++i) {
        if (u_spotLights[i].enabled == 0) continue;
        vec3 L = normalize(u_spotLights[i].position - vFragPos);
        float NdotL = max(dot(N, L), 0.0);
        float spotFactor = dot(normalize(-u_spotLights[i].direction), L);
        if (spotFactor >= u_spotLights[i].cutoffCos) {
            color += albedo * u_spotLights[i].color * NdotL;
        }
    }

    // apply selection highlight
    vec3 finalColor = color;
    if (u_selected == 1) {
        float highlightMix = 0.35;
        finalColor = mix(finalColor, u_highlightColor, highlightMix);
    }

    FragColor = vec4(finalColor, 1.0);
}
