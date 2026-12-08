cmake_minimum_required(VERSION 3.25)
project(WeatherApp)

set(CMAKE_CXX_STANDARD 17)
FIND_PACKAGE(CURL REQUIRED)
add_executable(WeatherApp main.cpp)
TARGET_LINK_LIBRARIES(WeatherApp PRIVATE CURL::libcurl)