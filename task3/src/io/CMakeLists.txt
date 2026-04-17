add_library(io_lib STATIC)

target_sources(io_lib
    PRIVATE
        logParserImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            logParser.cppm
)

target_link_libraries(io_lib PUBLIC model_lib)
