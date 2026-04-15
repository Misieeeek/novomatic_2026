add_library(ticket_lib STATIC)

target_sources(ticket_lib
    PRIVATE
    ticketOrderImp.cpp
    PUBLIC 
    FILE_SET CXX_MODULES FILES
    ticketOrder.cppm 
    ticket.cppm
)
