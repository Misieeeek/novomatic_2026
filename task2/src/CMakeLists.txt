add_subdirectory(math)
add_subdirectory(io)
add_subdirectory(layout)
add_subdirectory(render)
add_subdirectory(core)

add_executable(auto_layout main.cpp)

target_sources(auto_layout 
    PRIVATE 
    FILE_SET CXX_MODULES FILES ${MY_MODULES}
)

target_link_libraries(auto_layout PRIVATE core_lib render_lib 
                        layout_lib io_lib
)
