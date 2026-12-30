# Custom display shaders

Open **F1 → Display → Custom shader**. Paste a path or drop a fragment
file onto the game with the panel open. Select **Load / Reload** to apply
it. Edit the file and select the same button to compile your changes.
**Clear** returns to your previous CRT or unfiltered display.

Try [warm.frag](../resources/shaders/warm.frag), a small color adjustment.
You can keep the shader anywhere, including a folder named `shaders` next
to the game. From the repository root, run this command after building.

```sh
./build/cpp/eb_cpp --shader "cpp/resources/shaders/warm.frag"
```

Relative paths start at the current working directory. The desktop app saves
the absolute path with your display preferences. Keep the file there across
launches. Use `--no-shader` to clear the selection from the command line,
or `--no-config` to try a shader without changing saved preferences.

Only one custom shader runs at a time. It replaces the built-in CRT filter
and runs on the game viewport before the control panel and menus. Integer
scaling and black borders still work. A missing file or a compiler, linker,
or uniform error leaves the game running with your previous CRT setting.
Check the Display tab or terminal for details. Fix the file and reload, or
clear the selection to stop retrying it on startup.

## Writing a shader

Use a single OpenGL GLSL 1.20 fragment shader in a plain text file up to
1 MiB. Choose files you trust. The host supplies a vertex shader, a texture
and the following values. A fragment shader can omit inputs it does not use.

| Name | GLSL declaration | Meaning |
| --- | --- | --- |
| `UV` | `varying vec2 UV` | Normalized game coordinates, top left at (0, 0). |
| `Image` | `uniform sampler2D Image` | Game texture on texture unit zero. |
| `DirectScene` | `uniform bool DirectScene` | True when the texture is a bottom-up copy of the rendered viewport. |
| `RasterSize` | `uniform vec2 RasterSize` | Game canvas width and height, for example 398 × 224 at 16:9. |
| `OutputSize` | `uniform vec2 OutputSize` | Width and height of the game viewport in drawable pixels, excluding borders and the menu bar. |

The renderer can switch between a completed game picture and a direct scene
during play. A completed picture uses the native canvas resolution and
nearest sampling. Direct scenes use the full output resolution and linear
sampling. Flip the texture coordinate vertically for direct scenes, as in
this grayscale example.

```glsl
#version 120
uniform sampler2D Image;
uniform bool DirectScene;
varying vec2 UV;

void main() {
    vec2 p = UV;
    if (DirectScene) p.y = 1.0 - p.y;
    vec3 color = texture2D(Image, p).rgb;
    float gray = dot(color, vec3(0.299, 0.587, 0.114));
    gl_FragColor = vec4(vec3(gray), 1.0);
}
```

For a larger example, see the [built-in CRT shader](../resources/shaders/crt_oled.frag).
This interface supports one fragment pass. Preset files, multipass chains,
separate vertex programs and external textures are unsupported.
