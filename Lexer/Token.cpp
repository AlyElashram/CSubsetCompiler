#include "Token.hpp"
#include "TokenType.hpp"
#include <iostream>
Token::Token(uint32_t start, uint32_t end, TokenType type, int line) {
    this->start=start;
    this->end=end;
    this->type = type;
    this->line = line;
}

void Token::printTokenInfo(){
    std::cout << "start : " << start << std::endl;
    std::cout << "end : " << end << std::endl;
    std::cout << "Token Type : " << type << std::endl;
    std::cout << "line : " << line << std::endl;
}
