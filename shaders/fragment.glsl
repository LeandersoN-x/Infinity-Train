#version 330 core

in vec3 vPosition;
in vec3 vNormal;
in vec3 vColor;
in vec2 vUV;
in float vMaterial;

out vec4 FragColor;

const int MAX_LIGHTS = 6;
const int MATERIAL_GLASS = 8;
const int MATERIAL_EMISSIVE = 9;

uniform sampler2D atlas;
uniform vec4 tileRect[12];
uniform vec4 materialParams[12];

uniform vec3 viewPos;
uniform vec3 lightPos[MAX_LIGHTS];
uniform vec3 lightColor[MAX_LIGHTS];
uniform float lightAttenuation;
uniform float ambientLevel;
uniform float time;

// Texturiza materiais, calcula luzes, vidro, emissão e oclusão da cena.
void main() {
    int material = clamp(int(vMaterial + 0.5), 0, 11);
    vec3 N = normalize(vNormal);
    vec3 V = normalize(viewPos - vPosition);

    if (material == MATERIAL_GLASS) {
        float fresnel = pow(1.0 - max(dot(N, V), 0.0), 3.0);
        vec3 tint = vColor * 0.18 + vec3(0.004, 0.006, 0.007);

        float verticalStreak = pow(1.0 - abs(fract(vUV.y * 6.0 + vPosition.z * 0.08) - 0.5) * 2.0, 12.0);
        float grimeBand = smoothstep(0.62, 0.92, fract(vUV.x * 5.0 + vPosition.z * 0.05));
        tint = mix(tint, vec3(0.012, 0.014, 0.013), verticalStreak * 0.20 + grimeBand * 0.08);

        float reflection = pow(max(dot(reflect(-V, N), normalize(vec3(0.1, 1.0, -0.3))), 0.0), 40.0);
        tint += reflection * vec3(0.08, 0.09, 0.08);

        float alpha = clamp(0.92 + fresnel * 0.08, 0.0, 1.0);
        FragColor = vec4(tint + fresnel * 0.035, alpha);
        return;
    }

    if (material == MATERIAL_EMISSIVE) {
        float deepPulse = sin(time * 7.3 + vPosition.z * 0.9);
        float hum = sin(time * 31.0 + vPosition.x * 2.0);
        float dropout = smoothstep(0.985, 1.0, sin(time * 0.39));
        float flicker = 0.72 + 0.10 * deepPulse + 0.06 * hum - dropout * 0.48;
        float deadLamp = vPosition.z < -6.2 ? 0.14 : 1.0;
        flicker = clamp(flicker, 0.22, 0.95) * deadLamp;
        FragColor = vec4(vColor * 1.85 * flicker, 1.0);
        return;
    }

    vec4 rect = tileRect[material];
    vec3 texel = texture(atlas, rect.xy + fract(vUV) * rect.zw).rgb;
    vec4 params = materialParams[material];

    vec3 albedo = vColor * texel * 1.8 * params.z;

    float specAmount = params.x;
    float shininess = max(params.y, 1.0);

    vec3 diffuseLight = vec3(0.0);
    vec3 specularLight = vec3(0.0);

    // Micro-relevo procedural baseado na textura do atlas.
    float heightX = texture(atlas, rect.xy + fract(vUV + vec2(0.002, 0.0)) * rect.zw).r;
    float heightY = texture(atlas, rect.xy + fract(vUV + vec2(0.0, 0.002)) * rect.zw).r;
    vec3 perturbation = normalize(vec3(heightX - texel.r, heightY - texel.r, 0.018));
    N = normalize(N + perturbation * smoothstep(0.0, 0.7, params.x));

    for (int i = 0; i < MAX_LIGHTS; ++i) {
        vec3 toLight = lightPos[i] - vPosition;
        float dist2 = dot(toLight, toLight);
        vec3 L = toLight * inversesqrt(max(dist2, 1e-4));
        float att = 1.0 / (1.0 + lightAttenuation * dist2);

        float diff = max(dot(N, L), 0.0);
        vec3 H = normalize(L + V);
        float spec = pow(max(dot(N, H), 0.0), shininess) * specAmount;

        diffuseLight += lightColor[i] * diff * att;
        specularLight += lightColor[i] * spec * att;
    }

    if (material == 4) {
        float reflection = pow(max(dot(reflect(-V, N), normalize(vec3(0.0, 1.0, -0.25))), 0.0), 18.0);
        float wet = smoothstep(0.68, 0.92, texel.r);
        specularLight += vec3(0.10, 0.11, 0.095) * reflection * wet;
    }

    vec3 color = albedo * (vec3(ambientLevel) + diffuseLight) + specularLight;

    // Oclusão suave simulada onde superfícies encontram piso e laterais.
    float floorOcclusion = smoothstep(0.0, 0.42, vPosition.y);
    float wallOcclusion = smoothstep(1.55, 2.05, abs(vPosition.x));
    float contactShadow = mix(0.58, 1.0, floorOcclusion);
    contactShadow *= mix(0.82, 1.0, wallOcclusion);
    color *= contactShadow;

    // Contraste suave preserva sombras profundas sem apagar detalhes.
    color = mix(color, pow(max(color, vec3(0.0)), vec3(1.12)), 0.18);

    color = color * 1.1;
    color = color / (color + vec3(1.0));

    // Gamma leve para equilibrar os tons
    color = pow(color, vec3(1.0 / 2.0));

    FragColor = vec4(color, 1.0);
}