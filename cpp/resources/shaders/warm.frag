#version 120
// A small color adjustment example for both presentation paths.
uniform sampler2D Image;
uniform bool DirectScene;
varying vec2 UV;

void main() {
    vec2 p = UV;
    if (DirectScene) p.y = 1.0 - p.y;
    vec3 color = texture2D(Image, p).rgb;
    gl_FragColor = vec4(color * vec3(1.0, 0.94, 0.83), 1.0);
}
