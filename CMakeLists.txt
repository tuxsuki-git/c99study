cmake_minimum_required(VERSION 3.10)
project(MyCProject C)

# Set C standard to C11 (or 99, 17, 23)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Create the executable 'my_app' from 'main.c'
add_executable(my_app main.c)