add_executable(test_ned_jsonparse test_jsonparse.cpp)
target_include_directories(test_ned_jsonparse PRIVATE ..)
target_link_libraries(test_ned_jsonparse PRIVATE Qt::Core GTest::gtest_main)
add_test(NAME test_ned_jsonparse COMMAND test_ned_jsonparse)

if(TARGET run_tests)
    add_dependencies(run_tests test_ned_jsonparse)
endif()
