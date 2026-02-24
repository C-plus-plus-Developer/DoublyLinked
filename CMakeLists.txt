cmake_minimum_required(VERSION 3.10)
project(DoublyLinked)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(DoublyLinked
    main.cpp
    list_serializer.cpp
)