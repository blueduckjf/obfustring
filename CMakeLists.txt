cmake_minimum_required(VERSION 3.10)
project(obfustring LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(OBFS_BUILD_TEST_APP "Build test application" OFF)

set(OBFS_BASE_DIR   ${CMAKE_CURRENT_LIST_DIR})
set(OBFS_INC_DIR    "${OBFS_BASE_DIR}/inc")
set(OBFS_SRC_DIR    "${OBFS_BASE_DIR}/src") 

add_library(obfustring ${OBFS_SRC_DIR}/obfustring.cxx)
target_include_directories(obfustring PUBLIC ${OBFS_INC_DIR})
target_compile_options(obfustring PRIVATE -O2)
target_link_options(obfustring PRIVATE -s)

if (OBFS_BUILD_TEST_APP)
add_executable(obfs-test ${OBFS_SRC_DIR}/obfs-test.cxx)
target_link_libraries(obfs-test PRIVATE obfustring)
endif()