cmake_minimum_required(VERSION 3.16)

project(renderer LANGUAGES C CXX)

include(FetchContent)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# set the output directory for built objects.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# prevent installing to system directories. 
set(CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}" CACHE INTERNAL "")

set(EXECUTABLE_NAME ${PROJECT_NAME})
set(SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/src")
set(VENDORED_DIR "${CMAKE_CURRENT_LIST_DIR}/vendored")

find_package(OpenGL REQUIRED)

FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 	8d1fd52e5ab5590e2c81768ace50c72bae28f2ed #refs/tags/1.0.3
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(glm)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL  "" FORCE)

add_subdirectory(${VENDORED_DIR}/glfw EXCLUDE_FROM_ALL)

add_executable(${EXECUTABLE_NAME})

target_link_libraries(${EXECUTABLE_NAME} PRIVATE 
    glm::glm
    glfw
    OpenGL::GL
)

target_compile_options(${EXECUTABLE_NAME} PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wsign-conversion>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(${EXECUTABLE_NAME} PRIVATE -Wall -Wextra -Wsign-conversion)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(${EXECUTABLE_NAME} PRIVATE /W4)
endif()

target_include_directories(${EXECUTABLE_NAME} SYSTEM PRIVATE
    "${glm_SOURCE_DIR}"
    "${VENDORED_DIR}/glad"
    "${VENDORED_DIR}/glfw/deps"
    "${VENDORED_DIR}/stb"
)

target_sources(${EXECUTABLE_NAME} PRIVATE 
    "${SOURCE_DIR}/main.cpp"
    "${SOURCE_DIR}/shader.cpp"
    "${SOURCE_DIR}/glad.cpp"
)
