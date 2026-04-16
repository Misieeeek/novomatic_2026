add_library(ticket_lib STATIC)

target_sources(ticket_lib
    PRIVATE
    ticketOrderImp.cpp
    ticketPoolImp.cpp
    pricing.cpp
    ticketFactoryImp.cpp
    PUBLIC 
    FILE_SET CXX_MODULES FILES
    ticketOrder.cppm 
    ticket.cppm
    ticketPool.cppm
    pricing.cppm
    ticketFactory.cppm
)
