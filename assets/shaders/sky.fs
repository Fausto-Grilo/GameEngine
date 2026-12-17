#version 330 core
in vec2 UV;
out vec4 FragColor;

void main() {
    vec3 top = vec3(0.012, 0.018, 0.045);
    vec3 horizon = vec3(0.10, 0.13, 0.24);
    vec3 ground = vec3(0.02, 0.022, 0.035);

    vec3 color = mix(ground, horizon, smoothstep(0.15, 0.52, UV.y));
    color = mix(color, top, smoothstep(0.35, 0.65, UV.y));

    // Warm glow near the horizon centre.
    float glow = exp(-pow((UV.x - 0.5) * 2.2, 2.0))
               * smoothstep(0.45, 0.6, UV.y)
               * smoothstep(0.75, 0.58, UV.y);
    color += vec3(0.35, 0.22, 0.12) * glow * 0.5;

    // Vignette.
    vec2 d = UV - 0.5;
    color *= 1.0 - dot(d, d) * 0.8;

    FragColor = vec4(pow(color, vec3(1.0 / 2.2)), 1.0);
}
