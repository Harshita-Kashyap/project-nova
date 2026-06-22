#ifndef TOKEN_H
#define TOKEN_H

#include <string>
using namespace std;

enum class TokenType {
    PLUS,
    MINUS,
    STAR,
    SLASH,
    ASSIGN,
    SEMICOLON,
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,

    EQUAL_EQUAL,
    BANG_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,

    IDENTIFIER,
    NUMBER,

    LET,
    PRINT,
    IF,
    ELSE,
    WHILE,

    END_OF_FILE,
    INVALID
};

struct Token {
    TokenType type;
    string lexeme;
    int line;

    Token(TokenType type, string lexeme, int line)
        : type(type), lexeme(lexeme), line(line) {}
};

string tokenTypeToString(TokenType type);

#endif