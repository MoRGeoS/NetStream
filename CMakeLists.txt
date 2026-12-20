cmake_minimum_required(VERSION 3.20)

project(NetStream)

file(GLOB_RECURSE INCLUDE_FILES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/NetStream/include/*.hpp
)

add_library(NetStream
  INTERFACE
    ${INCLUDE_FILES}
)
add_library(NetStream::NetStream ALIAS NetStream)

set_target_properties(NetStream
  PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(NetStream
  INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/NetStream/include
)
