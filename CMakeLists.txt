cmake_minimum_required(VERSION 3.20)
project(ChannelCodes LANGUAGES CXX)

add_library(cc_headers INTERFACE)
target_include_directories(cc_headers INTERFACE "${PROJECT_SOURCE_DIR}/include")

add_subdirectory(src/convolutional)
add_subdirectory(src/viterbi)
add_subdirectory(src/channel)
add_subdirectory(src/simulation)
