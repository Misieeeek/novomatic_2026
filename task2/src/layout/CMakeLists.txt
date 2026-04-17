add_library(layout_lib STATIC)

target_sources(layout_lib
    PRIVATE
        layoutImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            layout.cppm
)

target_link_libraries(layout_lib PUBLIC math_lib)
