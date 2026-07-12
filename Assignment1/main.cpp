#include "Triangle.hpp"
#include "rasterizer.hpp"
#include <eigen3/Eigen/Eigen>
#include <iostream>
#include <opencv2/opencv.hpp>

constexpr double MY_PI = 3.1415926;

float degrees_to_radians(float degrees) {
    return degrees * MY_PI / 180.0f;
}

Eigen::Matrix4f get_view_matrix(Eigen::Vector3f eye_pos)
{
    Eigen::Matrix4f view = Eigen::Matrix4f::Identity();

    Eigen::Matrix4f translate;
    translate << 1, 0, 0, -eye_pos[0], 0, 1, 0, -eye_pos[1], 0, 0, 1,
        -eye_pos[2], 0, 0, 0, 1;

    view = translate * view;

    return view;
}

Eigen::Matrix4f get_model_matrix(float rotation_angle)
{
    Eigen::Matrix4f model = Eigen::Matrix4f::Identity();

    // TODO: Implement this function
    // Create the model matrix for rotating the triangle around the Z axis.
    // Then return it.
    float alpha = degrees_to_radians(rotation_angle);
    float cos_alpha = std::cos(alpha);
    float sin_alpha = std::sin(alpha);

    Eigen::Matrix4f rotate;
    rotate << cos_alpha, -sin_alpha, 0, 0,
              sin_alpha, cos_alpha, 0, 0,
              0, 0, 1, 0,
              0, 0, 0, 1;

    model = rotate * model;
    return model;
}

Eigen::Matrix4f get_projection_matrix(float eye_fov, float aspect_ratio,
                                      float zNear, float zFar)
{
    Eigen::Matrix4f projection = Eigen::Matrix4f::Identity();

    // TODO: Implement this function
    // Create the projection matrix for the given parameters.
    // Then return it.
    // Eigen::Matrix4f translate, scale;
    Eigen::Matrix4f persp2ortho, ortho;

    float t = std::tan(degrees_to_radians(eye_fov / 2.f)) * zNear;
    float r = t * aspect_ratio;
    float n = - zNear;
    float f = - zFar;

    // translate << 1, 0, 0, 0,
    // 0, 1.f, 0, 0,
    // 0, 0, 1.f, -0.5f * (n + f),
    // 0, 0, 0, 1;
    //
    // scale << 1.f / r, 0, 0, 0,
    // 0, 1.f / t, 0, 0,
    // 0, 0, -2.f / (n - f), 0,
    // 0, 0, 0, 1.f;
    // ortho = scale * translate;

    ortho << 1.f / r, 0, 0, 0,
    0, 1.f / t, 0, 0,
    0, 0, -2.f / (n - f), (n + f) / (n - f),
    0, 0, 0, 1.f;

    persp2ortho << n, 0, 0, 0,
    0, n, 0, 0,
    0, 0, n + f, - n * f,
    0, 0, 1.f, 0;

    projection = ortho * persp2ortho * projection;
    return projection;
}

Eigen::Matrix4f get_rotation(Vector3f axis, float angle) {
    Eigen::Matrix4f rotation = Eigen::Matrix4f::Identity();
    float theta = degrees_to_radians(angle);
    float cos_theta = cos(theta);
    float sin_theta = sin(theta);

    axis = axis.normalized();

    Eigen::Matrix3f N;
    N << 0, -axis[2], axis[1],
    axis[2], 0, -axis[0],
    -axis[1], axis[0], 0;

    Eigen::Matrix3f rotation_matrix = cos_theta * Eigen::Matrix3f::Identity() + (1.f - cos_theta) * axis * axis.transpose() + sin_theta * N;

    rotation.block<3, 3>(0, 0) = rotation_matrix;
    return rotation;
}


int main(int argc, const char** argv)
{
    float angle = 0;
    bool command_line = false;
    std::string filename = "output.png";

    if (argc >= 3) {
        command_line = true;
        angle = std::stof(argv[2]); // -r by default
        if (argc == 4) {
            filename = std::string(argv[3]);
        }
        else
            return 0;
    }

    rst::rasterizer r(700, 700);

    Eigen::Vector3f eye_pos = {0, 0, 5};

    std::vector<Eigen::Vector3f> pos{{2, 0, -2}, {0, 2, -2}, {-2, 0, -2}};

    std::vector<Eigen::Vector3i> ind{{0, 1, 2}};

    auto pos_id = r.load_positions(pos);
    auto ind_id = r.load_indices(ind);

    int key = 0;
    int frame_count = 0;

    if (command_line) {
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        r.set_model(get_model_matrix(angle));
        r.set_view(get_view_matrix(eye_pos));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        r.draw(pos_id, ind_id, rst::Primitive::Triangle);
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        image.convertTo(image, CV_8UC3, 1.0f);

        cv::imwrite(filename, image);

        return 0;
    }

    Eigen::Vector3f z_axis = {0, 0, 1};
    Eigen::Vector3f axis = z_axis;

    while (key != 27) {
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        r.set_model(get_rotation(axis, angle));
        r.set_view(get_view_matrix(eye_pos));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        r.draw(pos_id, ind_id, rst::Primitive::Triangle);

        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        image.convertTo(image, CV_8UC3, 1.0f);
        cv::imshow("image", image);
        key = cv::waitKey(10);

        std::cout << "frame count: " << frame_count++ << '\n';

        if (key == 'a') {
            angle += 10;
        }
        else if (key == 'd') {
            angle -= 10;
        } else if (key == 'z') {
            axis = z_axis;
            angle = 0;
        } else if (key == 'c') {
            float ax, ay, az;
            std::cout << "Enter axis (x y z): ";
            std::cin >> ax >> ay >> az;
            axis = Eigen::Vector3f(ax, ay, az).normalized();
            angle = 0;
        }
    }

    return 0;
}
