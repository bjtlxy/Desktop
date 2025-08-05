project(compiler CXX)
cmake_minimum_required(VERSION 3.10)

file(GLOB_RECURSE DIR_SRC "src/*.cpp")
file(GLOB_RECURSE DIR_SRC_E "include/*.cpp")

add_compile_options(-g -std=c++17 -O2)

include_directories(src include)

find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

set(FLEX_SOURCES src/lexer.l)
set(BISON_SOURCES src/parser.y)

FLEX_TARGET(flex_target ${FLEX_SOURCES} ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp)
BISON_TARGET(bison_target ${BISON_SOURCES} ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp)

set(SOURCE_FILES ${DIR_SRC} ${DIR_SRC_E} ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp)

add_executable(compiler ${SOURCE_FILES})

target_link_libraries(compiler pthread)