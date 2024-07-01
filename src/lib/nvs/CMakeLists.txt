cmake_minimum_required(VERSION 3.27)
project(nvs C)

set(CMAKE_C_STANDARD 11)

add_library(nvs STATIC nvs.c crc8_sw.c)
target_include_directories(nvs PUBLIC .)
