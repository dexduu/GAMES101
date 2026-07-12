# Assignment 1: Rotation and Projection

Renders a single triangle as a wireframe, rotated around an arbitrary axis and viewed through a
perspective projection, using Bresenham's line algorithm for rasterizing the triangle's edges.

## Implementation

* `get_model_matrix(float rotation_angle)` in `main.cpp`:

  Builds the model matrix that rotates the triangle around the Z axis by `rotation_angle` degrees.

* `get_rotation(Vector3f axis, float angle)` in `main.cpp`:

  Builds the model matrix that rotates the triangle around an arbitrary `axis` by `angle` degrees,
  using Rodrigues' rotation formula. Used interactively (press `c` to enter a custom axis) instead
  of `get_model_matrix`.

* `get_projection_matrix(float eye_fov, float aspect_ratio, float zNear, float zFar)` in `main.cpp`:

  Builds the perspective projection matrix from the given field of view, aspect ratio, and near/far
  clipping planes, by first squashing the perspective frustum into an orthographic one
  (`persp2ortho`) and then mapping that orthographic box to canonical view volume (`ortho`).

## Run

```shell
mkdir build
cd build
cmake ..

make
./Rasterizer                    # real-time display; a/d rotate around Z, c sets a custom axis
./Rasterizer -r 20 image.png    # generate the result rotated 20 degrees to image.png
```

## Results

| 0 degrees | 45 degrees | 90 degrees |
| :---: | :---: | :---: |
| ![image-0](images/image-0.png) | ![image-45](images/image-45.png) | ![image-90](images/image-90.png) |