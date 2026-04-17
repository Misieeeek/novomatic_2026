add_library(io_lib STATIC)

target_sources(io_lib
    PRIVATE
        graphLoaderImp.cpp
        graphExporterImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            graphLoader.cppm
            graphExporter.cppm
)

target_link_libraries(io_lib PUBLIC nlohmann_json::nlohmann_json math_lib)
