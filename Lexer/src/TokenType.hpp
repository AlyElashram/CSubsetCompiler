#ifndef TOKENTYPE_H
#define TOKENTYPE_H
namespace tok {
enum TokenType {
    kw_void,
    kw_main,
    kw_return,
    left_paren,
    right_paren,
    left_brace,
    right_brace,
    kw_int,
    kw_double,
    semi_colon,
    identifier,
    constant,
    eof,
    error
};
}
#endif
