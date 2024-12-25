cmake_minimum_required(VERSION 3.10)
project(BlEvent LANGUAGES C CXX)

enable_testing()

set(DOWNLOAD_EXTRACT_TIMESTAMP true)

add_library(bl_event_lib STATIC bl_event.c ../queue/bl_queue.c)

add_executable(bl_event_test test/bl_event_test.cpp)

target_link_libraries(bl_event_test
    PRIVATE
        gtest
        gtest_main
        bl_event_lib
)

set(INCLUDE_DIRS
  ${CMAKE_SOURCE_DIR}/../common
  ${CMAKE_SOURCE_DIR}/../memory
  ${CMAKE_SOURCE_DIR}/../math
  ${CMAKE_SOURCE_DIR}/../queue
  ${CMAKE_SOURCE_DIR}/..
  ${CMAKE_SOURCE_DIR}
)

target_include_directories(bl_event_lib PRIVATE ${INCLUDE_DIRS})
target_include_directories(bl_event_test PRIVATE ${INCLUDE_DIRS})

add_test(NAME TestBlEvent COMMAND test_blevent ${INCLUDE_DIRS})
