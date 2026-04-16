add_library(math_lib STATIC)

target_sources(math_lib
    PRIVATE 
        edgeImp.cpp
        graphImp.cpp 
        nodeImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            edge.cppm
            graph.cppm 
            node.cppm 
            vec2.cppm
)

