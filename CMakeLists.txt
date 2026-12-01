cmake_minimum_required(VERSION 3.25)

project(TrianglesIntersection LANGUAGES CXX)

option(ENABLE_STRICT_DEBUG "Enable libstdc++ debug mode and address/undefined sanitizers" OFF)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_library(triangles_compile_flags INTERFACE)
target_compile_features(triangles_compile_flags INTERFACE cxx_std_17)
target_compile_options(triangles_compile_flags INTERFACE
    $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wall>
    $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wextra>
    $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:GNU,Clang>>:-O2>
)

add_library(triangles_strict_debug INTERFACE)
if(ENABLE_STRICT_DEBUG)
    target_compile_definitions(triangles_strict_debug INTERFACE _GLIBCXX_DEBUG)
    target_compile_options(triangles_strict_debug INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fsanitize=address,undefined>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fno-omit-frame-pointer>
    )
    target_link_options(triangles_strict_debug INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fsanitize=address,undefined>
    )
endif()

add_executable(triangles_exec
    src/graphic.cpp
    src/main.cpp
    src/triangles.cpp
    src/intersect_algo.cpp
)

target_include_directories(triangles_exec PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(triangles_exec PRIVATE
    OpenGL::GL
    GLEW::GLEW
    glfw
    glm::glm
    triangles_compile_flags
    triangles_strict_debug
)
