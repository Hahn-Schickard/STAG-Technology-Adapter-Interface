cmake_minimum_required(VERSION 3.6)

set(THIS Unit_Tests_Runner)

file(GLOB Technology_Adapter_Test_Suite "${CMAKE_CURRENT_LIST_DIR}/Technology_Adapter_Tests/*")
file(GLOB Technology_Manager_Interface_Test_Suite "${CMAKE_CURRENT_LIST_DIR}/Technology_Managaer_Interface_Tests/*")

#@+ ====================== User TEST_SUITES configuration ==========================
list(APPEND TEST_SUITES
                       ${Technology_Adapter_Test_Suite}
                       ${Technology_Manager_Interface_Test_Suite}
)
#@- ========================= END OF USER CONFIGURATION ============================

find_package(GTest REQUIRED)

add_executable(${THIS})
target_sources(${THIS} PRIVATE
                       "testRunner.cpp"
                       ${TEST_SUITES}
)

#@+ ==================== User TEST_DEPENDCIES configuration =======================
list(APPEND TEST_DEPENDCIES
                              HaSLL::HaSLL
                              Technology_Interface
)
#@- ========================= END OF USER CONFIGURATION ===========================

target_link_libraries(${THIS} PUBLIC
                              ${TEST_DEPENDCIES}
                              GTest::gtest
)

add_test(
    NAME ${THIS}
    COMMAND ${THIS}
)

set_target_properties(${THIS} PROPERTIES
                              CXX_STANDARD 17
)
