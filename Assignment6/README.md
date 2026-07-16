# Assignment 6: Bounding Volume Hierarchy

Accelerates ray-scene intersection for a 35,000-triangle bunny mesh by building a BVH over its
triangles and traversing it per ray, instead of testing every triangle for every ray.

## Implementation

* `BVHAccel::getIntersection(node, ray)` in `BVH.cpp`:

  Recursively traverses the tree: first rejects the node if the ray misses its bounding box
  (`node->bounds.IntersectP`), then either tests the primitive directly at a leaf or recurses into
  both children and keeps the closer of the two hits (by `distance`). Children are always both
  visited when the ray hits the node's box, since one side's bounding box gives no lower bound on
  the other's hit distance.

* `Bounds3::IntersectP(ray, invDir, dirIsNeg)` in `Bounds3.hpp`:

  Slab test against the box's three axis pairs: computes `t_min`/`t_max` for each axis as
  `(pMin - origin) * invDir` and `(pMax - origin) * invDir`, swapping the pair when the ray travels
  in the negative direction on that axis (`dirIsNeg`) so `t_min` always precedes `t_max`. The box is
  hit when the largest of the three `t_min`s is less than the smallest of the three `t_max`s, and
  that overlap doesn't lie entirely behind the ray origin (`t_exit >= 0`).

* `Triangle::getIntersection(ray)` in `Triangle.hpp`:

  Möller–Trumbore ray-triangle intersection using the triangle's precomputed edges `e1`, `e2`:
  solves for barycentric `u, v` and ray parameter `t` via Cramer's rule, culls back-facing hits
  (`dot(ray.direction, normal) > 0`) and near-parallel rays (`|det| < EPSILON`), and rejects `(u,
  v)` outside the triangle before filling in the `Intersection` (hit point, normal, distance,
  material).

The BVH itself (`recursiveBuild`, splitting on the longest axis of the centroid bounds at the
median) was provided.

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

The Stanford bunny (`models/bunny/bunny.obj`, ~35k triangles) rendered with two point lights,
each triangle's intersection resolved by descending only the BVH branches whose bounding box the
ray actually enters.