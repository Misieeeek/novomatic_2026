add_library(CLI_lib STATIC)

target_sources(CLI_lib
    PRIVATE
    PUBLIC
        FILE_SET CXX_MODULES FILES
            filterCriteria.cppm
)

target_link_libraries(CLI_lib PUBLIC model_lib)
