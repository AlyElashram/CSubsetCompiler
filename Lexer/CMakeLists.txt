ADD_LIBRARY(Lexer STATIC
  src/lexer.cpp
  src/Token.cpp
)
TARGET_INCLUDE_DIRECTORIES(Lexer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(ENABLE_TESTING)
  add_subdirectory(test)
endif()
