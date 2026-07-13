# Assignment 3: Pipeline and Shading

Rasterizes a textured, shaded 3D model (the `spot` cow) into a 700x700 frame buffer, driving
per-fragment shading through a pluggable shader pipeline: Blinn-Phong lighting, texture mapping
with bilinear filtering, bump mapping, and displacement mapping.

## Implementation

* `rasterize_triangle(const Triangle& t, const std::array<Vector3f, 3>& view_pos)` in `rasterizer.cpp`:

  Iterates over the triangle's screen-space bounding box; for each pixel inside the triangle,
  computes barycentric weights, does a perspective-correct interpolation of depth, color, normal,
  texture coordinates, and view-space position, then builds a `fragment_shader_payload` and calls
  the active fragment shader to get the pixel's final color, updating the z-buffer on a depth pass.

* `phong_fragment_shader` in `main.cpp`:

  Blinn-Phong shading with ambient, diffuse, and specular terms accumulated per light, using the
  half-vector `h = normalize(l + v)` and attenuating each light's intensity by inverse-square
  distance.

* `texture_fragment_shader` in `main.cpp`:

  Same Blinn-Phong model as above, but `kd` is sampled from the texture at the fragment's UV
  coordinates (via `getColorBilinear`) instead of using the interpolated vertex color.

* `Texture::getColorBilinear(float u, float v)` in `Texture.cpp`:

  Bilinear texture filtering: samples the four texel neighbors around `(u, v)` and blends them by
  the fractional offset, avoiding the blocky look of nearest-neighbor sampling (`getColor`).

* `bump_fragment_shader` in `main.cpp`:

  Perturbs the surface normal using a height map: builds a TBN basis from the interpolated normal,
  estimates the height-map gradient `(dU, dV)` via finite differences, and replaces the normal with
  the perturbed `TBN * (-dU, -dV, 1)` — geometry is untouched, only shading normals change.

* `displacement_fragment_shader` in `main.cpp`:

  Same TBN/gradient computation as bump mapping, but also pushes the fragment's shading position
  along the normal by `kn * h(u, v)` before evaluating Blinn-Phong lighting, so the surface itself
  appears displaced, not just shaded differently.

## Run

Modify the path in `CMakeLists.txt`, then

```shell
mkdir build
cd build
cmake ..

make
./Rasterizer                            # real-time display, phong shading (a/d to rotate, Esc to quit)
./Rasterizer output.png                 # default (phong) shader, single frame to output.png
./Rasterizer output.png texture         # texture shader
./Rasterizer output.png normal          # normal shader
./Rasterizer output.png phong           # phong shader
./Rasterizer output.png bump            # bump mapping shader
./Rasterizer output.png displacement    # displacement mapping shader
```

## Results

| Normal | Phong | Texture | Bump | Displacement |
| :---: | :---: | :---: | :---: | :---: |
| ![normal](images/output-normal.png) | ![phong](images/output-phong.png) | ![texture](images/output-texture.png) | ![bump](images/output-bump.png) | ![displacement](images/output-displacement.png) |

### Nearest vs. bilinear texture filtering

A crop around the cow's face (eyes and the white/tan boundary) makes the difference visible:
nearest-neighbor sampling (`getColor`) leaves a stair-stepped edge where texels change color,
while bilinear sampling (`getColorBilinear`) blends between the four nearest texels, smoothing
those transitions.

| | Texture (nearest) | Texture (bilinear) |
| :---: | :---: | :---: |
| Full | ![texture-nearest](images/output-texture.png) | ![texture-bilinear](images/output-texture-bilinear.png) |
| Face detail | ![texture-nearest-detail](images/output-texture-detail-face.png) | ![texture-bilinear-detail](images/output-texture-bilinear-detail-face.png) |

### Rock model

Swapping `obj_path`/`Loader.LoadFile` in `main.cpp` to `models/rock/rock.obj` (with `rock.png` as
its texture) runs the same shader pipeline against a different mesh:

| Normal | Phong | Texture | Bump | Displacement |
| :---: | :---: | :---: | :---: | :---: |
| ![rock-normal](images/rock-normal.png) | ![rock-phong](images/rock-phong.png) | ![rock-texture](images/rock-texture.png) | ![rock-bump](images/rock-bump.png) | ![rock-displacement](images/rock-displacement.png) |
