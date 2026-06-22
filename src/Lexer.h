#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>
#include <unordered_map>
#include "Token.h"

using namespace std;

class Lexer {
private:
    string source;
    vector<Token> tokens;

    int start = 0;
    int current = 0;
    int line = 1;
    bool hadError = false;

    unordered_map<string, TokenType> keywords;

    bool isAtEnd();
    char advance();
    char peek();
    bool match(char expected);

    void addToken(TokenType type);
    void scanToken();
    void number();
    void identifier();

public:
    Lexer(string source);

    vector<Token> scanTokens();

    bool hasError();
};

#endif