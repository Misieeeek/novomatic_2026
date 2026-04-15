add_library(user_lib STATIC)

target_sources(user_lib
    PRIVATE
    userImp.cpp
    userManagerImp.cpp
    PUBLIC 
    FILE_SET CXX_MODULES FILES
    user.cppm 
    userManager.cppm
)

target_link_libraries(user_lib PRIVATE ticket_lib 
    common_lib reservation_lib)
