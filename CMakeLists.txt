cmake_minimum_required(VERSION 3.0)
project(MyApp)

find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_executable(MyApp q3.cpp)
target_link_libraries(MyApp ${wxWidgets_LIBRARIES})