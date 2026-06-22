#include <iostream>
#include "Parser.h"

using namespace std;

Parser::Parser(vector<Token> tokens) {
    this->tokens = tokens;
}

vector<shared_ptr<Stmt>> Parser::parse() {
    vector<shared_ptr<Stmt>> statements;

    while (!isAtEnd()) {
        shared_ptr<Stmt> stmt = parseStatement();

        if (stmt != nullptr) {
            statements.push_back(stmt);
        }
    }

    return statements;
}

bool Parser::hasError() {
    return hadError;
}

bool Parser::isAtEnd() {
    return peek().type == TokenType::END_OF_FILE;
}

Token Parser::peek() {
    return tokens[current];
}

Token Parser::previous() {
    return tokens[current - 1];
}

Token Parser::advance() {
    if (!isAtEnd()) {
        current++;
    }

    return previous();
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;

    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }

    return false;
}

bool Parser::matchAny(vector<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }

    return false;
}

Token Parser::consume(TokenType type, string message) {
    if (check(type)) {
        return advance();
    }

    error(peek(), message);

    return Token(TokenType::INVALID, "", peek().line);
}

void Parser::error(Token token, string message) {
    cout << "Syntax Error at line "
         << token.line
         << ": "
         << message
         << endl;

    hadError = true;
}

// ==============================
// Statement Parsing
// ==============================

shared_ptr<Stmt> Parser::parseStatement() {
    if (match(TokenType::LET)) {
        return parseVariableDeclaration();
    }
    else if (match(TokenType::PRINT)) {
        return parsePrintStatement();
    }
    else if (match(TokenType::IF)) {
        return parseIfStatement();
    }
    else if (match(TokenType::WHILE)) {
        return parseWhileStatement();
    }
    else if (match(TokenType::LEFT_BRACE)) {
        return parseBlock();
    }
    else if (check(TokenType::IDENTIFIER)) {
        return parseAssignmentStatement();
    }
    else {
        error(peek(), "Expected statement.");
        advance();
        return nullptr;
    }
}

shared_ptr<Stmt> Parser::parseVariableDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expected variable name after 'let'.");

    consume(TokenType::ASSIGN, "Expected '=' after variable name.");

    shared_ptr<Expr> initializer = parseExpression();

    consume(TokenType::SEMICOLON, "Expected ';' after variable declaration.");

    return make_shared<VarDeclStmt>(name.lexeme, initializer);
}

shared_ptr<Stmt> Parser::parseAssignmentStatement() {
    Token name = consume(TokenType::IDENTIFIER, "Expected variable name.");

    consume(TokenType::ASSIGN, "Expected '=' after variable name.");

    shared_ptr<Expr> value = parseExpression();

    consume(TokenType::SEMICOLON, "Expected ';' after assignment.");

    return make_shared<AssignStmt>(name.lexeme, value);
}

shared_ptr<Stmt> Parser::parsePrintStatement() {
    consume(TokenType::LEFT_PAREN, "Expected '(' after 'print'.");

    shared_ptr<Expr> expression = parseExpression();

    consume(TokenType::RIGHT_PAREN, "Expected ')' after print expression.");

    consume(TokenType::SEMICOLON, "Expected ';' after print statement.");

    return make_shared<PrintStmt>(expression);
}

shared_ptr<Stmt> Parser::parseIfStatement() {
    shared_ptr<Expr> condition = parseExpression();

    consume(TokenType::LEFT_BRACE, "Expected '{' after if condition.");

    shared_ptr<Stmt> thenBranch = parseBlock();

    shared_ptr<Stmt> elseBranch = nullptr;

    if (match(TokenType::ELSE)) {
        consume(TokenType::LEFT_BRACE, "Expected '{' after 'else'.");
        elseBranch = parseBlock();
    }

    return make_shared<IfStmt>(condition, thenBranch, elseBranch);
}

shared_ptr<Stmt> Parser::parseWhileStatement() {
    shared_ptr<Expr> condition = parseExpression();

    consume(TokenType::LEFT_BRACE, "Expected '{' after while condition.");

    shared_ptr<Stmt> body = parseBlock();

    return make_shared<WhileStmt>(condition, body);
}

shared_ptr<Stmt> Parser::parseBlock() {
    vector<shared_ptr<Stmt>> statements;

    while (!check(TokenType::RIGHT_BRACE) && !isAtEnd()) {
        shared_ptr<Stmt> stmt = parseStatement();

        if (stmt != nullptr) {
            statements.push_back(stmt);
        }
    }

    consume(TokenType::RIGHT_BRACE, "Expected '}' after block.");

    return make_shared<BlockStmt>(statements);
}

// ==============================
// Expression Parsing
// ==============================

shared_ptr<Expr> Parser::parseExpression() {
    return parseComparison();
}

shared_ptr<Expr> Parser::parseComparison() {
    shared_ptr<Expr> expr = parseAddition();

    while (matchAny({
        TokenType::GREATER,
        TokenType::GREATER_EQUAL,
        TokenType::LESS,
        TokenType::LESS_EQUAL,
        TokenType::EQUAL_EQUAL,
        TokenType::BANG_EQUAL
    })) {
        Token op = previous();
        shared_ptr<Expr> right = parseAddition();

        expr = make_shared<BinaryExpr>(expr, op, right);
    }

    return expr;
}

shared_ptr<Expr> Parser::parseAddition() {
    shared_ptr<Expr> expr = parseMultiplication();

    while (matchAny({
        TokenType::PLUS,
        TokenType::MINUS
    })) {
        Token op = previous();
        shared_ptr<Expr> right = parseMultiplication();

        expr = make_shared<BinaryExpr>(expr, op, right);
    }

    return expr;
}

shared_ptr<Expr> Parser::parseMultiplication() {
    shared_ptr<Expr> expr = parsePrimary();

    while (matchAny({
        TokenType::STAR,
        TokenType::SLASH
    })) {
        Token op = previous();
        shared_ptr<Expr> right = parsePrimary();

        expr = make_shared<BinaryExpr>(expr, op, right);
    }

    return expr;
}

shared_ptr<Expr> Parser::parsePrimary() {
    if (match(TokenType::NUMBER)) {
        return make_shared<LiteralExpr>(previous().lexeme);
    }

    if (match(TokenType::IDENTIFIER)) {
        return make_shared<VariableExpr>(previous().lexeme);
    }

    if (match(TokenType::LEFT_PAREN)) {
        shared_ptr<Expr> expr = parseExpression();

        consume(TokenType::RIGHT_PAREN, "Expected ')' after expression.");

        return make_shared<GroupingExpr>(expr);
    }

    error(peek(), "Expected expression.");
    advance();

    return make_shared<LiteralExpr>("ERROR");
}