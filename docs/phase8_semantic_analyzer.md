# Phase 8 — Semantic Analysis

## Overview

Phase 8 introduces Semantic Analysis to the Nova compiler.

Until Phase 7, the compiler could verify whether a program was syntactically correct according to the grammar. However, syntax alone cannot determine whether a program is meaningful.

Semantic Analysis validates the meaning of a program by performing symbol resolution, scope management, and type validation on the Abstract Syntax Tree (AST).

---

# Objectives

The goals of Phase 8 are:

* Build a Symbol Table
* Implement Scope Management
* Detect Undefined Variables
* Detect Duplicate Declarations
* Perform Basic Type Inference
* Perform Basic Type Checking

---

# Compiler Pipeline

Before Phase 8:

```txt
Source
 ↓
Lexer
 ↓
Tokens
 ↓
Parser
 ↓
AST
```

After Phase 8:

```txt
Source
 ↓
Lexer
 ↓
Tokens
 ↓
Parser
 ↓
AST
 ↓
Semantic Analyzer
```

---

# Symbol Table

A Symbol Table stores information about declared identifiers.

Example:

```nova
let x = 10;
let y = 20;
let sum = x + y;
```

Symbol Table:

```txt
x   → int
y   → int
sum → int
```

The Semantic Analyzer uses the symbol table to verify declarations and types.

---

# Scope Management

Nova supports nested blocks.

Example:

```nova
{
    let x = 10;
}
```

The variable exists only within the block.

The compiler maintains a stack of scopes:

```txt
Global Scope
    ↓
Block Scope
    ↓
Nested Block Scope
```

Each block pushes a new scope onto the stack.

When a block ends, its scope is removed.

---

# Undefined Variable Detection

The compiler checks whether every variable has been declared before use.

Valid:

```nova
let x = 10;
print(x);
```

Invalid:

```nova
print(x);
```

Output:

```txt
Semantic Error:
Variable 'x' not declared.
```

---

# Duplicate Declaration Detection

A variable cannot be declared twice in the same scope.

Valid:

```nova
let x = 10;

{
    let x = 20;
}
```

The inner declaration shadows the outer variable.

Invalid:

```nova
let x = 10;
let x = 20;
```

Output:

```txt
Semantic Error:
Variable 'x' already declared.
```

---

# Variable Resolution

When a variable is referenced, the compiler searches scopes from the innermost scope outward.

Example:

```nova
let x = 10;

{
    print(x);
}
```

Lookup order:

```txt
Current Scope
      ↓
Parent Scope
      ↓
Global Scope
```

The first matching declaration is used.

---

# Type System

Nova v1 currently supports a single type:

```txt
int
```

Every expression evaluates to an integer.

Examples:

```nova
10
```

Type:

```txt
int
```

```nova
x + y
```

Type:

```txt
int
```

---

# Type Inference

The compiler automatically determines variable types from initializer expressions.

Example:

```nova
let x = 10;
```

Inference:

```txt
x → int
```

Example:

```nova
let y = x + 20;
```

Inference:

```txt
y → int
```

No explicit type annotations are required.

---

# Type Checking

Assignments and expressions must use compatible types.

Example:

```nova
let x = 10;
x = 20;
```

Valid.

Since Nova currently supports only integers, all assignments and arithmetic expressions must evaluate to type:

```txt
int
```

---

# AST Traversal

The Semantic Analyzer traverses the AST recursively.

Statement Nodes:

```txt
VarDeclStmt
AssignStmt
PrintStmt
BlockStmt
IfStmt
WhileStmt
```

Expression Nodes:

```txt
LiteralExpr
VariableExpr
BinaryExpr
GroupingExpr
```

Each node is validated during traversal.

---

# Implemented Semantic Checks

## Variable Declaration Check

```nova
let x = 10;
```

Result:

```txt
Valid
```

---

## Undefined Variable Check

```nova
print(x);
```

Result:

```txt
Semantic Error:
Variable 'x' not declared.
```

---

## Duplicate Declaration Check

```nova
let x = 10;
let x = 20;
```

Result:

```txt
Semantic Error:
Variable 'x' already declared.
```

---

## Block Scope Check

```nova
{
    let x = 10;
}

print(x);
```

Result:

```txt
Semantic Error:
Variable 'x' not declared.
```

---

## Type Inference Check

```nova
let x = 10;
let y = x + 20;
```

Result:

```txt
x → int
y → int
```

---

# Test Programs

## semantic_valid.nova

```nova
let x = 10;
let y = x + 20;
print(y);
```

Expected:

```txt
Semantic Analysis Passed
```

---

## undefined_variable.nova

```nova
print(x);
```

Expected:

```txt
Semantic Error:
Variable 'x' not declared.
```

---

## duplicate_variable.nova

```nova
let x = 10;
let x = 20;
```

Expected:

```txt
Semantic Error:
Variable 'x' already declared.
```

---

## block_scope_error.nova

```nova
{
    let x = 10;
}

print(x);
```

Expected:

```txt
Semantic Error:
Variable 'x' not declared.
```

---

## type_inference.nova

```nova
let x = 10;
let y = x + 20;
let z = (x + y) * 2;

print(z);
```

Expected:

```txt
Semantic Analysis Passed
```

---

# Deliverables

Implemented Files:

```txt
SemanticAnalyzer.h
SemanticAnalyzer.cpp
```

Features Completed:

```txt
✓ Symbol Table
✓ Scope Management
✓ Variable Resolution
✓ Undefined Variable Detection
✓ Duplicate Declaration Detection
✓ Type Inference
✓ Type Checking
```

---

# Phase 8 Status

```txt
Status: COMPLETED
```

Compiler Progress:

```txt
Phase 0  ✓ Compiler Fundamentals
Phase 1  ✓ Language Design
Phase 2  ✓ Lexical Analysis
Phase 3  ✓ Grammar Design
Phase 4  ✓ Recursive Descent Parser
Phase 5  ✓ FIRST & FOLLOW
Phase 6  ✓ Abstract Syntax Tree
Phase 7  ⬜ Operator Precedence Parsing
Phase 8  ✓ Semantic Analysis
Phase 9  → Intermediate Code Generation
```

---

# Next Phase

Phase 9 introduces Intermediate Code Generation.

The AST will be translated into Three Address Code (TAC).

Example:

```nova
a = b + c * d;
```

Generated TAC:

```txt
t1 = c * d
t2 = b + t1
a = t2
```

This phase marks the beginning of the compiler backend.
