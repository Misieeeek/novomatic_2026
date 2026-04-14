add_library(core_lib STATIC)

target_sources(core_lib
    PRIVATE
    appImp.cpp 
    PUBLIC 
    FILE_SET CXX_MODULES FILES app.cppm
)

target_link_libraries(core_lib PRIVATE ftxui::screen reservation_lib) 
