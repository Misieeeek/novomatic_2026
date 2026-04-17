add_library(model_lib STATIC)

target_sources(core_lib
    PRIVATE
        logLevelImp.cpp
        logEntryImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            logLevel.cppm
            logEntry.cppm
)
