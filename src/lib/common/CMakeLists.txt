cmake_minimum_required(VERSION 3.16)
set(PROJECT_NAME macrolight-common)
project(${PROJECT_NAME})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(${PROJECT_NAME} STATIC src/common.cpp)
add_library(macrolight::common ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include PRIVATE src)
target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(${PROJECT_NAME} PRIVATE MACROLIGHT_LIBEXECDIR="${MACROLIGHT_LIBEXEC_DIR}" MACROLIGHT_LIBEXEC_PATH="${MACROLIGHT_LIBEXEC_PATH}")
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_23)
