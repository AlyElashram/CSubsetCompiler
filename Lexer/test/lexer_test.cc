#include "src/Lexer.hpp"
#include "src/Token.hpp"
#include "src/TokenType.hpp"
#include <gtest/gtest.h>

class TestLexer : public testing::Test {

  protected:
    // If you are adding lexemes , make sure to add them at the end of the
    // string we identify using indicies (which sucks) but to avoid regression
    // add all strings to the end.
    // eof is not affected as it's checked using vector.back()
    //
    //
    // Spaces are implictly tested , because if space consumption is off
    //  starts and ends of lexemes would've been off.
    Lexer lex{"int main \t return void \n double 123$foo$ $ foo_123 foo_$123"};
    TestLexer() { lex.Tokenize(); };
};

TEST_F(TestLexer, IdentifiesInt) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(0).type, tok::kw_int);
}

TEST_F(TestLexer, IdentifiesMain) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(1).type, tok::kw_main);
}

TEST_F(TestLexer, IdentifiesReturn) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(2).type, tok::kw_return);
}

TEST_F(TestLexer, IdentifiesVoid) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(3).type, tok::kw_void);
}

TEST_F(TestLexer, IdentifiesDouble) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(4).type, tok::kw_double);
}

TEST_F(TestLexer, IdentifiesErrorMidNumber) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(5).type, tok::error);
}

TEST_F(TestLexer, IdentifiesErroneousCharacter) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(6).type, tok::error);
}

TEST_F(TestLexer, IdentifiesIdentifier) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(7).type, tok::identifier);
}

TEST_F(TestLexer, IdentifiesErrorMidIdentifier) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(8).type, tok::error);
}

TEST_F(TestLexer, IdentifiesEOF) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.back().type, tok::eof);
}

TEST_F(TestLexer, IdentifiesIntPosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(0).start, 0);
    ASSERT_EQ(tokenList.at(0).end, 2);
}

TEST_F(TestLexer, IdentifiesMainPosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(1).start, 4);
    ASSERT_EQ(tokenList.at(1).end, 7);
}

TEST_F(TestLexer, ConsumesSpacing) {
    // Consuming a space , \t and a space should increment
    // the current position by 4 (3 spaces + end of last token).
    // Meaning the start of the next token = end of last token + 4
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(2).start, tokenList.at(1).end + 4);
}

TEST_F(TestLexer, IdentifiesReturnPosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(2).start, 11);
    ASSERT_EQ(tokenList.at(2).end, 16);
}

TEST_F(TestLexer, IdentifiesVoidPosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(3).start, 18);
    ASSERT_EQ(tokenList.at(3).end, 21);
}

TEST_F(TestLexer, IdentifiesDoublePosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(4).start, 25);
    ASSERT_EQ(tokenList.at(4).end, 30);
}

TEST_F(TestLexer, IdentifiesLineIncrement) {
    // Fetch the double token , and check it's line is 1 and not 0
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(4).line, 1);
}

TEST_F(TestLexer, ConsumesErrorLexemeEntirely) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(5).start, 32);
    ASSERT_EQ(tokenList.at(5).end, 39);
}
TEST_F(TestLexer, ConsumesSingleErrorLexeme) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(6).start, 41);
    ASSERT_EQ(tokenList.at(6).end, 41);
}
TEST_F(TestLexer, IdentifiesIdentifierPosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(7).start, 43);
    ASSERT_EQ(tokenList.at(7).end, 49);
}

TEST_F(TestLexer, IdentifiesErroneousIdentifierPosition) {
    const std::vector<Token>& tokenList = lex.getTokenList();
    ASSERT_EQ(tokenList.at(8).start, 51);
    ASSERT_EQ(tokenList.at(8).end, 58);
}
