cmake_minimum_required(VERSION 3.27)

project(aim
    VERSION 0.1.0
    DESCRIPTION "AIM: UCI Chess Engine written in C++"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Output directories for executables ---
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin/debug)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin/release)

# --- Output directories for libraries ---
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

# ---- Targets ----
set(AIM_LIB ${PROJECT_NAME}_lib)
set(AIM_APP ${PROJECT_NAME})

# --- Library target ---
add_library(${AIM_LIB} STATIC)
target_sources(${AIM_LIB} PRIVATE
    src/bitboard.cpp
    src/cli.cpp
    src/lookuptable.cpp
    src/position.cpp
    src/uci.cpp
    src/utils.cpp
)

# --- Include directories ---
target_include_directories(${AIM_LIB}
    PUBLIC
    ${CMAKE_SOURCE_DIR}/include)

# Ensure artifact name is clean
set_target_properties(${AIM_LIB} PROPERTIES
    OUTPUT_NAME ${PROJECT_NAME}
    POSITION_INDEPENDENT_CODE ON
)

# ---- Sanitizer option ----
option(ENABLE_SANITIZERS "Enable address/UB sanitizers" ON)

if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE MATCHES Debug)
message(STATUS "Sanitizers enabled")

target_compile_options(${AIM_LIB} PRIVATE -fsanitize=address,undefined)
target_link_options(${AIM_LIB} PRIVATE -fsanitize=address,undefined)
endif()

# --- Executable ---
add_executable(${AIM_APP} src/main.cpp)
target_compile_options(${AIM_APP} PRIVATE
    -Wall -Wextra -Wpedantic
)
target_link_libraries(${AIM_APP} PRIVATE ${AIM_LIB})

# --- Tests ---
include(CTest)
if(BUILD_TESTING)
    set(INSTALL_GTEST OFF CACHE BOOL "Disable gtest install" FORCE)
    add_subdirectory(tests)
endif()
