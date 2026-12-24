ADD_EXECUTABLE(lexer_testing hello_test.cc)

TARGET_LINK_LIBRARIES(
lexer_testing
GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lexer_testing)
