# Assignment 2: Z-Buffering and Super Sampling

Rasterizes two overlapping triangles into a 700x700 frame buffer using bounding-box triangle
rasterization, a per-sample depth buffer for visibility (z-buffering), and NxN super-sampling
anti-aliasing (SSAA) to reduce jagged edges.

## Implementation

* `insideTriangle(float x, float y, const Vector3f* _v)` in `rasterizer.cpp`:

  Checks whether the given point (x, y) is inside the triangle formed by `_v[0]`, `_v[1]`, `_v[2]`,
  using the sign of the cross product along each edge.

* `rasterize_triangle(const Triangle& t)` in `rasterizer.cpp`:

  Performs screen-space rasterization for the given triangle: iterates over its bounding box,
  takes `ssaa x ssaa` sub-pixel samples per pixel, and for each sample inside the triangle
  interpolates depth (with perspective-correct barycentric weights) and updates the sample's
  color/depth buffer if it passes the z-test. The final pixel color is the average of its
  sub-samples, resolved in `frame_buffer()`.

## Run

Modify the path in `CMakeLists.txt`, then

```shell
mkdir build
cd build
cmake ..

make
./Rasterizer		# real-time display
./Rasterizer image.png	# generate the result to image.png
./Rasterizer image-4x.png 4 #generate the result with 4x super sampling
```

## Results

Detail crops are cropped and nearest-neighbor upscaled around two points along the shared edge
where the green and blue triangles sit directly next to each other, to make the anti-aliasing
effect visible pixel-by-pixel: no SSAA leaves a hard staircase on the green/blue boundary, while
increasing sample counts blend it into progressively smoother intermediate-colored steps.

| | No super sampling | 2x super sampling | 4x super sampling | 8x super sampling |
| :---: | :---: | :---: | :---: | :---: |
| Original | ![image](images/image.png) | ![image-2x](images/image-2x.png) | ![image-4x](images/image-4x.png) | ![image-8x](images/image-8x.png) |
| Detail A | ![image-detail-a](images/image-detail-a.png) | ![image-2x-detail-a](images/image-2x-detail-a.png) | ![image-4x-detail-a](images/image-4x-detail-a.png) | ![image-8x-detail-a](images/image-8x-detail-a.png) |
| Detail B | ![image-detail-b](images/image-detail-b.png) | ![image-2x-detail-b](images/image-2x-detail-b.png) | ![image-4x-detail-b](images/image-4x-detail-b.png) | ![image-8x-detail-b](images/image-8x-detail-b.png) |

