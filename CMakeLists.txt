
cmake_minimum_required(VERSION 3.16)

project(NeuralNetwork LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(neural_network
    src/main.cpp
    src/matrix.cpp
    src/init.cpp
    src/layers.cpp
    src/loss.cpp
    src/network.cpp
    src/optimization.cpp
    src/derivatives.cpp
    src/activations.cpp
    src/utils.cpp
    src/csv_loader.cpp
)

target_include_directories(neural_network PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
