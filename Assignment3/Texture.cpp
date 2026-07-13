#include "Texture.hpp"

Texture::Texture(const std::string& name)
{
    image_data = cv::imread(name);
    cv::cvtColor(image_data, image_data, cv::COLOR_RGB2BGR);
    width = image_data.cols;
    height = image_data.rows;
}

Eigen::Vector3f Texture::getColor(float u, float v) {
    auto u_img = u * width;
    auto v_img = (1 - v) * height;
    auto color = image_data.at<cv::Vec3b>(v_img, u_img);
    return Eigen::Vector3f(color[0], color[1], color[2]);
}

Eigen::Vector3f Texture::getColorBilinear(float u, float v) {

    float u_img = u * width;
    float v_img = (1 - v) * height;

    float u0 = std::floor(u_img - 0.5f) + 0.5f;
    float u1 = u0 + 1.0f;
    float v0 = std::floor(v_img - 0.5f) + 0.5f;
    float v1 = v0 + 1.0f;

    auto getPixel = [&] (float i, float j) -> Eigen::Vector3f {
        i = fmin(width - 1, fmax(0, i));
        j = fmin(height - 1, fmax(0, j));
        auto c = image_data.at<cv::Vec3b>(j, i);
        return Eigen::Vector3f(c[0], c[1], c[2]);
    };

    Eigen::Vector3f c00 = getPixel(u0, v0);
    Eigen::Vector3f c01 = getPixel(u0, v1);
    Eigen::Vector3f c10 = getPixel(u1, v0);
    Eigen::Vector3f c11 = getPixel(u1, v1);

    float s = u_img - u0;
    float t = v_img - v0;

    Eigen::Vector3f c0 = c00 + s * (c10 - c00);
    Eigen::Vector3f c1 = c01 + s * (c11 - c01);
    Eigen::Vector3f color = c0 + t * (c1 - c0);
    return color;
}