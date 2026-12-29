#include "Lexer/src/Lexer.hpp"
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

int parseInput(int argc, char* argv[], char& result) {

    if (!strcmp(argv[1], "--help")) {
        std::cout << "--lex\t only run the lexer and print the tokens returned"
                  << std::endl;
        std::cout << "--parse\t run the lexer and parser print the AST returned"
                  << std::endl;
        std::cout << "--codegen\t run the lexer,the parser and code generation "
                     "but no code emission"
                  << std::endl;
        return 0;
    } else if (argc == 2) {
        std::cout << "Starting entire compilation pipeline" << std::endl;
        result = 4;
        return 0;
    } else if (argc == 3) {
        if (!strcmp(argv[2], "--lex")) {
            std::cout << "Starting lexing only" << std::endl;
            result = 1;
            return 0;
        }

        if (!strcmp(argv[2], "--parse")) {
            std::cout << "Starting lexing and parsing only" << std::endl;
            result = 2;
            return 0;
        }

        if (!strcmp(argv[2], "--codegen")) {
            std::cout << "Starting everything except code emission"
                      << std::endl;
            result = 3;
            return 0;
        }
        std::cout << "incompatible flag supplied: " << argv[2]
                  << " is not a supported flag." << std::endl;
        return 2;
    }

    std::cout << "Incorrect number of arguments for program." << std::endl;
    std::cout << "Usage of program requires the path to your program then a "
                 "specific flag."
              << std::endl;
    std::cout << "use --help for more information." << std::endl;
    return 2;
}

int main(int argc, char* argv[]) {

    char pipeline = 0;
    int returnCode = parseInput(argc, argv, pipeline);
    if (returnCode != 0) {
        return returnCode;
    }
    if (pipeline & 1) {
        // Run the lexer only.
        std::ifstream inputStream{argv[1]};
        if (!inputStream.is_open()) {
            throw std::runtime_error("Failed to open source file");
        }
        Lexer lexer{std::string(std::istreambuf_iterator<char>(inputStream),
                                std::istreambuf_iterator<char>())};
        lexer.Tokenize();
        lexer.printTokenList();
        //        std::vector<Token>& tokens = lexer.getTokenList();
    }

    return 0;
}
