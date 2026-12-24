cmake_minimum_required(VERSION 3.16)

project(RepoMind)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(search_engine
    engine/src/tokenizer.cpp
    engine/src/inverted_index.cpp
)

target_include_directories(search_engine PUBLIC engine/include)
add_executable(repomind engine/src/main.cpp)
target_link_libraries(repomind PRIVATE search_engine)

include(CTest)
if(BUILD_TESTING)
    add_executable(search_tests engine/tests/search_tests.cpp)
    target_link_libraries(search_tests PRIVATE search_engine)
    add_test(NAME search_tests COMMAND search_tests)
endif()
