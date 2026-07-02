cmake_minimum_required(VERSION 3.31)

set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#自分のプロジェクトの名前と使用する言語を指定
project(PongGame LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

file(GLOB_RECURSE SOURCES
    CONFIGURE_DEPENDS
	${CMAKE_CURRENT_SOURCE_DIR}/src/01_Entity/*.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/02_Component/*.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/03_System/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

add_executable(${PROJECT_NAME}
${SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /EHsc /utf-8)
endif()
