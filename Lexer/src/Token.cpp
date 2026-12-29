#include "Token.hpp"
#include "TokenType.hpp"
#include <iostream>
Token::Token(uint32_t start, uint32_t end, tok::TokenType type, int line)
    : start(start), end(end), type(type), line(line) {};

void Token::printTokenInfo() {
    std::cout << "start : " << start << std::endl;
    std::cout << "end : " << end << std::endl;
    std::cout << "Token Type : " << type << std::endl;
    std::cout << "line : " << line << std::endl;
}
