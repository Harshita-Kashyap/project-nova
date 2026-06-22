#ifndef AST_H
#define AST_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Token.h"

using namespace std;

// ==============================
// Expression Base Class
// ==============================

class Expr {
public:
    virtual ~Expr() = default;
    virtual void print(int indent = 0) = 0;
};

// ==============================
// Literal Expression
// Example: 10
// ==============================

class LiteralExpr : public Expr {
public:
    string value;

    LiteralExpr(string value) {
        this->value = value;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "LiteralExpr: " << value << endl;
    }
};

// ==============================
// Variable Expression
// Example: x
// ==============================

class VariableExpr : public Expr {
public:
    string name;

    VariableExpr(string name) {
        this->name = name;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "VariableExpr: " << name << endl;
    }
};

// ==============================
// Binary Expression
// Example: x + y
// ==============================

class BinaryExpr : public Expr {
public:
    shared_ptr<Expr> left;
    Token op;
    shared_ptr<Expr> right;

    BinaryExpr(shared_ptr<Expr> left, Token op, shared_ptr<Expr> right)
        : op(op) {
        this->left = left;
        this->right = right;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "BinaryExpr: " << tokenTypeToString(op.type) << endl;
        left->print(indent + 2);
        right->print(indent + 2);
    }
};

// ==============================
// Grouping Expression
// Example: (x + y)
// ==============================

class GroupingExpr : public Expr {
public:
    shared_ptr<Expr> expression;

    GroupingExpr(shared_ptr<Expr> expression) {
        this->expression = expression;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "GroupingExpr" << endl;
        expression->print(indent + 2);
    }
};

// ==============================
// Statement Base Class
// ==============================

class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void print(int indent = 0) = 0;
};

// ==============================
// Variable Declaration Statement
// Example: let x = 10;
// ==============================

class VarDeclStmt : public Stmt {
public:
    string name;
    shared_ptr<Expr> initializer;

    VarDeclStmt(string name, shared_ptr<Expr> initializer) {
        this->name = name;
        this->initializer = initializer;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "VarDeclStmt: " << name << endl;
        initializer->print(indent + 2);
    }
};

// ==============================
// Assignment Statement
// Example: x = x + 1;
// ==============================

class AssignStmt : public Stmt {
public:
    string name;
    shared_ptr<Expr> value;

    AssignStmt(string name, shared_ptr<Expr> value) {
        this->name = name;
        this->value = value;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "AssignStmt: " << name << endl;
        value->print(indent + 2);
    }
};

// ==============================
// Print Statement
// Example: print(x);
// ==============================

class PrintStmt : public Stmt {
public:
    shared_ptr<Expr> expression;

    PrintStmt(shared_ptr<Expr> expression) {
        this->expression = expression;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "PrintStmt" << endl;
        expression->print(indent + 2);
    }
};

// ==============================
// Block Statement
// Example: { statement* }
// ==============================

class BlockStmt : public Stmt {
public:
    vector<shared_ptr<Stmt>> statements;

    BlockStmt(vector<shared_ptr<Stmt>> statements) {
        this->statements = statements;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "BlockStmt" << endl;

        for (auto stmt : statements) {
            stmt->print(indent + 2);
        }
    }
};

// ==============================
// If Statement
// Example: if x > y { print(x); }
// ==============================

class IfStmt : public Stmt {
public:
    shared_ptr<Expr> condition;
    shared_ptr<Stmt> thenBranch;
    shared_ptr<Stmt> elseBranch;

    IfStmt(shared_ptr<Expr> condition,
           shared_ptr<Stmt> thenBranch,
           shared_ptr<Stmt> elseBranch = nullptr) {
        this->condition = condition;
        this->thenBranch = thenBranch;
        this->elseBranch = elseBranch;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "IfStmt" << endl;

        cout << string(indent + 2, ' ') << "Condition:" << endl;
        condition->print(indent + 4);

        cout << string(indent + 2, ' ') << "Then:" << endl;
        thenBranch->print(indent + 4);

        if (elseBranch != nullptr) {
            cout << string(indent + 2, ' ') << "Else:" << endl;
            elseBranch->print(indent + 4);
        }
    }
};

// ==============================
// While Statement
// Example: while x < 10 { x = x + 1; }
// ==============================

class WhileStmt : public Stmt {
public:
    shared_ptr<Expr> condition;
    shared_ptr<Stmt> body;

    WhileStmt(shared_ptr<Expr> condition, shared_ptr<Stmt> body) {
        this->condition = condition;
        this->body = body;
    }

    void print(int indent = 0) override {
        cout << string(indent, ' ') << "WhileStmt" << endl;

        cout << string(indent + 2, ' ') << "Condition:" << endl;
        condition->print(indent + 4);

        cout << string(indent + 2, ' ') << "Body:" << endl;
        body->print(indent + 4);
    }
};

#endif