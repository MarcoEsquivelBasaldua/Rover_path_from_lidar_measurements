cmake_minimum_required(VERSION 3.22)
project(Rover_path_from_lidar_measurements)

add_library(utils
    src/utils/dataHandling.cpp
    src/utils/commonMath.cpp
)

add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} utils
)
