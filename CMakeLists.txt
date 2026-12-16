cmake_minimum_required(VERSION 3.28)
project(GRAVITY-LAB LANGUAGES CXX)
enable_testing()
# //////////// INTERFACE ///////////////////////////////////////////////

add_library(interface INTERFACE)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
# find_package(Eigen3 REQUIRED NO_MODULE)
target_include_directories(interface INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/include/generic
    ${CMAKE_CURRENT_SOURCE_DIR}/integrator
    )
target_compile_features(interface INTERFACE cxx_std_17)
target_compile_options(interface INTERFACE 
-Wall 
-Wextra 
"$<$<CONFIG:Debug>:-O0>"
"$<$<CONFIG:Debug>:-g>" 
"$<$<CONFIG:Debug>:-fsanitize=address,undefined>" 
"$<$<CONFIG:Debug>:-fno-sanitize-recover=all>"
"$<$<CONFIG:Debug>:-fno-omit-frame-pointer>"

"$<$<CONFIG:Release>:-O2>")
target_link_options(interface INTERFACE "$<$<CONFIG:Debug>:-fsanitize=address,undefined>")


# //////// CORE LIB ////////////////////////////////////////////////////////////////////////
add_library(gravity-lab STATIC)
target_link_libraries(gravity-lab PRIVATE interface)
target_link_libraries(gravity-lab PRIVATE   SFML::Graphics
                                            SFML::Window
                                            SFML::System)
# target_link_libraries(gravity-lab PRIVATE Eigen3)
add_subdirectory(src)

# /////////////////////// MAIN PART //////

add_executable(spawner ${CMAKE_CURRENT_SOURCE_DIR}/experiments/spawner.cpp)
add_executable(twobodies ${CMAKE_CURRENT_SOURCE_DIR}/experiments/two.cpp)

target_link_libraries(spawner PRIVATE gravity-lab interface)
target_link_libraries(twobodies PRIVATE gravity-lab interface)

# ///////////////////////// TESTS ///////
add_executable(benchmark_integrator ${CMAKE_CURRENT_SOURCE_DIR}/tests/benchmark_integrator.cpp)

# link the same libs your existing tests / engine target use
target_link_libraries(benchmark_integrator PRIVATE
    gravity-lab interface
)

add_test(NAME benchmark.euler    COMMAND benchmark_integrator --euler)
add_test(NAME benchmark.leapfrog COMMAND benchmark_integrator --leapfrog)
add_test(NAME benchmark.r3 COMMAND benchmark_integrator --r3)

set_tests_properties(benchmark.euler benchmark.leapfrog
                     PROPERTIES LABELS benchmark TIMEOUT 180)