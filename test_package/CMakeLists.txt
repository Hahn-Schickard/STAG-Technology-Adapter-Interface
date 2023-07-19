cmake_minimum_required(VERSION 3.15)
project(PackageTest CXX)

find_package(Technology_Adapter_Interface CONFIG REQUIRED)

add_executable(example example.cpp)
target_link_libraries(example Technology_Adapter_Interface::Technology_Adapter_Interface)
