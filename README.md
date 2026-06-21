# C-AST-Compiler: A Modular Math Expression Evaluator

A highly structured, production-grade **Compiler Front-end** implemented in pure C to tokenize, parse, and evaluate mathematical expressions. This project bypasses legacy tightly coupled Flex/Bison patterns by implementing an isolated, **Vector-backed token pipeline** that cleanly separates lexical analysis from syntactic parsing.

By leveraging a custom dynamic array and context-free grammar, it dynamically resolves operational hierarchy, operator precedence, and parenthetical nesting via an **Abstract Syntax Tree (AST)**.

---

## 🚀 Key Architectural Features

- **Isolated Compiler Pipeline:** Decouples token collection from grammar parsing. Tokens are gathered entirely in the lexical phase (`flex_lex()`) and consumed sequentially by the syntactic phase (`yyparse()`).
- **Custom Dynamic Array (Vector):** Implements a heap-allocated, zero-dependency `vector_t` data structure to handle variable-length token streams safely.
- **Abstract Syntax Tree (AST):** Builds an operational tree topology on the heap, enabling mathematical calculation via depth-first recursive evaluation.
- **Advanced Precedence Handling:** Flawlessly resolves operator priorities (`POWER` over `MULT/DIV` over `PLUS/MINUS`).
- **Mathematical Associativity Realization:** 
  - **Left-Associative** (`%left`) execution for standard algebra (`+`, `-`, `*`, `/`).
  - **Right-Associative** (`%right`) evaluation for exponentiation (`POWER`, e.g., `2^3^2` correctly parsed as `2^(3^2) = 512`).
  - **Unary Correction** (`%prec UNARY`) to transform signs automatically (e.g., `-5` maps to `0 - 5`).
- **Industrial Code Layout:** Enforces enterprise code cleanliness by dividing the workspace into `headers/`, `src/`, and isolating dynamic build objects within `obj/`.
- **Custom Hash Table:** Implements a fixed size hash table, `hash_table_t`. This structure stores variables defined by users.

---

## 📐 Compiler Pipeline Flowchart

```text
[Input String] ➡️ Flex Lexer (-Pflex_) ➡️ [Custom Tokens Vector] ➡️ Bison Parser (yylex bridge) ➡️ [AST Node Factory] ➡️ Recursive Evaluation ➡️ Result Output
```

---

## 📂 Project Directory Taxonomy

```text
├── main.c              # Application orchestrator & REPL (Read-Eval-Print Loop)
├── parser.y            # Bison Grammar blueprint & Vector consumer bridge
├── lexer.l             # Flex scanner generating unified token structures
├── Makefile            # Advanced build system compiling binaries explicitly
├── headers/            # Strictly isolated application interfaces (.h)
│   ├── ast.h
│   ├── parser.tab.h    # Automatically relocated by Makefile
│   ├── token.h
│   ├── vector.h
│   └── hash_table.h
├── src/                # Encapsulated module logic (.c)
│   ├── ast.c
│   ├── token.c
│   ├── vector.c
│   └── hash_table.c
└── obj/                # Auto-generated artifact folder for object files (.o)
```

---

## 🛠️ Automated Compilation & Verification

The project includes an optimized `Makefile` enforcing safety and compliance (`-Wextra`, `-Werror`) while linking the Linux core math module (`-lm`) seamlessly.

### Build Commands

**Compile the binary cleanly:**
```bash
make
```

**Launch the interactive shell:**
```bash
./calculator
```

**Wipe the build directory and dynamic cache:**
```bash
make clean
```

---

## 💻 Sample Interactive Demonstration (REPL)

Executing `./calculator` opens a mathematical shell. Behind the scenes, strings are converted to tokens, restructured into an AST, evaluated recursively, and printed instantly:

### Session:
```text
> 5 + 3 * 2
11.00
> (10 - 2) / 4
2.00
> 2 ^ 3 ^ 2
512.00
> -5 + 10
5.00
```

---

## 🛡️ Memory Integrity & Safety Validation

Memory safety is a fundamental pillar of this project's runtime behavior. All dynamically allocated array blocks, cloned strings (`strdup`), and recursive tree branches are safely tracked and destroyed upon completion of each computational cycle.

Verified completely clean using **Valgrind Memcheck**:
```bash
valgrind --leak-check=full ./calculator
```
*Output: `All heap blocks were freed -- no leaks are possible (zero errors).`*

---

## 🧠 Demonstrated Computer Science Domain Expertise

Developing this architecture has validated and proven strong foundational capabilities in:
1. **Automata & Language Recognition:** Constructing Flex states to scan raw text into precise lexemes.
2. **Context-Free Grammars (CFG):** Designing unambiguous LALR(1) grammars using Bison shift/reduce pipelines.
3. **Recursive Pointer Topologies:** Handling memory mutations, dynamic unions, tree balancing, and traversal semantics inside highly restricted systems.

