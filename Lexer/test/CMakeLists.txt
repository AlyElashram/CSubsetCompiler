ADD_EXECUTABLE(lexer_testing lexer_test.cc)

TARGET_LINK_LIBRARIES(
lexer_testing
Lexer
GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lexer_testing)
