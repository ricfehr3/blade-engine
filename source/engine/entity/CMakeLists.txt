cmake_minimum_required(VERSION 3.10)
project(BlEntity LANGUAGES C CXX)

enable_testing()

set(DOWNLOAD_EXTRACT_TIMESTAMP true)

add_library(bl_entity_lib STATIC bl_entity.c ../queue/bl_queue.c ../event/bl_event.c)

add_executable(bl_entity_test test/bl_entity_test.cpp)

target_link_libraries(bl_entity_test
    PRIVATE
        gtest
        gtest_main
        bl_entity_lib
)

set(INCLUDE_DIRS
  ${CMAKE_SOURCE_DIR}/../common
  ${CMAKE_SOURCE_DIR}/../event
  ${CMAKE_SOURCE_DIR}/../graphic
  ${CMAKE_SOURCE_DIR}/../memory
  ${CMAKE_SOURCE_DIR}/../math
  ${CMAKE_SOURCE_DIR}/../queue
  ${CMAKE_SOURCE_DIR}/..
  ${CMAKE_SOURCE_DIR}
)

target_include_directories(bl_entity_lib PRIVATE ${INCLUDE_DIRS})
target_include_directories(bl_entity_test PRIVATE ${INCLUDE_DIRS})

add_test(NAME TestBlEntity COMMAND test_blentity ${INCLUDE_DIRS})
