add_subdirectory(common)
add_subdirectory(ticket)
add_subdirectory(payment)
add_subdirectory(reservation)
add_subdirectory(user)
add_subdirectory(TUI)
add_subdirectory(core)

add_executable(ticket_machine main.cpp)

target_sources(ticket_machine 
    PRIVATE 
    FILE_SET CXX_MODULES FILES ${MY_MODULES}
)

target_link_libraries(ticket_machine PRIVATE core_lib 
                    reservation_lib ticket_lib 
                    common_lib ftxui::component)
