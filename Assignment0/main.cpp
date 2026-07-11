#include<cmath>
#include<eigen3/Eigen/Core>
#include<eigen3/Eigen/Dense>
#include<iostream>

#define PI 3.1415926

int main(){
    Eigen::Vector3f p(2.0f, 1.0f, 0.0f);
    Eigen::Matrix3f rotation, translation;

    float angle = 45.f / 180.f * PI;
    float cos = std::cos(angle);
    float sin = std::sin(angle);
    rotation << cos, -sin, 0,
                cos, sin, 0,
                0, 0, 1;
    translation <<  1, 0, 1,
                    0, 1, 2,
                    0, 0, 1;
    std::cout << translation * rotation * p << std::endl;
    return 0;
}