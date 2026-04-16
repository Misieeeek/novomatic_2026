add_library(render_lib STATIC)

target_sources(core_lib
    PRIVATE
    renderImp.cpp
    PUBLIC
    FILE_SET CXX_MODULES FILES
    render.cppm
)
