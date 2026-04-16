add_library(TUI_lib STATIC)

target_sources(TUI_lib
    PRIVATE
    panelControllerImp.cpp
    userPanelImp.cpp
    TUIManagerImp.cpp
    PUBLIC
    FILE_SET CXX_MODULES FILES
    panelController.cppm
    userPanel.cppm
    TUIManager.cppm
)

target_link_libraries(TUI_lib PUBLIC
    ftxui::component user_lib ticket_lib common_lib payment_lib)
