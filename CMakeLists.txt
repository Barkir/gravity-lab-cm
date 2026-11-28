cmake_minimum_required(VERSION 3.28)
project(GRAVITY-LAB LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
add_executable(gravity-lab main.cpp)
target_link_libraries(gravity-lab PRIVATE   SFML::Graphics
                                            SFML::Window
                                            SFML::System)

target_include_directories(gravity-lab PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/include/generic
    ${CMAKE_CURRENT_SOURCE_DIR}/ind
    )
target_compile_features(gravity-lab PRIVATE cxx_std_17)
target_compile_options(gravity-lab PRIVATE 
-Wall 
-Wextra 
"$<$<CONFIG:Debug>:-O0>"
"$<$<CONFIG:Debug>:-g>" 
"$<$<CONFIG:Debug>:-fsanitize=address,undefined>" 
"$<$<CONFIG:Debug>:-fno-sanitize-recover=all>"
"$<$<CONFIG:Debug>:-fno-omit-frame-pointer>"

"$<$<CONFIG:Release>:-O2>")
target_link_options(gravity-lab PRIVATE "$<$<CONFIG:Debug>:-fsanitize=address,undefined>")

add_subdirectory(src)