# Assignment 4: Bezier Curve

Draws a Bezier curve interactively: click `NUM_CONTROL_POINTS` points in a 700x700 window, then
renders the curve through de Casteljau's algorithm, with an optional anti-aliased stroke.

## Implementation


* `recursive_bezier(const std::vector<cv::Point2f>& control_points, float t)` in `main.cpp`:

  De Casteljau's algorithm: repeatedly lerps between each pair of consecutive points by `t` until
  a single point remains. Unlike `naive_bezier`, this works for any number of control points, not
  just 4.

* `bezier(const std::vector<cv::Point2f>& control_points, cv::Mat& window, bool anti_aliasing)` in
  `main.cpp`:

  Steps `t` from 0 to 1, calling `recursive_bezier` at each step and plotting into the green
  channel. With `anti_aliasing` on, each sample point is splatted across its 4 neighboring pixel
  centers weighted by inverse distance instead of writing a single hard pixel, softening the
  curve's edge.

## Run

```shell
mkdir build
cd build
cmake ..

make
./BezierCurve    # click NUM_CONTROL_POINTS times; the curve draws automatically once you do
```

## Results

### 4 control points: naive vs. de Casteljau

The closed-form cubic formula (red) and de Casteljau's algorithm (green) draw the exact same
curve for 4 points; overlaid they read as yellow.

| De Casteljau only | Naive + de Casteljau overlaid |
| :---: | :---: |
| ![bezier_curve](images/bezier_curve.png) | ![bezier_curve_with_native](images/bezier_curve_with_native.png) |

### Anti-aliasing

A crop of the curve's left arm, upscaled 4x, shows the hard pixel staircase without
anti-aliasing versus the softened, intensity-blended edge with it.

| | No anti-aliasing | Anti-aliasing |
| :---: | :---: | :---: |
| Full | ![bezier_curve](images/bezier_curve.png) | ![bezier_curve_anti_aliasing](images/bezier_curve_anti_aliasing.png) |
| Detail | ![bezier_curve-detail](images/bezier_curve-detail.png) | ![bezier_curve_anti_aliasing-detail](images/bezier_curve_anti_aliasing-detail.png) |

### Higher-order curves

Since `recursive_bezier` isn't limited to 4 points, bumping `NUM_CONTROL_POINTS` up (here, 10)
draws a higher-order Bezier curve through de Casteljau's algorithm without any other code changes.

![bezier_curve_10_points](images/bezier_curve_10_points.png)