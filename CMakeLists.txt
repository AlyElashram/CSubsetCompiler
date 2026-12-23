cmake_minimum_required(VERSION 3.23)
project(CSubsetCompiler)
ADD_EXECUTABLE(CSubsetCompiler Lexer/lexer.cpp Lexer/Token.cpp driver.cpp)
