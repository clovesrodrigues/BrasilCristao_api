cmake_minimum_required(VERSION 3.16)
project(conllu_matcher_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(conllu_matcher
    src/main.cpp
    src/conllu_parser.cpp
    src/pattern_dsl.cpp
    src/matcher.cpp
    src/json_output.cpp
)

target_include_directories(conllu_matcher PRIVATE src)
