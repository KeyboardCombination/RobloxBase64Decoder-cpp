cmake_minimum_required(VERSION 3.31)
project(RobloxBase64Decoder)

set(CMAKE_CXX_STANDARD 20)

include_directories(pugixml/src)
add_subdirectory(pugixml)

add_executable(RobloxBase64Decoder main.cpp base64.cpp)
target_link_libraries(RobloxBase64Decoder PRIVATE pugixml)