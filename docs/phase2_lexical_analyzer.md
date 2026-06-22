# Phase 2 — Lexical Analyzer

## Project

**Project Nova: Designing and Building a Complete Compiler from First Principles**

---

## Objective

The goal of Phase 2 is to build the lexical analyzer for Nova.

The lexical analyzer converts raw source code into tokens.

---

## What is Lexical Analysis?

Lexical analysis is the first phase of a compiler.

It reads the source code character by character and groups meaningful characters into tokens.

Example source code:

```nova
let x = 10;
```

Token output:

```txt
LET
IDENTIFIER(x)
ASSIGN
NUMBER(10)
SEMICOLON
EOF
```

---

## Role of Lexical Analyzer

The lexer performs the following tasks:

* Reads source code
* Removes whitespace
* Ignores comments
* Groups characters into tokens
* Recognizes keywords
* Recognizes identifiers
* Recognizes numbers
* Recognizes operators
* Detects invalid characters

---

## Input and Output

### Input

```nova
let x = 10;
```

### Output

```txt
LET -> let
IDENTIFIER -> x
ASSIGN -> =
NUMBER -> 10
SEMICOLON -> ;
EOF
```

---

## TokenType Enum

Nova v1 uses the following token types:

```cpp
enum class TokenType {
    PLUS,
    MINUS,
    STAR,
    SLASH,
    ASSIGN,
    SEMICOLON,
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,

    EQUAL_EQUAL,
    BANG_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,

    IDENTIFIER,
    NUMBER,

    LET,
    PRINT,
    IF,
    ELSE,
    WHILE,

    END_OF_FILE,
    INVALID
};
```

---

## Token Structure

Each token stores:

* Token type
* Lexeme
* Line number

```cpp
struct Token {
    TokenType type;
    string lexeme;
    int line;

    Token(TokenType type, string lexeme, int line)
        : type(type), lexeme(lexeme), line(line) {}
};
```

---

## Important Terms

### Token

A token is a meaningful unit of source code.

Example:

```nova
let
```

Token:

```txt
LET
```

---

### Lexeme

A lexeme is the actual text from the source code.

Example:

```nova
let x = 10;
```

For token `IDENTIFIER`, the lexeme is:

```txt
x
```

---

### Keyword

A keyword is a reserved word in the language.

Nova keywords:

```txt
let
print
if
else
while
```

---

### Identifier

An identifier is a user-defined name.

Examples:

```txt
x
sum
totalMarks
```

---

## Lexer Rules

### Whitespace

Spaces, tabs, and carriage returns are ignored.

```nova
let       x      =      10;
```

is treated the same as:

```nova
let x = 10;
```

---

### New Lines

New lines increase the line count.

This helps report errors with line numbers.

---

### Comments

Nova supports single-line comments.

```nova
// This is a comment
```

The lexer ignores everything after `//` until the next line.

---

### Numbers

Nova v1 supports integers only.

Valid:

```nova
10
100
999
```

Invalid for v1:

```nova
3.14
```

---

### Identifiers

Identifiers can contain:

* Letters
* Digits
* Underscore

But they should start with a letter or underscore.

Valid:

```nova
x
sum
total_marks
_count
```

---

### Operators

Nova supports:

```txt
+ - * / = == != > >= < <=
```

---

## Completed Lexer Features

* [x] Created `TokenType` enum
* [x] Created `Token` structure
* [x] Implemented scanner
* [x] Handled whitespace
* [x] Handled new lines
* [x] Handled single-line comments
* [x] Handled identifiers
* [x] Handled keywords
* [x] Handled operators
* [x] Handled numbers
* [x] Handled invalid characters
* [x] Added EOF token

---

## Postponed Feature

Strings are postponed because Nova v1 is integer-only.

* [ ] Handle strings — planned for future Nova version

---

## Test Program

```nova
// This is a Nova program

let x = 10;
let y = 20;

let sum = x + y;

print(sum);

if x > y {
    print(x);
}

while x < 100 {
    x = x + 1;
}
```

---

## Actual Output

```txt
LET -> let at line 4
IDENTIFIER -> x at line 4
ASSIGN -> = at line 4
NUMBER -> 10 at line 4
SEMICOLON -> ; at line 4
LET -> let at line 5
IDENTIFIER -> y at line 5
ASSIGN -> = at line 5
NUMBER -> 20 at line 5
SEMICOLON -> ; at line 5
LET -> let at line 7
IDENTIFIER -> sum at line 7
ASSIGN -> = at line 7
IDENTIFIER -> x at line 7
PLUS -> + at line 7
IDENTIFIER -> y at line 7
SEMICOLON -> ; at line 7
PRINT -> print at line 9
LEFT_PAREN -> ( at line 9
IDENTIFIER -> sum at line 9
RIGHT_PAREN -> ) at line 9
SEMICOLON -> ; at line 9
IF -> if at line 11
IDENTIFIER -> x at line 11
GREATER -> > at line 11
IDENTIFIER -> y at line 11
LEFT_BRACE -> { at line 11
PRINT -> print at line 12
LEFT_PAREN -> ( at line 12
IDENTIFIER -> x at line 12
RIGHT_PAREN -> ) at line 12
SEMICOLON -> ; at line 12
RIGHT_BRACE -> } at line 13
WHILE -> while at line 15
IDENTIFIER -> x at line 15
LESS -> < at line 15
NUMBER -> 100 at line 15
LEFT_BRACE -> { at line 15
IDENTIFIER -> x at line 16
ASSIGN -> = at line 16
IDENTIFIER -> x at line 16
PLUS -> + at line 16
NUMBER -> 1 at line 16
SEMICOLON -> ; at line 16
RIGHT_BRACE -> } at line 17
EOF ->  at line 18
```

---

## Compilation Command

From inside the `src` folder:

```bash
g++ lexer.cpp -o lexer
./lexer
```

Windows PowerShell:

```powershell
g++ lexer.cpp -o lexer
./lexer
```

---

## Suggested File Location

```txt
ProjectNova/
│
├── docs/
│   ├── phase0_compiler_fundamentals.md
│   ├── phase1_language_design.md
│   └── phase2_lexical_analyzer.md
│
└── src/
    └── lexer.cpp
```

---

## Phase 2 Status

**Phase 2 Lexer Foundation Completed**
