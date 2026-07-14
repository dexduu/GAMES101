#include <chrono>
#include <iostream>
#include <opencv2/opencv.hpp>

constexpr size_t NUM_CONTROL_POINTS = 4;

std::vector<cv::Point2f> control_points;

void mouse_handler(int event, int x, int y, int flags, void *userdata)
{
    if (event == cv::EVENT_LBUTTONDOWN && control_points.size() < NUM_CONTROL_POINTS)
    {
        std::cout << "Left button of the mouse is clicked - position (" << x << ", "
        << y << ")" << '\n';
        control_points.emplace_back(x, y);
    }     
}

void naive_bezier(const std::vector<cv::Point2f> &points, cv::Mat &window) 
{
    auto &p_0 = points[0];
    auto &p_1 = points[1];
    auto &p_2 = points[2];
    auto &p_3 = points[3];

    for (double t = 0.0; t <= 1.0; t += 0.001) 
    {
        auto point = std::pow(1 - t, 3) * p_0 + 3 * t * std::pow(1 - t, 2) * p_1 +
                 3 * std::pow(t, 2) * (1 - t) * p_2 + std::pow(t, 3) * p_3;

        window.at<cv::Vec3b>(point.y, point.x)[2] = 255;
    }
}

cv::Point2f recursive_bezier(const std::vector<cv::Point2f> &control_points, float t) 
{
    // TODO: Implement de Casteljau's algorithm

    if (control_points.size() == 1) {
        return control_points[0];
    }

    std::vector<cv::Point2f> points;
    for (size_t i = 0; i < control_points.size() - 1; i++) {
        cv::Point2f point = (1 - t) * control_points[i]  + t * control_points[i + 1];
        points.push_back(point);
    }

    return recursive_bezier(points, t);
}

void bezier(const std::vector<cv::Point2f> &control_points, cv::Mat &window, bool anti_aliasing = false)
{
    // TODO: Iterate through all t = 0 to t = 1 with small steps, and call de Casteljau's 
    // recursive Bezier algorithm.
    for (double t = 0.0; t <= 1.0; t += 0.001) {
        auto point = recursive_bezier(control_points, t);
        if (! anti_aliasing) {
            window.at<cv::Vec3b>(point.y, point.x)[1] = 255;
        } else {
            int x0 = std::floor(point.x);
            int y0 = std::floor(point.y);
            std::vector<cv::Point2f> neighbors = {
                {x0 + 0.5f, y0 + 0.5f},
                {x0 + 1.5f, y0 + 0.5f},
                {x0 + 0.5f, y0 + 1.5f},
                {x0 + 1.5f, y0 + 1.5f}
            };

            // nearest distance (squared)
            float min_dist2 = std::numeric_limits<float>::max();
            for (auto& n : neighbors) {
                float d2 = (point.x - n.x)*(point.x - n.x) + (point.y - n.y)*(point.y - n.y);
                min_dist2 = std::min(min_dist2, d2);
            }

            // write each with intensity = min_dist2 / dist2, using max to combine
            for (auto& n : neighbors) {
                int px = (int)std::floor(n.x);
                int py = (int)std::floor(n.y);
                if (px < 0 || py < 0 || px >= window.cols || py >= window.rows) continue;
                float d2 = (point.x - n.x)*(point.x - n.x) + (point.y - n.y)*(point.y - n.y);
                float ratio = min_dist2 / d2;   // nearest = 1, others < 1
                window.at<cv::Vec3b>(py, px)[1] =
                    std::max((float)window.at<cv::Vec3b>(py, px)[1], 255.0f * ratio);
            }
        }
    }
}

int main() 
{
    // A set of fixed test points
    // control_points = {
    //     cv::Point2f(79, 248),
    //     cv::Point2f(136, 485),
    //     cv::Point2f(386, 512),
    //     cv::Point2f(502, 253)
    // };

    cv::Mat window = cv::Mat(700, 700, CV_8UC3, cv::Scalar(0));
    cv::cvtColor(window, window, cv::COLOR_BGR2RGB);
    cv::namedWindow("Bezier Curve", cv::WINDOW_AUTOSIZE);

    cv::setMouseCallback("Bezier Curve", mouse_handler, nullptr);

    bool anti_aliasing = false;

    int key = -1;
    while (key != 27) 
    {
        for (auto &point : control_points) 
        {
            cv::circle(window, point, 3, {255, 255, 255}, 3);
        }

        if (control_points.size() == NUM_CONTROL_POINTS)
        {
            // naive_bezier(control_points, window);
            bezier(control_points, window, anti_aliasing);

            cv::imshow("Bezier Curve", window);
            cv::imwrite("my_bezier_curve_10.png", window);
            key = cv::waitKey(0);

            return 0;
        }

        cv::imshow("Bezier Curve", window);
        key = cv::waitKey(20);
    }

return 0;
}
