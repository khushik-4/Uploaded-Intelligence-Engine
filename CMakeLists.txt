cmake_minimum_required(VERSION 3.15)
project(UploadedIntelligenceEngine)
set(CMAKE_CXX_STANDARD 17)
include_directories(include)

add_executable(app
    src/main.cpp
    src/memory.cpp
    src/personality.cpp
    src/llm_interface.cpp
)