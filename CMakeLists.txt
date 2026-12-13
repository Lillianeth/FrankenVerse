cmake_minimum_required(VERSION 3.20)
project(FrankenVerse CXX)
set(CMAKE_CXX_STANDARD 17)

# FrankenVerse program
# add all our cpp files here
add_executable(FrankenVerse
    src/main.cpp
    src/FVBigram.cpp
    src/FVModel.cpp
    src/FVCorpus.cpp
    src/FVGenerator.cpp
    src/FVConsole.cpp
)

# location of our header files
target_include_directories(FrankenVerse PRIVATE include)

# location of our project folder
target_compile_definitions(FrankenVerse PRIVATE
    FV_PROJECT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

# allows visual studio to read our special characters
if(MSVC)
    target_compile_options(FrankenVerse PRIVATE /utf-8)
endif()