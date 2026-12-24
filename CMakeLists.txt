cmake_minimum_required(VERSION 3.16)

project(RepoMind)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(repomind
    engine/src/main.cpp
    engine/src/tokenizer.cpp
    engine/src/inverted_index.cpp
)

target_include_directories(repomind PRIVATE engine/include)