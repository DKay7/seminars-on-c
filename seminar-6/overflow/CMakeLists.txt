
add_executable(overflow main.c)
target_compile_options(overflow PRIVATE -g -ggdb3 -O0 -fno-stack-protector)
