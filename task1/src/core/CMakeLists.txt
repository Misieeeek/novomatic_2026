add_library(core_lib STATIC)

target_sources(core_lib
    PRIVATE
    appImp.cpp 
    PUBLIC 
    FILE_SET CXX_MODULES FILES app.cppm
)

target_link_libraries(core_lib PRIVATE reservation_lib
    TUI_lib common_lib ticket_lib user_lib)
