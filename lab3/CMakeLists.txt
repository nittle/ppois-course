cmake_minimum_required(VERSION 3.10)
project(Lab3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB WAREHOUSE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(WarehouseMS STATIC ${WAREHOUSE_SOURCES})

target_include_directories(WarehouseMS PUBLIC include)

add_executable(cli main.cpp)
target_link_libraries(cli PRIVATE WarehouseMS)
