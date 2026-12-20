cmake_minimum_required(VERSION 3.20)

project(
  NetStream
  VERSION 0.1
)

file(GLOB_RECURSE INCLUDE_FILES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}NetStream/include/*.hpp
)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}NetStream/src/*.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}NetStream/src/*.cpp
)

add_library(NetStream
  STATIC
    ${INCLUDE_FILES}
    ${SOURCE_FILES}
)
add_library(NetStream::NetStream ALIAS NetStream)

set_target_properties(NetStream
  PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(NetStream
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}NetStream/include
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}NetStream/src
)
