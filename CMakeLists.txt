cmake_minimum_required(VERSION 3.10)
project(FormalLanguagesAutomata)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/NFA.cpp
    src/RegexCompiler.cpp
    src/DFA.cpp
    src/NFAToDFA.cpp
    src/RegularGrammar.cpp
    src/ApproximateMatching.cpp
    src/PushdownAutomaton.cpp
    src/PDAExamples.cpp
    src/CFG.cpp
    src/CFGToPDA.cpp
    main.cpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Compiler-specific options
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

