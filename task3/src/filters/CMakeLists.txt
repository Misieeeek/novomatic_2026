add_library(filter_lib STATIC)

target_sources(filter_lib
    PRIVATE
        compositeFiltersImp.cpp
        levelFilterImp.cpp
        messageFilterImp.cpp
        sourceFilterImp.cpp
        timeRangeFilterImp.cpp
        filterFactoryImp.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            compositeFilters.cppm
            levelFilter.cppm
            messageFilter.cppm
            sourceFilter.cppm
            timeRangeFilter.cppm
            filterFactory.cppm
            filterCriteria.cppm
            ILogFilter.cppm
)

target_link_libraries(filter_lib PUBLIC model_lib)
