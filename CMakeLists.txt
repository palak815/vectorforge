cmake_minimum_required(VERSION 3.16)
project(vectorforge CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vectorforge src/main.cpp)
target_include_directories(vectorforge PRIVATE include)

add_executable(docsearch src/docsearch.cpp)
target_include_directories(docsearch PRIVATE include)
target_compile_features(docsearch PRIVATE cxx_std_17)
add_executable(tests tests/tests.cpp)
target_include_directories(tests PRIVATE include)