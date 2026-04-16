add_library(payment_lib STATIC)
target_sources(payment_lib
    PRIVATE
    changeCalculatorImp.cpp
    coinRegisterImp.cpp
    PUBLIC
    FILE_SET CXX_MODULES FILES
    changeCalculator.cppm
    coinRegister.cppm
)
target_link_libraries(payment_lib PUBLIC ticket_lib common_lib)
