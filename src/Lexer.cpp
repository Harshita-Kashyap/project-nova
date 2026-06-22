#include <iostream>
#include <cctype>
#include "Lexer.h"

using namespace std;

Lexer::Lexer(string source) {
    this->source = source;

    keywords = {
        {"let", TokenType::LET},
        {"print", TokenType::PRINT},
        {"if", TokenType::IF},
        {"else", TokenType::ELSE},
        {"while", TokenType::WHILE}
    };
}

vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }

    tokens.push_back(Token(TokenType::END_OF_FILE, "", line));
    return tokens;
}

bool Lexer::hasError() {
    return hadError;
}

bool Lexer::isAtEnd() {
    return current >= source.length();
}

char Lexer::advance() {
    return source[current++];
}

char Lexer::peek() {
    if (isAtEnd()) return '\0';
    return source[current];
}

bool Lexer::match(char expected) {
    if (isAtEnd()) return false;

    if (source[current] != expected) {
        return false;
    }

    current++;
    return true;
}

void Lexer::addToken(TokenType type) {
    string text = source.substr(start, current - start);
    tokens.push_back(Token(type, text, line));
}

void Lexer::scanToken() {
    char c = advance();

    switch (c) {
        case '+':
            addToken(TokenType::PLUS);
            break;

        case '-':
            addToken(TokenType::MINUS);
            break;

        case '*':
            addToken(TokenType::STAR);
            break;

        case '/':
            if (match('/')) {
                while (peek() != '\n' && !isAtEnd()) {
                    advance();
                }
            } else {
                addToken(TokenType::SLASH);
            }
            break;

        case '=':
            addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::ASSIGN);
            break;

        case '!':
            addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::INVALID);
            break;

        case '>':
            addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
            break;

        case '<':
            addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
            break;

        case ';':
            addToken(TokenType::SEMICOLON);
            break;

        case '(':
            addToken(TokenType::LEFT_PAREN);
            break;

        case ')':
            addToken(TokenType::RIGHT_PAREN);
            break;

        case '{':
            addToken(TokenType::LEFT_BRACE);
            break;

        case '}':
            addToken(TokenType::RIGHT_BRACE);
            break;

        case ' ':
        case '\r':
        case '\t':
            break;

        case '\n':
            line++;
            break;

        default:
            if (isdigit(c)) {
                number();
            }
            else if (isalpha(c) || c == '_') {
                identifier();
            }
            else {
                cout << "Lexer Error at line "
                     << line
                     << ": Unexpected character '"
                     << c
                     << "'"
                     << endl;

                hadError = true;
                addToken(TokenType::INVALID);
            }
            break;
    }
}

void Lexer::number() {
    while (isdigit(peek())) {
        advance();
    }

    addToken(TokenType::NUMBER);
}

void Lexer::identifier() {
    while (isalnum(peek()) || peek() == '_') {
        advance();
    }

    string text = source.substr(start, current - start);

    if (keywords.find(text) != keywords.end()) {
        addToken(keywords[text]);
    } else {
        addToken(TokenType::IDENTIFIER);
    }
}

string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::LEFT_BRACE: return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE: return "RIGHT_BRACE";

        case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case TokenType::BANG_EQUAL: return "BANG_EQUAL";
        case TokenType::GREATER: return "GREATER";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";

        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";

        case TokenType::LET: return "LET";
        case TokenType::PRINT: return "PRINT";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::WHILE: return "WHILE";

        case TokenType::END_OF_FILE: return "EOF";
        case TokenType::INVALID: return "INVALID";

        default: return "UNKNOWN";
    }
}