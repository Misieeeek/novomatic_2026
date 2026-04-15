add_library(TUI_lib STATIC)

target_sources(TUI_lib
    PRIVATE
    userPanelImp.cpp
    TUIManagerImp.cpp
    PUBLIC 
    FILE_SET CXX_MODULES FILES
    userPanel.cppm
    TUIManager.cppm
)

target_link_libraries(TUI_lib PRIVATE ftxui::component
                        user_lib ticket_lib common_lib)
