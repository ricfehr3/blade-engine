cmake_minimum_required(VERSION 3.10)
project(BlQueue LANGUAGES C CXX)

enable_testing()

set(DOWNLOAD_EXTRACT_TIMESTAMP true)

add_library(bl_queue_lib STATIC bl_queue.c)

add_executable(bl_queue_test test/bl_queue_test.cpp)

target_link_libraries(bl_queue_test
    PRIVATE
        gtest
        gtest_main
        bl_queue_lib
)

set(INCLUDE_DIRS
  ${CMAKE_SOURCE_DIR}/../common
  ${CMAKE_SOURCE_DIR}/../memory
  ${CMAKE_SOURCE_DIR}/..
  ${CMAKE_SOURCE_DIR}
)

target_include_directories(bl_queue_lib PRIVATE ${INCLUDE_DIRS})
target_include_directories(bl_queue_test PRIVATE ${INCLUDE_DIRS})

add_test(NAME TestBlQueue COMMAND test_blqueue ${INCLUDE_DIRS})
