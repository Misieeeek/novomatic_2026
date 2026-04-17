add_library(core_lib STATIC)

target_sources(core_lib
    PRIVATE
        appImp.cpp
        logAnalyzerImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            app.cppm
            logAnalyzer.cppm
)

target_link_libraries(core_lib PUBLIC CLI_lib filter_lib io_lib model_lib)
