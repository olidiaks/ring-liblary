cmake_minimum_required(VERSION 4.1)
project(lab2)

set(CMAKE_CXX_STANDARD 26)
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(lab2
        shuffle.cpp
        shuffle.h
        DRL.h)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif ()

add_executable(drg_constructor_test
        tests/drg_constructor_test.cpp
        DRL.h)
target_link_libraries(drg_constructor_test PRIVATE GTest::gtest_main)

add_executable(drg_destructor_test
        tests/drg_destructor_test.cpp
        DRL.h)
target_link_libraries(drg_destructor_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_constructor_test
        tests/drg_iterator_constructor_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_constructor_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_default_constructor_test
        tests/drg_iterator_default_constructor_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_default_constructor_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_null_pointer_test
        tests/drg_iterator_null_pointer_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_null_pointer_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_is_null_test
        tests/drg_iterator_is_null_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_is_null_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_copy_constructor_test
        tests/drg_iterator_copy_constructor_test.cpp
        tests/drg_iterator_copy_operations_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_copy_constructor_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_move_assignment_test
        tests/drg_iterator_move_assignment_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_move_assignment_test PRIVATE GTest::gtest_main)

add_executable(drg_end_test
        tests/drg_end_test.cpp
        DRL.h)
target_link_libraries(drg_end_test PRIVATE GTest::gtest_main)

add_executable(drg_begin_test
        tests/drg_begin_test.cpp
        DRL.h)
target_link_libraries(drg_begin_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_equality_test
        tests/drg_iterator_equality_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_equality_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_inequality_test
        tests/drg_iterator_inequality_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_inequality_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_increment_test
        tests/drg_iterator_increment_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_increment_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_postfix_increment_test
        tests/drg_iterator_postfix_increment_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_postfix_increment_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_addition_test
        tests/drg_iterator_addition_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_addition_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_addition_assignment_test
        tests/drg_iterator_addition_assignment_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_addition_assignment_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_decrement_test
        tests/drg_iterator_decrement_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_decrement_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_postfix_decrement_test
        tests/drg_iterator_postfix_decrement_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_postfix_decrement_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_subtraction_test
        tests/drg_iterator_subtraction_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_subtraction_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_subtraction_assignment_test
        tests/drg_iterator_subtraction_assignment_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_subtraction_assignment_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_subtraction_assignment_negative_offset_test
        tests/drg_iterator_subtraction_assignment_negative_offset_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_subtraction_assignment_negative_offset_test PRIVATE GTest::gtest_main)

add_executable(drg_insert_test
        tests/drg_insert_test.cpp
        DRL.h)
target_link_libraries(drg_insert_test PRIVATE GTest::gtest_main)

add_executable(drg_insert_key_info_test
        tests/drg_insert_key_info_test.cpp
        DRL.h)
target_link_libraries(drg_insert_key_info_test PRIVATE GTest::gtest_main)

add_executable(drg_remove_test
        tests/drg_remove_test.cpp
        DRL.h)
target_link_libraries(drg_remove_test PRIVATE GTest::gtest_main)

add_executable(drg_remove_foreign_iterator_test
        tests/drg_remove_foreign_iterator_test.cpp
        DRL.h)
target_link_libraries(drg_remove_foreign_iterator_test PRIVATE GTest::gtest_main)

add_executable(drg_foreign_iterator_access_test
        tests/drg_foreign_iterator_access_test.cpp
        DRL.h)
target_link_libraries(drg_foreign_iterator_access_test PRIVATE GTest::gtest_main)

add_executable(drg_remove_no_args_test
        tests/drg_remove_no_args_test.cpp
        DRL.h)
target_link_libraries(drg_remove_no_args_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_is_sentinel_test
        tests/drg_iterator_is_sentinel_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_is_sentinel_test PRIVATE GTest::gtest_main)

add_executable(drg_iterator_is_begin_test
        tests/drg_iterator_is_begin_test.cpp
        DRL.h)
target_link_libraries(drg_iterator_is_begin_test PRIVATE GTest::gtest_main)

add_executable(drg_get_key_test
        tests/drg_get_key_test.cpp
        DRL.h)
target_link_libraries(drg_get_key_test PRIVATE GTest::gtest_main)

add_executable(drg_get_info_test
        tests/drg_get_info_test.cpp
        DRL.h)
target_link_libraries(drg_get_info_test PRIVATE GTest::gtest_main)

add_executable(drg_set_info_test
        tests/drg_set_info_test.cpp
        DRL.h)
target_link_libraries(drg_set_info_test PRIVATE GTest::gtest_main)

add_executable(drg_set_key_test
        tests/drg_set_key_test.cpp
        DRL.h)
target_link_libraries(drg_set_key_test PRIVATE GTest::gtest_main)

add_executable(shuffle_test
        tests/shuffle_test.cpp
        shuffle.h
        DRL.h)
target_link_libraries(shuffle_test PRIVATE GTest::gtest_main)

add_custom_target(run-test
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -j
        DEPENDS drg_constructor_test drg_destructor_test drg_iterator_constructor_test drg_iterator_default_constructor_test drg_iterator_null_pointer_test drg_iterator_is_null_test drg_iterator_copy_constructor_test drg_iterator_move_assignment_test drg_end_test drg_begin_test drg_iterator_equality_test drg_iterator_inequality_test drg_iterator_increment_test drg_iterator_postfix_increment_test drg_iterator_addition_test drg_iterator_addition_assignment_test drg_iterator_decrement_test drg_iterator_postfix_decrement_test drg_iterator_subtraction_test drg_iterator_subtraction_assignment_test drg_iterator_subtraction_assignment_negative_offset_test drg_insert_test drg_insert_key_info_test drg_remove_test drg_remove_foreign_iterator_test drg_foreign_iterator_access_test drg_remove_no_args_test drg_iterator_is_sentinel_test drg_iterator_is_begin_test drg_get_key_test drg_get_info_test drg_set_info_test drg_set_key_test shuffle_test)
gtest_discover_tests(drg_constructor_test)
gtest_discover_tests(drg_destructor_test)
gtest_discover_tests(drg_iterator_constructor_test)
gtest_discover_tests(drg_iterator_default_constructor_test)
gtest_discover_tests(drg_iterator_null_pointer_test)
gtest_discover_tests(drg_iterator_is_null_test)
gtest_discover_tests(drg_iterator_copy_constructor_test)
gtest_discover_tests(drg_iterator_move_assignment_test)
gtest_discover_tests(drg_end_test)
gtest_discover_tests(drg_begin_test)
gtest_discover_tests(drg_iterator_equality_test)
gtest_discover_tests(drg_iterator_inequality_test)
gtest_discover_tests(drg_iterator_increment_test)
gtest_discover_tests(drg_iterator_postfix_increment_test)
gtest_discover_tests(drg_iterator_addition_test)
gtest_discover_tests(drg_iterator_addition_assignment_test)
gtest_discover_tests(drg_iterator_decrement_test)
gtest_discover_tests(drg_iterator_postfix_decrement_test)
gtest_discover_tests(drg_iterator_subtraction_test)
gtest_discover_tests(drg_iterator_subtraction_assignment_test)
gtest_discover_tests(drg_iterator_subtraction_assignment_negative_offset_test)
gtest_discover_tests(drg_insert_test)
gtest_discover_tests(drg_insert_key_info_test)
gtest_discover_tests(drg_remove_test)
gtest_discover_tests(drg_remove_foreign_iterator_test)
gtest_discover_tests(drg_foreign_iterator_access_test)
gtest_discover_tests(drg_remove_no_args_test)
gtest_discover_tests(drg_iterator_is_sentinel_test)
gtest_discover_tests(drg_iterator_is_begin_test)
gtest_discover_tests(drg_get_key_test)
gtest_discover_tests(drg_get_info_test)
gtest_discover_tests(drg_set_info_test)
gtest_discover_tests(drg_set_key_test)
gtest_discover_tests(shuffle_test)
