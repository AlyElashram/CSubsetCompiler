#ifndef TOKEN_H
#define TOKEN_H
#include "TokenType.hpp"
#include <cstdint>
class Token {
    // lexeme start and end instead of making copies
    // std::string_view starts from c++20 (for iterator constructors so it's not
    // as backwards compat.)
  public:
    const uint32_t start;
    const uint32_t end;
    const tok::TokenType type;
    const int line;
    Token() = delete;
    Token& operator=(const Token&) = delete;
    Token(uint32_t start, uint32_t end, tok::TokenType type, int line);
    void printTokenInfo();
};
#endif
