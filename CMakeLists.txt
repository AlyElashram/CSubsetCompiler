cmake_minimum_required(VERSION 3.23)
project(CSubsetCompiler)
ADD_EXECUTABLE(Driver driver.cpp)
ADD_SUBDIRECTORY(Lexer)

TARGET_LINK_LIBRARIES(Driver PRIVATE Lexer)
