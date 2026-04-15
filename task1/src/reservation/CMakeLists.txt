add_library(reservation_lib STATIC)

target_sources(reservation_lib
    PRIVATE
    reservationManagerImp.cpp 
    PUBLIC 
    FILE_SET CXX_MODULES FILES 
    reservationManager.cppm
)

target_link_libraries(reservation_lib PRIVATE ticket_lib 
                    common_lib) 
