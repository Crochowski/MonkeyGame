cmake_minimum_required(VERSION 3.20)
project(hungry_monkey_printf C)
set(CMAKE_C_STANDARD 11)

add_executable(hungry_monkey_printf
    hungry_monkey_printf.c   # contains main()
    move_monkey.c
)

target_include_directories(hungry_monkey_printf PRIVATE ${CMAKE_SOURCE_DIR})
