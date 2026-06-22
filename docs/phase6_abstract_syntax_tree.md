# Phase 6 — Abstract Syntax Tree

## Project

**Project Nova: Designing and Building a Complete Compiler from First Principles**

---

# Objective

The goal of Phase 6 is to create an Abstract Syntax Tree representation for Nova programs.

Earlier, the parser only checked whether the program was syntactically valid.

Now, the parser builds a tree structure that represents the meaning and structure of the program.

---

# Compiler Flow Before Phase 6

```txt
Source Code
    ↓
Lexer
    ↓
Tokens
    ↓
Parser
    ↓
Syntax Validation
```

---

# Compiler Flow After Phase 6

```txt
Source Code
    ↓
Lexer
    ↓
Tokens
    ↓
Parser
    ↓
Abstract Syntax Tree
```

---

# What is an AST?

An Abstract Syntax Tree is a tree representation of source code.

It removes unnecessary syntax details like semicolons and parentheses while preserving program meaning.

Example:

```nova
let result = 10 + 20 * 3;
```

AST:

```txt
VarDeclStmt: result
  BinaryExpr: PLUS
    LiteralExpr: 10
    BinaryExpr: STAR
      LiteralExpr: 20
      LiteralExpr: 3
```

This shows that multiplication has higher precedence than addition.

---

# Why AST is Important

The AST is used by later compiler phases:

```txt
AST
 ↓
Semantic Analysis
 ↓
Intermediate Code Generation
 ↓
Optimization
 ↓
Code Generation
```

Without AST, the compiler can only validate syntax.

With AST, the compiler can understand and transform the program.

---

# Implemented File

```txt
src/AST.h
```

---

# Updated Parser Files

```txt
src/Parser.h
src/Parser.cpp
```

The parser was changed from syntax validation only to AST generation.

Before:

```cpp
void parseExpression();
```

After:

```cpp
shared_ptr<Expr> parseExpression();
```

Before:

```cpp
void parseStatement();
```

After:

```cpp
shared_ptr<Stmt> parseStatement();
```

---

# AST Node Categories

Nova uses two main categories of AST nodes:

```txt
Expr
Stmt
```

---

# Expression Nodes

## Base Expression Node

```cpp
class Expr {
public:
    virtual ~Expr() = default;
    virtual void print(int indent = 0) = 0;
};
```

---

## Literal Expression

Represents number literals.

Example:

```nova
10
```

AST:

```txt
LiteralExpr: 10
```

---

## Variable Expression

Represents variable usage.

Example:

```nova
x
```

AST:

```txt
VariableExpr: x
```

---

## Binary Expression

Represents binary operations.

Example:

```nova
x + y
```

AST:

```txt
BinaryExpr: PLUS
  VariableExpr: x
  VariableExpr: y
```

---

## Grouping Expression

Represents parenthesized expressions.

Example:

```nova
(10 + 20)
```

AST:

```txt
GroupingExpr
  BinaryExpr: PLUS
    LiteralExpr: 10
    LiteralExpr: 20
```

---

# Statement Nodes

## Base Statement Node

```cpp
class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void print(int indent = 0) = 0;
};
```

---

## Variable Declaration Statement

Example:

```nova
let x = 10;
```

AST:

```txt
VarDeclStmt: x
  LiteralExpr: 10
```

---

## Assignment Statement

Example:

```nova
x = x + 1;
```

AST:

```txt
AssignStmt: x
  BinaryExpr: PLUS
    VariableExpr: x
    LiteralExpr: 1
```

---

## Print Statement

Example:

```nova
print(x);
```

AST:

```txt
PrintStmt
  VariableExpr: x
```

---

## Block Statement

Example:

```nova
{
    print(x);
}
```

AST:

```txt
BlockStmt
  PrintStmt
    VariableExpr: x
```

---

## If Statement

Example:

```nova
if x < y {
    print(x);
}
```

AST:

```txt
IfStmt
  Condition:
    BinaryExpr: LESS
      VariableExpr: x
      VariableExpr: y
  Then:
    BlockStmt
      PrintStmt
        VariableExpr: x
```

---

## If-Else Statement

Example:

```nova
if x < y {
    print(x);
}
else {
    print(y);
}
```

AST:

```txt
IfStmt
  Condition:
    BinaryExpr: LESS
      VariableExpr: x
      VariableExpr: y
  Then:
    BlockStmt
      PrintStmt
        VariableExpr: x
  Else:
    BlockStmt
      PrintStmt
        VariableExpr: y
```

---

## While Statement

Example:

```nova
while x < 5 {
    print(x);
    x = x + 1;
}
```

AST:

```txt
WhileStmt
  Condition:
    BinaryExpr: LESS
      VariableExpr: x
      LiteralExpr: 5
  Body:
    BlockStmt
      PrintStmt
        VariableExpr: x
      AssignStmt: x
        BinaryExpr: PLUS
          VariableExpr: x
          LiteralExpr: 1
```

---

# Operator Precedence Verification

Test program:

```nova
let result = 10 + 20 * 3;
```

AST Output:

```txt
VarDeclStmt: result
  BinaryExpr: PLUS
    LiteralExpr: 10
    BinaryExpr: STAR
      LiteralExpr: 20
      LiteralExpr: 3
```

This confirms:

```txt
10 + (20 * 3)
```

---

# Parentheses Verification

Test program:

```nova
let result = (10 + 20) * 3;
```

AST Output:

```txt
VarDeclStmt: result
  BinaryExpr: STAR
    GroupingExpr
      BinaryExpr: PLUS
        LiteralExpr: 10
        LiteralExpr: 20
    LiteralExpr: 3
```

This confirms:

```txt
(10 + 20) * 3
```

---

# Test Files

The following test files were created and verified:

```txt
examples/basic.nova
examples/arithmetic.nova
examples/assignment.nova
examples/if_else.nova
examples/while_loop.nova
examples/parentheses.nova
```

---

# Verified Test Results

## Basic Program

```nova
let x = 10;
let y = 20;
let sum = x + y;
print(sum);
```

AST:

```txt
VarDeclStmt: x
  LiteralExpr: 10
VarDeclStmt: y
  LiteralExpr: 20
VarDeclStmt: sum
  BinaryExpr: PLUS
    VariableExpr: x
    VariableExpr: y
PrintStmt
  VariableExpr: sum
```

---

## Assignment

```nova
let x = 10;
x = x + 1;
```

AST:

```txt
VarDeclStmt: x
  LiteralExpr: 10
AssignStmt: x
  BinaryExpr: PLUS
    VariableExpr: x
    LiteralExpr: 1
```

---

## If-Else

```nova
let x = 10;
let y = 20;

if x < y {
    print(x);
}
else {
    print(y);
}
```

AST:

```txt
VarDeclStmt: x
  LiteralExpr: 10
VarDeclStmt: y
  LiteralExpr: 20
IfStmt
  Condition:
    BinaryExpr: LESS
      VariableExpr: x
      VariableExpr: y
  Then:
    BlockStmt
      PrintStmt
        VariableExpr: x
  Else:
    BlockStmt
      PrintStmt
        VariableExpr: y
```

---

## While Loop

```nova
let x = 1;

while x < 5 {
    print(x);
    x = x + 1;
}
```

AST:

```txt
VarDeclStmt: x
  LiteralExpr: 1
WhileStmt
  Condition:
    BinaryExpr: LESS
      VariableExpr: x
      LiteralExpr: 5
  Body:
    BlockStmt
      PrintStmt
        VariableExpr: x
      AssignStmt: x
        BinaryExpr: PLUS
          VariableExpr: x
          LiteralExpr: 1
```

---

## Parenthesized Expression

```nova
let result = (10 + 20) * 3;
```

AST:

```txt
VarDeclStmt: result
  BinaryExpr: STAR
    GroupingExpr
      BinaryExpr: PLUS
        LiteralExpr: 10
        LiteralExpr: 20
    LiteralExpr: 3
```

---

# Phase 6 Checklist

## Objectives

* [x] Create AST representation

## Tasks

* [x] AST Node Base Class
* [x] Expression Nodes
* [x] Statement Nodes
* [x] Binary Expression Nodes
* [ ] Unary Expression Nodes — optional for Nova v1
* [x] Literal Nodes
* [x] Variable Nodes
* [x] Variable Declaration Nodes
* [x] Assignment Nodes
* [x] Print Statement Nodes
* [x] Block Statement Nodes
* [x] If Statement Nodes
* [x] While Statement Nodes
* [x] Parser updated to generate AST
* [x] AST output tested with basic program
* [x] AST output tested with arithmetic precedence
* [x] AST output tested with assignment
* [x] AST output tested with if-else
* [x] AST output tested with while loop
* [x] AST output tested with parenthesized expression

---

# Deliverables

* [x] AST.h
* [x] Parser updated for AST generation
* [x] AST visualizer using print methods

---

# Current Project Flow

```txt
.nova file
    ↓
Lexer
    ↓
Tokens
    ↓
Parser
    ↓
AST
```

---

# Status

✅ **Phase 6 — Abstract Syntax Tree Completed**

---

# Next Recommended Phase

## Phase 8 — Semantic Analysis

Since the AST is complete, the compiler can now begin checking program meaning.

Semantic Analysis will detect errors such as:

```nova
x = 10;
```

when `x` was never declared.

It will also build a symbol table:

```txt
x → INT
sum → INT
result → INT
```
