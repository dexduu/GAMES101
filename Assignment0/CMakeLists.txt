cmake_minimum_required (VERSION 3.5)
project (Transformation)

find_package(Eigen3 REQUIRED)

# main.cpp includes Eigen headers as "eigen3/Eigen/..." rather than "Eigen/...",
# so add the parent of Eigen3's own include dir (which points at .../include/eigen3).
get_target_property(EIGEN3_INCLUDE_DIR Eigen3::Eigen INTERFACE_INCLUDE_DIRECTORIES)
include_directories(${EIGEN3_INCLUDE_DIR}/..)

add_executable (Transformation main.cpp)
target_link_libraries(Transformation Eigen3::Eigen)
