# Phase 0 — Compiler Fundamentals

## Project

**Project Nova: Designing and Building a Complete Compiler from First Principles**

---

## Objective

The goal of Phase 0 is to understand the basic foundation of compiler design before writing actual compiler code.

---

## What is a Compiler?

A compiler is a software program that translates source code written in a high-level programming language into a lower-level form such as assembly code, machine code, bytecode, or an intermediate representation.

Example:

```c
int x = 10;
```

May eventually become machine-level instructions.

---

## Compiler vs Interpreter

| Compiler                                      | Interpreter                               |
| --------------------------------------------- | ----------------------------------------- |
| Translates the whole program before execution | Executes code line by line                |
| Usually generates executable/object code      | Usually does not generate executable file |
| Errors are detected before execution          | Errors are detected during execution      |
| Execution is faster after compilation         | Execution is comparatively slower         |
| Examples: C, C++                              | Examples: Python, JavaScript              |

Important note:

A compiler does not execute the program.
It translates the program.
The CPU executes the final machine code.

---

## Source Code to Machine Code Pipeline

```txt
Source Code
    ↓
Compiler
    ↓
Assembly Code
    ↓
Assembler
    ↓
Object File
    ↓
Linker
    ↓
Executable File
    ↓
Loader
    ↓
Main Memory
    ↓
CPU Execution
```

---

## Compiler Phases

```txt
Source Program
    ↓
Lexical Analysis
    ↓
Syntax Analysis
    ↓
Semantic Analysis
    ↓
Intermediate Code Generation
    ↓
Code Optimization
    ↓
Code Generation
    ↓
Target Program
```

---

## Lexical Analysis

Lexical analysis converts source code into tokens.

Example:

```nova
let x = 10;
```

Tokens:

```txt
LET
IDENTIFIER(x)
ASSIGN
NUMBER(10)
SEMICOLON
```

---

## Syntax Analysis

Syntax analysis checks whether tokens follow the grammar of the language.

Example:

```nova
let x = 10;
```

The parser checks whether this is a valid declaration statement.

---

## Semantic Analysis

Semantic analysis checks whether the program makes logical sense.

Example:

```c
int x = "hello";
```

This is grammatically valid in structure but semantically invalid because an integer variable cannot store a string.

---

## Intermediate Code Generation

Intermediate code is a machine-independent representation of the program.

Example:

```nova
z = x + y;
```

Three Address Code:

```txt
t1 = x + y
z = t1
```

---

## Code Optimization

Optimization improves intermediate code without changing program meaning.

Example:

Before:

```txt
x = 2 + 3
```

After:

```txt
x = 5
```

---

## Code Generation

Code generation converts intermediate code into target machine-like instructions.

Example:

```txt
t1 = x + y
```

Pseudo assembly:

```txt
LOAD x
LOAD y
ADD
STORE t1
```

---

## Frontend and Backend

### Frontend

The frontend understands the source program.

Includes:

* Lexical Analysis
* Syntax Analysis
* Semantic Analysis

### Backend

The backend translates and optimizes the program.

Includes:

* Intermediate Code Generation
* Code Optimization
* Code Generation

---

## Assembler

The assembler converts assembly code into machine code.

```txt
Assembly Code → Machine Code
```

---

## Linker

The linker combines object files and libraries into one executable file.

Example:

```txt
main.o + library code → program.exe
```

---

## Loader

The loader loads the executable file into main memory and prepares it for execution.

---

## Phase 0 Checklist

* [x] Compiler
* [x] Interpreter
* [x] Assembler
* [x] Linker
* [x] Loader
* [x] Compiler phases
* [x] Frontend and backend
* [x] Source code to machine code pipeline

---

## Status

**Phase 0 Completed**
