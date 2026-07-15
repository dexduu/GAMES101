# Assignment 5: Whitted-Style Ray Tracing

Ray-traces a simple scene (a diffuse sphere, a glass sphere, and a checkerboard plane) into a
1280x960 PPM image, implementing primary ray generation and ray-triangle intersection; the
recursive Whitted-style shading (reflection, refraction via Fresnel, Phong shading, shadow rays)
was provided.

## Implementation

* `Renderer::Render(const Scene& scene)` in `Renderer.cpp`:

  For each pixel `(i, j)`, maps it to a point on the image plane in camera space: `x` and `y` are
  computed from the pixel's center in NDC space (`[0, 1]`), remapped to `[-1, 1]`, scaled by
  `tan(fov / 2)`, and `x` further scaled by the image's aspect ratio to account for a non-square
  viewport. The primary ray is then `normalize({x, y, -1})` shot from the eye at the origin.

* `rayTriangleIntersect(v0, v1, v2, orig, dir, tnear, u, v)` in `Triangle.hpp`:

  Möller–Trumbore ray-triangle intersection: solves for the barycentric coordinates `u, v` and
  ray parameter `t` simultaneously via Cramer's rule, using edge vectors `e1 = v1 - v0`,
  `e2 = v2 - v0` and the cross products `s1 = dir x e2`, `s2 = s x e1` (`s = orig - v0`). Returns a
  hit only if `t > 0` and `(u, v)` lies inside the triangle (`u, v >= 0`, `u + v <= 1`).

## Run

```shell
mkdir build
cd build
cmake ..

make
./RayTracing    # renders binary.ppm in the working directory
```

## Results

![output](images/output.png)

The glass sphere (`REFLECTION_AND_REFRACTION`) shows both a refracted view of the checkerboard
floor through it and a reflection of the matte sphere on its surface, blended by the Fresnel
term; the matte sphere and floor (`DIFFUSE_AND_GLOSSY`) are lit by Phong shading with shadows cast
by the two point lights.