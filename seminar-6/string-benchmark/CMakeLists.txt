
add_executable(string-benchmark main.c)
target_link_libraries(string-benchmark PRIVATE string-functions-impl)
