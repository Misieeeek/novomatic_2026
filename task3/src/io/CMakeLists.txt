add_library(io_lib STATIC)

target_sources(io_lib
    PRIVATE
        logParserImp.cpp
        fileLogReaderImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            logParser.cppm
            fileLogReader.cppm
)

target_link_libraries(io_lib PUBLIC model_lib)
