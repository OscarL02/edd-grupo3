cmake_minimum_required(VERSION 3.20)

project(EDD_VD2026_PY_202202284 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GVC REQUIRED IMPORTED_TARGET libgvc)

file(GLOB_RECURSE SRC_FILES "src/*.cpp")

add_executable(executable_bin
    ${SRC_FILES}
)

target_include_directories(executable_bin PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(executable_bin PRIVATE
    Qt6::Widgets
    PkgConfig::GVC
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(executable_bin PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -Wconversion
        -Wshadow
        -Wdouble-promotion
        -Wformat=2
        -Wcast-qual
        -Wmissing-include-dirs
        -Wno-unused-parameter
        "$<$<CONFIG:Debug>:-g3>"
        "$<$<CONFIG:Debug>:-O0>"
        "$<$<CONFIG:Debug>:-fno-omit-frame-pointer>"
        "$<$<CONFIG:Release>:-O3>"
        "$<$<CONFIG:Release>:-march=native>"
        "$<$<CONFIG:Release>:-mtune=native>"
    )
endif()
