#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform sampler2D sourceTex;
uniform float time;
uniform vec2 resolution;
uniform float grainStrength;
uniform float vignetteStrength;
uniform float saturation;
uniform vec3 tint;
uniform float gradeStrength;
uniform float ditherLevels;

float hash(vec2 p) {
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

float Bayer2(vec2 a) {
    a = floor(a);
    return fract(a.x / 2.0 + a.y * a.y * 0.75);
}

float Bayer4(vec2 a) {
    return Bayer2(0.5 * a) * 0.25 + Bayer2(a);
}

void main() {
    vec2 centered = vUV - 0.5;
    float radius = length(centered * vec2(1.10, 1.0));

    // Aberração cromática leve nas bordas, intensificada pela vinheta.
    vec2 radial = normalize(centered + vec2(0.0001));
    float ca = smoothstep(0.22, 0.78, radius) * 0.0025;
    float r = texture(sourceTex, vUV + radial * ca).r;
    float g = texture(sourceTex, vUV).g;
    float b = texture(sourceTex, vUV - radial * ca).b;
    vec3 color = vec3(r, g, b);

    // Bloom discreto: amplia apenas regiões claras próximas às lâmpadas.
    vec3 highlights = max(color - vec3(0.52), vec3(0.0));
    vec3 blurred = highlights * 0.40;
    blurred += texture(sourceTex, vUV + vec2(0.004, 0.0)).rgb * 0.12;
    blurred += texture(sourceTex, vUV - vec2(0.004, 0.0)).rgb * 0.12;
    blurred += texture(sourceTex, vUV + vec2(0.0, 0.004)).rgb * 0.12;
    blurred += texture(sourceTex, vUV - vec2(0.0, 0.004)).rgb * 0.12;
    color += max(blurred - vec3(0.30), vec3(0.0)) * 0.28;

    float luma = dot(color, vec3(0.299, 0.587, 0.114));
    vec3 graded = mix(vec3(luma), color, saturation);
    graded *= mix(vec3(1.0), tint, gradeStrength);
    graded *= 0.96;
    graded *= 1.04;

    // Vinheta assimétrica, como um objetivo sujo e desgastado.
    vec2 lensOffset = centered * vec2(1.18, 1.05);
    lensOffset.x -= 0.018 * sin(vUV.y * 8.0);
    float vig = smoothstep(0.30, 0.84, length(lensOffset));
    graded *= 1.0 - vignetteStrength * vig;

    // Ruído não uniforme e poeira analógica.
    vec2 seed = vUV * resolution;
    seed += vec2(fract(time * 11.7), fract(time * 4.1)) * 130.0;
    float grain = hash(seed) - 0.5;
    float dust = hash(floor(seed * 0.18)) - 0.5;
    float scan = sin(vUV.y * resolution.y * 3.1415926) * 0.018;
    graded += grain * grainStrength;
    graded -= scan;
    graded += dust * grainStrength * 0.35;

    // Poeira suspensa em pontos aleatórios, suavizada para não parecer efeito digital.
    vec2 particleUv = vUV * resolution / 160.0;
    particleUv.y += time * 0.012;
    vec2 particleCell = floor(particleUv);
    vec2 particleLocal = fract(particleUv);
    float particleSeed = hash(particleCell);
    vec2 particlePos = vec2(hash(particleCell + 4.1), hash(particleCell + 7.7));
    float particle = smoothstep(0.012, 0.0, length(particleLocal - particlePos)) * step(0.94, particleSeed);
    graded += particle * 0.22 * (1.0 - smoothstep(0.65, 1.0, radius));

    if (ditherLevels > 0.0) {
        graded = floor(graded * ditherLevels + Bayer4(vUV * resolution)) / ditherLevels;
    }

    FragColor = vec4(clamp(graded, 0.0, 1.0), 1.0);
}