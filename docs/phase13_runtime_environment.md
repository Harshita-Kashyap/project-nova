# Phase 13 — Runtime Environment

## Overview

Phase 13 introduces the Runtime Environment for the Nova compiler.

Until Phase 12, Nova could:

* Parse source code
* Build an AST
* Perform semantic analysis
* Generate Three Address Code
* Generate Quadruples
* Optimize intermediate code

However, the compiler still could not execute programs.

Phase 13 introduces runtime storage and a Quadruple Interpreter capable of executing Nova programs.

This is the first phase where Nova becomes an executable language.

---

# Objectives

The goals of Phase 13 are:

* Runtime Variable Storage
* Runtime Scope Management
* Variable Lookup
* Variable Assignment
* Quadruple Execution
* Conditional Execution
* Loop Execution
* Program Output

---

# Compiler Pipeline

Before Phase 13:

```txt
Source
 ↓
Lexer
 ↓
Parser
 ↓
AST
 ↓
Semantic Analysis
 ↓
TAC
 ↓
Quadruples
 ↓
Optimization
```

After Phase 13:

```txt
Source
 ↓
Lexer
 ↓
Parser
 ↓
AST
 ↓
Semantic Analysis
 ↓
TAC
 ↓
Quadruples
 ↓
Optimization
 ↓
Quadruple Interpreter
 ↓
Program Output
```

---

# Why a Runtime Environment?

Consider:

```nova
let x = 10;
let y = 20;
let sum = x + y;

print(sum);
```

The compiler can analyze and optimize the program.

However, somebody must actually store:

```txt
x = 10
y = 20
sum = 30
```

and execute:

```txt
print(sum)
```

This responsibility belongs to the Runtime Environment.

---

# Runtime Memory

Runtime memory stores program variables and temporary values.

Example:

```txt
x   = 10
y   = 20
sum = 30
```

Implementation:

```cpp
std::unordered_map<std::string, int>
```

Example:

```txt
variables
----------------
x   → 10
y   → 20
sum → 30
```

---

# Scope Management

The runtime supports nested scopes.

Implementation:

```cpp
std::vector<
    std::unordered_map<
        std::string,
        int
    >
>
```

Each element represents one scope.

Example:

```nova
let x = 10;

{
    let y = 20;
}
```

Runtime:

```txt
Scope 0
--------
x = 10
```

Entering block:

```txt
Scope 1
--------
y = 20
```

Leaving block:

```txt
Scope 1 removed
```

---

# RuntimeEnvironment Class

Implemented Files:

```txt
RuntimeEnvironment.h
RuntimeEnvironment.cpp
```

Responsibilities:

```txt
Variable Storage
Scope Stack
Value Lookup
Variable Assignment
Runtime Memory Display
```

---

# Core Methods

## enterScope()

Creates a new scope.

```cpp
void enterScope();
```

---

## exitScope()

Removes the current scope.

```cpp
void exitScope();
```

---

## declareVariable()

Creates a variable.

```cpp
void declareVariable(
    const std::string& name,
    int value
);
```

Example:

```txt
x = 10
```

---

## assignVariable()

Updates an existing variable.

```cpp
void assignVariable(
    const std::string& name,
    int value
);
```

Example:

```txt
x = 20
```

---

## getVariable()

Retrieves a variable value.

```cpp
int getVariable(
    const std::string& name
);
```

---

# Quadruple Interpreter

Implemented Files:

```txt
QuadrupleInterpreter.h
QuadrupleInterpreter.cpp
```

Purpose:

```txt
Execute optimized quadruples.
```

---

# Execution Model

The interpreter processes quadruples one by one.

Example:

```txt
+   x   y   t1
```

Execution:

```txt
t1 = x + y
```

Stored in runtime memory.

---

# Program Counter

The interpreter maintains:

```cpp
int pc;
```

Program Counter.

It tracks the current quadruple being executed.

Example:

```txt
pc = 0
pc = 1
pc = 2
...
```

---

# Arithmetic Execution

Supported:

```txt
+
-
*
/
```

Example:

Quadruple:

```txt
+   x   y   t1
```

Execution:

```txt
t1 = x + y
```

---

# Relational Execution

Supported:

```txt
<
>
<=
>=
==
!=
```

Example:

```txt
<   x   y   t1
```

Result:

```txt
t1 = 1
```

or

```txt
t1 = 0
```

---

# Assignment Execution

Quadruple:

```txt
=   t1   -   x
```

Execution:

```txt
x = t1
```

---

# Print Execution

Quadruple:

```txt
print   x
```

Execution:

```txt
display x
```

---

# Conditional Execution

Quadruple:

```txt
ifFalse t1 goto L1
```

Behavior:

```txt
If t1 == 0
Jump to L1
```

Otherwise:

```txt
Continue normally
```

---

# Goto Execution

Quadruple:

```txt
goto L1
```

Behavior:

```txt
Jump directly to label L1
```

---

# Labels

Example:

```txt
label L1
```

The interpreter creates:

```txt
labelMap
```

Example:

```txt
L1 → instruction 8
L2 → instruction 15
```

Used by:

```txt
goto
ifFalse
```

---

# Arithmetic Test

Input:

```nova
let x = 10;
let y = 20;
let sum = x + y;

print(sum);
```

Output:

```txt
30
```

Runtime Memory:

```txt
sum = 30
y = 20
x = 10
```

---

# While Loop Test

Input:

```nova
let x = 1;

while x < 5 {
    print(x);
    x = x + 1;
}
```

Output:

```txt
1
2
3
4
```

Runtime Memory:

```txt
x = 5
```

---

# If Else Test

Input:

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

Output:

```txt
10
```

Runtime Memory:

```txt
x = 10
y = 20
```

---

# Supported Instructions

The interpreter currently executes:

```txt
+
-
*
/
<
>
<=
>=
==
!=
=
print
ifFalse
goto
label
```

---

# Runtime Errors

Implemented:

## Undefined Variable

Example:

```txt
Runtime Error:
Variable 'x' not found.
```

---

## Division By Zero

Example:

```txt
Runtime Error:
Division by zero.
```

---

# Files Added

```txt
RuntimeEnvironment.h
RuntimeEnvironment.cpp

QuadrupleInterpreter.h
QuadrupleInterpreter.cpp
```

---

# Achievements

Implemented:

```txt
✓ Runtime Memory
✓ Runtime Scope Stack
✓ Variable Storage
✓ Variable Lookup
✓ Variable Assignment
✓ Program Counter
✓ Label Resolution
✓ Arithmetic Execution
✓ Conditional Execution
✓ Loop Execution
✓ Program Output
```

---

# Current Nova Architecture

```txt
Nova Source
      ↓
Lexer
      ↓
Token Stream
      ↓
Parser
      ↓
AST
      ↓
Semantic Analysis
      ↓
Three Address Code
      ↓
Quadruples
      ↓
Optimization
      ↓
Quadruple Interpreter
      ↓
Program Output
```

---

# Phase 13 Status

```txt
Status: COMPLETED
```

Completed Tasks:

```txt
✓ Runtime Variable Storage
✓ Runtime Scope Management
✓ Variable Lookup
✓ Variable Assignment
✓ Quadruple Execution Engine
✓ Conditional Execution
✓ Loop Execution
✓ Program Output
```

Deferred Until Functions:

```txt
Activation Records
Parameter Passing
Function Frames
Recursion Support
```

---

# Project Progress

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
Phase 9  ✓ Intermediate Code Generation
Phase 10 ⬜ Postfix Conversion
Phase 11 ✓ Quadruple Generation
Phase 12 ✓ Optimization
Phase 13 ✓ Runtime Environment
```

---

# Next Phase

```txt
Phase 14 — Code Generation
```

Goal:

```txt
Generate Bytecode Instructions
```

Example:

Nova:

```nova
let x = 10;
print(x);
```

Generated Bytecode:

```txt
PUSH 10
STORE x

LOAD x
PRINT
```

This bytecode will become the input for the Nova Virtual Machine in Phase 15.
