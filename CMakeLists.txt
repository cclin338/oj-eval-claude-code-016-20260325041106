cmake_minimum_required(VERSION 3.10)
project(problem_016)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create executable
add_executable(code main.cpp bpt.cpp)

# Set output name to 'code' as required
set_target_properties(code PROPERTIES OUTPUT_NAME "code")