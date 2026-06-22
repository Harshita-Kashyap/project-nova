# Phase 1 — Nova Language Design

## Project

**Project Nova: Designing and Building a Complete Compiler from First Principles**

---

## Objective

The goal of Phase 1 is to design the basic syntax, tokens, keywords, grammar, and example programs for the Nova programming language.

---

## Language Name

**Nova**

---

## Version

**Nova v1**

---

## Design Decision

Nova v1 will be:

* Type inferred
* Integer-only
* Simple and beginner-friendly
* Designed for learning compiler construction

---

## Why Type Inferred?

Nova uses:

```nova
let x = 10;
```

instead of:

```nova
int x = 10;
```

This keeps the lexer and parser simpler because all variable declarations follow the same structure:

```txt
let IDENTIFIER = expression ;
```

Type checking can still happen later in the semantic analysis phase.

For Nova v1, every number is treated as an integer.

---

## Supported Features in Nova v1

* Variable declarations
* Assignment statements
* Arithmetic expressions
* Print statements
* If statements
* While loops
* Integer values
* Comparison operators
* Single-line comments

---

## Basic Syntax Rules

### Variable Declaration

```nova
let x = 10;
```

### Assignment

```nova
x = x + 1;
```

### Arithmetic

```nova
let sum = a + b * c;
```

### Print

```nova
print(sum);
```

### If Statement

```nova
if x > y {
    print(x);
}
```

### While Loop

```nova
while x < 100 {
    x = x + 1;
}
```

### Comment

```nova
// This is a comment
```

---

## Keywords

| Keyword | Meaning               |
| ------- | --------------------- |
| `let`   | Declare a variable    |
| `print` | Print a value         |
| `if`    | Conditional execution |
| `else`  | Alternative block     |
| `while` | Loop                  |

---

## Operators

### Arithmetic Operators

| Operator | Meaning        |
| -------- | -------------- |
| `+`      | Addition       |
| `-`      | Subtraction    |
| `*`      | Multiplication |
| `/`      | Division       |

### Assignment Operator

| Operator | Meaning    |
| -------- | ---------- |
| `=`      | Assignment |

### Comparison Operators

| Operator | Meaning                  |
| -------- | ------------------------ |
| `==`     | Equal to                 |
| `!=`     | Not equal to             |
| `>`      | Greater than             |
| `<`      | Less than                |
| `>=`     | Greater than or equal to |
| `<=`     | Less than or equal to    |

---

## Symbols

| Symbol | Meaning              |
| ------ | -------------------- |
| `;`    | Statement terminator |
| `(`    | Left parenthesis     |
| `)`    | Right parenthesis    |
| `{`    | Start block          |
| `}`    | End block            |

---

## Token Specification

| Token Type      | Example                  |
| --------------- | ------------------------ |
| `LET`           | `let`                    |
| `PRINT`         | `print`                  |
| `IF`            | `if`                     |
| `ELSE`          | `else`                   |
| `WHILE`         | `while`                  |
| `IDENTIFIER`    | `x`, `sum`, `totalMarks` |
| `NUMBER`        | `10`, `20`, `100`        |
| `ASSIGN`        | `=`                      |
| `PLUS`          | `+`                      |
| `MINUS`         | `-`                      |
| `STAR`          | `*`                      |
| `SLASH`         | `/`                      |
| `EQUAL_EQUAL`   | `==`                     |
| `BANG_EQUAL`    | `!=`                     |
| `GREATER`       | `>`                      |
| `GREATER_EQUAL` | `>=`                     |
| `LESS`          | `<`                      |
| `LESS_EQUAL`    | `<=`                     |
| `SEMICOLON`     | `;`                      |
| `LEFT_PAREN`    | `(`                      |
| `RIGHT_PAREN`   | `)`                      |
| `LEFT_BRACE`    | `{`                      |
| `RIGHT_BRACE`   | `}`                      |
| `EOF`           | End of file              |
| `INVALID`       | Unknown character        |

---

## Grammar Draft

### Program

```txt
program → statement* EOF
```

### Statements

```txt
statement → variableDeclaration
          | assignmentStatement
          | printStatement
          | ifStatement
          | whileStatement
```

### Variable Declaration

```txt
variableDeclaration → "let" IDENTIFIER "=" expression ";"
```

### Assignment Statement

```txt
assignmentStatement → IDENTIFIER "=" expression ";"
```

### Print Statement

```txt
printStatement → "print" "(" expression ")" ";"
```

### If Statement

```txt
ifStatement → "if" expression block
```

### While Statement

```txt
whileStatement → "while" expression block
```

### Block

```txt
block → "{" statement* "}"
```

### Expression Grammar

```txt
expression → comparison

comparison → addition ((">" | "<" | ">=" | "<=" | "==" | "!=") addition)*

addition → multiplication (("+" | "-") multiplication)*

multiplication → primary (("*" | "/") primary)*

primary → NUMBER
        | IDENTIFIER
        | "(" expression ")"
```

---

## Operator Precedence

Highest to lowest:

| Priority | Operators                        |
| -------- | -------------------------------- |
| 1        | `()`                             |
| 2        | `*`, `/`                         |
| 3        | `+`, `-`                         |
| 4        | `>`, `<`, `>=`, `<=`, `==`, `!=` |
| 5        | `=`                              |

---

## Example Program

```nova
// Basic Nova program

let x = 10;
let y = 20;

let sum = x + y;

print(sum);
```

Expected output:

```txt
30
```

---

## Phase 1 Checklist

* [x] Language name selected
* [x] Type inference selected
* [x] Integer-only v1 finalized
* [x] Keywords finalized
* [x] Operators finalized
* [x] Token specification completed
* [x] Grammar draft completed
* [x] Example programs created

---

## Status

**Phase 1 Completed**
