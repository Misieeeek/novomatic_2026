find_package(GTest REQUIRED)

enable_testing()
include(GoogleTest)
include(${CMAKE_SOURCE_DIR}/cmake/Coverage.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/Valgrind.cmake)

add_executable(unit_tests
    test_denominations.cpp
    test_change_calculator.cpp
    test_coin_register.cpp
    test_pricing.cpp
    test_ticket_factory.cpp
    test_ticket_pool.cpp
    test_ticket_order.cpp
    test_reservation_manager.cpp
    test_user_manager.cpp
)
target_link_libraries(unit_tests PRIVATE
    GTest::gtest_main GTest::gmock
    ticket_lib payment_lib reservation_lib user_lib common_lib
)
gtest_discover_tests(unit_tests)

TestCoverage(unit_tests)
Memcheck(unit_tests)
Helgrind(unit_tests)
