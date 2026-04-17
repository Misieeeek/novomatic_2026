add_subdirectory(io)
add_subdirectory(model)
add_subdirectory(filters)
add_subdirectory(CLI)
add_subdirectory(core)

add_executable(logger main.cpp)

target_sources(logger 
    PRIVATE 
    FILE_SET CXX_MODULES FILES ${MY_MODULES}
)

target_link_libraries(logger PRIVATE core_lib model_lib CLI_lib io_lib filter_lib)
