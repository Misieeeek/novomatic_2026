add_library(CLI_lib STATIC)

target_sources(CLI_lib
    PRIVATE
        commandLineParserImp.cpp 
    PUBLIC
        FILE_SET CXX_MODULES FILES
            commandLineParser.cppm
)

target_link_libraries(CLI_lib PUBLIC model_lib io_lib filter_lib)
