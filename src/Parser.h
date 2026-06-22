#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include <memory>

#include "Token.h"
#include "AST.h"

using namespace std;

class Parser {
private:
    vector<Token> tokens;
    int current = 0;
    bool hadError = false;

    bool isAtEnd();
    Token peek();
    Token previous();
    Token advance();

    bool check(TokenType type);
    bool match(TokenType type);
    bool matchAny(vector<TokenType> types);

    Token consume(TokenType type, string message);

    void error(Token token, string message);

    shared_ptr<Stmt> parseStatement();
    shared_ptr<Stmt> parseVariableDeclaration();
    shared_ptr<Stmt> parseAssignmentStatement();
    shared_ptr<Stmt> parsePrintStatement();
    shared_ptr<Stmt> parseIfStatement();
    shared_ptr<Stmt> parseWhileStatement();
    shared_ptr<Stmt> parseBlock();

    shared_ptr<Expr> parseExpression();
    shared_ptr<Expr> parseComparison();
    shared_ptr<Expr> parseAddition();
    shared_ptr<Expr> parseMultiplication();
    shared_ptr<Expr> parsePrimary();

public:
    Parser(vector<Token> tokens);

    vector<shared_ptr<Stmt>> parse();

    bool hasError();
};

#endif