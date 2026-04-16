add_library(render_lib STATIC)

target_sources(render_lib
    PRIVATE
    renderImp.cpp
    PUBLIC
    FILE_SET CXX_MODULES FILES
    render.cppm
)

target_link_libraries(render_lib PUBLIC SFML::Graphics math_lib)

