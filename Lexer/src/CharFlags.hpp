#ifndef CHARFLAGS_H
#define CHARFLAGS_H
#include <cstdint>
enum CharFlags : uint8_t {
    CF_ALPHA = 1,
    CF_DIGIT = 1 << 1,
    CF_PUNCT = 1 << 2,
    CF_SPACE = 1 << 3,
    CF_EOF = 1 << 4
};
#endif
