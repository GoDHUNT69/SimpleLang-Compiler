# SimpleLang Compiler Documentation

## 1. Introduction

**SimpleLang** is a minimal, educational programming language designed to demonstrate the internal working of a compiler. The primary objective of SimpleLang is to illustrate how high‑level language constructs are translated into low‑level instructions.

The **8‑bit CPU is used for testing and validation** to execute the generated code. The focus of this project is the **compiler**.
LINK:https://github.com/lightcode/8bit-computer

---

## 2. Design Goals

* Keep the language and compiler simple and understandable
* Demonstrate all major compiler phases
* Avoid unnecessary abstraction and complexity
* Produce deterministic and verifiable output

---

## 3. SimpleLang Language Overview

### 3.1 Supported Features

* Integer variable declarations
* Assignment statements
* Arithmetic operations: `+`, `-`
* Conditional execution using `if`

### 3.2 Example Program

```c
int a;
int b;
int c;

a = 10;
b = 20;
c = a + b;

if (c == 30) {
    a = b;
}
```

---

## 4. Compiler Architecture

The SimpleLang compiler follows a **classical multi‑stage compiler pipeline**.

```
Source Code
   ↓
Lexical Analysis
   ↓
Syntax Analysis
   ↓
Abstract Syntax Tree (AST)
   ↓
Code Generation
   ↓
Assembly Output
```

The generated assembly is later executed on an 8‑bit CPU purely for validation.

---

## 5. Lexical Analysis (Lexer)

The lexer is implemented using **Flex**.

### 5.1 Responsibilities

* Read source code as a character stream
* Identify keywords, identifiers, literals, and operators
* Convert characters into tokens

### 5.2 Token Categories

| Token    | Description                  |
| -------- | ---------------------------- |
| `INT`    | Variable declaration keyword |
| `IDENT`  | Variable identifier          |
| `NUMBER` | Integer literal              |
| `IF`     | Conditional keyword          |
| `PLUS`   | Addition operator            |
| `MINUS`  | Subtraction operator         |
| `EQ`     | Equality comparison (`==`)   |
| `ASSIGN` | Assignment (`=`)             |

The lexer performs **no semantic analysis**; it only classifies input text.

---

## 6. Syntax Analysis (Parser)

The parser is implemented using **Bison**.

### 6.1 Responsibilities

* Validate grammatical correctness of token sequences
* Enforce language syntax rules
* Construct the Abstract Syntax Tree (AST)

### 6.2 Grammar Structure

The grammar defines rules for:

* Declarations
* Assignments
* Expressions
* Conditional statements

Only syntactically valid programs are converted into an AST.

---

## 7. Abstract Syntax Tree (AST)

The AST is a hierarchical representation of the program structure.

### 7.1 Purpose of the AST

* Separates syntax from semantics
* Simplifies code generation
* Allows structured traversal of program logic

### 7.2 AST Node Types

| Node Type        | Meaning               |
| ---------------- | --------------------- |
| Declaration      | Variable declaration  |
| Assignment       | Variable assignment   |
| Number           | Integer literal       |
| Variable         | Variable reference    |
| Binary Operation | `+` or `-` expression |
| If Statement     | Conditional execution |
| Sequence         | List of statements    |

### 7.3 Example AST

For the statement:

```c
c = a + b;
```

AST representation:

```
ASSIGN
 ├── VAR(c)
 └── ADD
      ├── VAR(a)
      └── VAR(b)
```

---

## 8. Code Generation

Code generation converts the AST into low‑level assembly instructions.

### 8.1 Design Strategy

* Stack‑based expression evaluation
* No register allocation algorithm
* Explicit memory accesses for variables

### 8.2 Expression Translation

High‑level expression:

```c
a + b
```

Generated assembly:

```asm
lda %a
push A
lda %b
push A
pop B
pop A
add
```

---

## 9. Conditional Translation

### 9.1 High‑Level Construct

```c
if (c == d) {
    a = b;
}
```

### 9.2 Generated Logic

* Load left operand
* Load right operand
* Compare values
* Conditionally jump over the body

```asm
lda %c
ldi B %d
cmp
jnz %if_end

lda %b
sta %a

if_end:
```

---

## 10. Assembly Output

The compiler emits **human‑readable assembly code**.

Characteristics:

* Explicit instructions
* Symbolic labels
* `.data` section for variables

This output is the **final product of the compiler**.

---

## 11. Role of the 8‑bit CPU

The 8‑bit CPU is **not part of the compiler design**.

It is used only to:

* Validate correctness of generated code
* Observe runtime behavior
* Confirm control‑flow correctness

The compiler is independent of the CPU implementation.

---

## 12. Verification

Correctness is verified by:

* Inspecting generated assembly
* Running test programs
* Observing final memory state

The CPU execution confirms that the compiler output behaves as expected.

---

## 13. Design Choices and Rationale

### 13.1 Simplicity

SimpleLang avoids advanced features to keep the compiler understandable and debuggable.

### 13.2 Stack‑Based Code Generation

Chosen to:

* Reduce complexity
* Avoid register allocation
* Match educational goals

### 13.3 Minimal Abstraction

AST nodes are simple structures rather than deep class hierarchies, making behavior explicit.

---

## 14. Limitations

* No loops
* No functions
* No type system
* No optimizations

These limitations are intentional.

---

## 15. Conclusion

The SimpleLang compiler demonstrates how a high‑level language is processed through lexical analysis, parsing, AST construction, and code generation. The 8‑bit CPU serves only as a validation platform, while the compiler itself remains the central focus of the project.

---

**Status:** ✅ Compiler complete and verified
