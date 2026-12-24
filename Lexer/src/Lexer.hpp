#ifndef LEXER_H
#define LEXER_H
#include "Token.hpp"
#include "TokenType.hpp"
#include <array>
#include <string>
#include <unordered_map>
#include <vector>
class Lexer {

    private:
    // stores all the reserved keywords and their tokenType for now
    // We try to mimic Clang's identifier info table , but we
    // don't have a use for meta data at the moment.
    std::unordered_map<std::string, TokenType> identifierInfo = {
        {"int", TokenType::kw_int},       {"double", TokenType::kw_double},
        {"return", TokenType::kw_return}, {"main", TokenType::kw_main},
        {"void", TokenType::kw_void},
    };
    std::array<uint8_t,256> charInfoTable{};
    std::string input;
    //TODO: change iters to char* as they are easier to manipulate.
    const char* buffer_start;
    const char* buffer_end;
    const char* token_start;
    const char* currPos;
    int line;
    std::vector<Token> tokenList;

    constexpr std::array<uint8_t,256> buildCharInfoTable();
    void createConstant();
    void createIdentifier();
    void createPunct();
    void consumeSpace();

    public :
    Lexer(const std::string sourceCode);
    // ifstreams automatically close out themselves, so
    // no need for a destructor here.
    ~Lexer() = default;
    Lexer() = delete;
    std::vector<Token>& getTokenList();
    void Tokenize();
    void printTokenList();


};
#endif
