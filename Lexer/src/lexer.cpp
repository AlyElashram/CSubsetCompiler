#include "Lexer.hpp"
#include "CharFlags.hpp"
#include "TokenType.hpp"
#include <cctype>

Lexer::Lexer(std::string sourceCode) : input(std::move(sourceCode)) {
    buffer_start = currPos = token_start = input.data();
    buffer_end = buffer_start + input.size();
    line = 0;
}

void Lexer::createConstant() {
    while ((charInfoTable[static_cast<uint8_t>(*currPos)] & CF_DIGIT) != 0) {
        currPos++;
    }
    // Consumed till a proper word boundary so it's fine to emit here
    if ((charInfoTable[static_cast<uint8_t>(*currPos)] &
         (CF_SPACE | CF_PUNCT | CF_EOF)) != 0)
        tokenList.push_back(Token(token_start - buffer_start,
                                  currPos - buffer_start - 1, tok::constant,
                                  line));
    // did not find a proper word boundary
    // ex: 123$Foo$ so we consume anything that's glued here to the constant
    // and then return that entire lexeme in an error token.
    else {
        // consume all glued characters until a proper word boundary.
        createErrorToken();
        return;
    }
}

void Lexer::createPunct() {
    // default to avoid garbage values.
    tok::TokenType tok{tok::kw_void};
    while ((charInfoTable[static_cast<uint8_t>(*currPos)] & CF_PUNCT) != 0) {
        switch (*currPos) {
        case '(':
            tok = tok::left_paren;
            break;
        case ')':
            tok = tok::right_paren;
            break;
        case '{':
            tok = tok::left_brace;
            break;
        case '}':
            tok = tok::right_brace;
            break;
        case ';':
            tok = tok::semi_colon;
            break;
        }
        tokenList.push_back(Token(token_start - buffer_start,
                                  currPos - buffer_start, tok, line));
        // consume the actual token
        currPos++;
        token_start++;
    }
}
void Lexer::createIdentifier() {
    while ((charInfoTable[static_cast<uint8_t>(*currPos)] &
            (CF_ALPHA | CF_DIGIT)) != 0) {
        currPos++;
    }

    // Didn't end on a proper word boundary
    // which means we found a non identifiable character.
    if ((charInfoTable[static_cast<uint8_t>(*currPos)] &
         (CF_SPACE | CF_PUNCT | CF_EOF)) == 0) {
        createErrorToken();
        return;
    }
    std::string sbstr =
        input.substr(token_start - buffer_start, currPos - token_start);
    auto typeIterator = identifierInfo.find(sbstr);

    // this token is a keyword if it's found in the identifier map
    // else it's just an identifier.
    typeIterator == identifierInfo.end()
        ? tokenList.push_back(Token(token_start - buffer_start,
                                    currPos - buffer_start - 1, tok::identifier,
                                    line))
        : tokenList.push_back(Token(token_start - buffer_start,
                                    currPos - buffer_start - 1,
                                    typeIterator->second, line));
}
void Lexer::consumeSpace() {
    while ((charInfoTable[static_cast<uint8_t>(*currPos)] & CF_SPACE) != 0) {
        if (*currPos == '\n') {
            line++;
        }
        currPos++;
    }
}

void Lexer::createErrorToken() {
    // Met an unidentified char , consume till word boundary
    while (((static_cast<uint8_t>(charInfoTable[*currPos])) &
            (CF_SPACE | CF_PUNCT | CF_EOF)) == 0) {
        currPos++;
    }
    tokenList.push_back(Token(token_start - buffer_start,
                              currPos - buffer_start - 1, tok::error, line));
}
constexpr std::array<uint8_t, 256> Lexer::buildCharInfoTable() {
    for (uint8_t c = 'a'; c <= 'z'; c++) {
        charInfoTable[c] = CF_ALPHA;
    }
    for (uint8_t c = 'A'; c <= 'Z'; c++) {
        charInfoTable[c] = CF_ALPHA;
    }
    charInfoTable['_'] = CF_ALPHA;
    for (uint8_t c = '0'; c <= '9'; c++) {
        charInfoTable[c] = CF_DIGIT;
    }
    charInfoTable['('] = charInfoTable[')'] = charInfoTable['{'] =
        charInfoTable['}'] = charInfoTable[';'] = CF_PUNCT;
    charInfoTable[' '] = charInfoTable['\r'] = charInfoTable['\t'] =
        charInfoTable['\n'] = CF_SPACE;
    charInfoTable['\0'] = CF_EOF;
    return charInfoTable;
}

std::vector<Token>& Lexer::getTokenList() { return tokenList; }

void Lexer::Tokenize() {
    buildCharInfoTable();
    while (currPos != buffer_end) {
        token_start = currPos;
        switch (charInfoTable[static_cast<uint8_t>(*currPos)]) {
        case CF_SPACE:
            consumeSpace();
            break;
        case CF_DIGIT:
            createConstant();
            break;
        case CF_ALPHA:
            createIdentifier();
            break;
        case CF_PUNCT:
            createPunct();
            break;
        default:
            createErrorToken();
            break;
        }
    }
    tokenList.push_back(Token(buffer_end - buffer_start,
                              buffer_end - buffer_start, tok::eof, line));
}

void Lexer::printTokenList() {
    for (auto it = tokenList.begin(); it != tokenList.end(); it++) {
        it->printTokenInfo();
    }
}
