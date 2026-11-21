cmake_minimum_required(VERSION 3.6)
project(sem-3-examples C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(EXAMPLES
    array_to_pointer_decay
    majority-element
    matrix-multiply
    neg_idx
    ptrdiff
    vla
)

foreach(example IN LISTS EXAMPLES)
    add_executable(${example} ${example}.c)
endforeach()

