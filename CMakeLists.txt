cmake_minimum_required(VERSION 3.16)

project(SensorFusion)

# Eigen
find_package(Eigen3 REQUIRED)
include_directories(${EIGEN3_INCLUDE_DIR})

# Add your subdirectory if needed
# add_subdirectory(src)  # optional, only if you have a CMakeLists.txt in src/

# Define the executable first
add_executable(SensorFusion src/sensor_fusion.cpp)

# Copy the CSV file next to the executable
add_custom_command(TARGET SensorFusion POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/src/sensor_config.csv
        $<TARGET_FILE_DIR:SensorFusion>/sensor_config.csv
)

