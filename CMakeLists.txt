cmake_minimum_required(VERSION 3.23)
project(CSubsetCompiler)

# GoogleTest requires at least C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
option(ENABLE_TESTS "Build and run tests when compiling the program" OFF)

if(ENABLE_TESTING)
  enable_testing()
  include(FetchContent)
  FetchContent_Declare(
      googletest
      URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
  # For Windows: Prevent overriding the parent project's compiler/linker settings
  # set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()


ADD_EXECUTABLE(Driver driver.cpp)
ADD_SUBDIRECTORY(Lexer)

TARGET_LINK_LIBRARIES(Driver PRIVATE Lexer)
