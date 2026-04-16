add_library(math_lib STATIC)

target_sources(core_lib
    #PRIVATE
    PUBLIC
        FILE_SET CXX_MODULES FILES
            edge.cppm
            graph.cppm 
            node.cppm 
            vec2.cppm

)

