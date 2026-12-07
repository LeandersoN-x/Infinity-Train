#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform sampler2D sceneColor;
uniform sampler2D sceneDepth;

uniform float nearPlane;
uniform float farPlane;
uniform float fogDensity;
uniform float fogStart;
uniform vec3 fogColor;

float linearizeDepth(float depth) {
    float z = depth * 2.0 - 1.0;
    return (2.0 * nearPlane * farPlane) / (farPlane + nearPlane - z * (farPlane - nearPlane));
}

void main() {
    vec3 color = texture(sceneColor, vUV).rgb;
    float depth = texture(sceneDepth, vUV).r;

    float dist = linearizeDepth(depth);
    float d = max(dist - fogStart, 0.0) * fogDensity;
    float fog = 1.0 - exp(-d * d);

    // Fundo sem geometria recebe a neblina completa.
    if (depth >= 0.99999) {
        fog = 1.0;
    }

    // Mistura a cena com uma cor uniforme conforme distância e profundidade.
    FragColor = vec4(mix(color, fogColor, clamp(fog, 0.0, 1.0)), 1.0);
}