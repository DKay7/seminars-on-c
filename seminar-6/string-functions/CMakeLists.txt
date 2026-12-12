
add_library(string-functions-impl STATIC string-functions.c)
target_include_directories(string-functions-impl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(string-functions main.c)
target_link_libraries(string-functions PRIVATE string-functions-impl)
