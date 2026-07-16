
# READ ME FILE

## Name
Ahmad Haaroon    22I-1295
## Programming Language
C++
## Compilation Instructions
To compile the project, use a C++ compiler such as `g++`.

### Command:
```bash
g++ main.cpp -o parser
```

> Make sure all `.cpp` files are in the same directory or properly included.

---
## Execution Instructions
### Run the program:
```bash
./parser
```

### Optional:
You can also provide custom file paths:

```bash
./parser <grammar_file> <input_file>
```

---

## Input File Format Specification
The program reads input from the `input/` folder:

* Grammar file
* Input string file

Each input string is processed **line by line**.
---

## Grammar File Format
* One production per line
* Format:

  ```
  NonTerminal -> production1 | production2 | ...
  ```
* Use `->` as the arrow
* Use `|` to separate alternatives
* Terminals: lowercase symbols (`id`, `+`, `*`, etc.)
* Non-terminals: start with uppercase (`Expr`, `Term`, etc.)
* Epsilon is represented as `@`
* Start rules/productions are listed at the top of the file

### Example:
```
Expr -> Expr + Term | Expr - Term | Term
Term -> Term * Factor | Factor
Factor -> ( Expr ) | id
```

---

## Input String File Format
* Each line represents a **separate input string**
* Tokens must be **space-separated**

### Example:
```
id + id * id
( id + id ) * id
id
```

---

## Sample Grammar and Input Explanation
### Grammar:
After transformation, the grammar becomes LL(1):

```
Expr -> Term ExprPrimePrime
ExprPrimePrime -> ExprPrime ExprPrimePrime | @
ExprPrime -> + Term | - Term
Term -> Factor TermPrime
TermPrime -> * Factor TermPrime | @
Factor -> ( Expr ) | id
```

### Input Example:
```
id + id * id
```

### Explanation:
* The parser uses a stack-based LL(1) approach
* It constructs a parse table using FIRST and FOLLOW sets
* The input is parsed step-by-step using the table
* A parse tree is generated for valid inputs

---

## Output
The program generates output files in the `output/` folder:

* `output_n.txt` → Parsing result (Accepted/Rejected + errors)
* `parse_tree_n.txt` → Parse tree

---

## Known Limitations
* Tokens must be **space-separated** (e.g., `id + id`, not `id+id`)
* Only supports **LL(1) grammars**
* No advanced error recovery (parser stops at first major error)
* Assumes correct grammar formatting (invalid grammar may cause issues)
* Multi-character terminals are supported only if space-separated

---

## Summary
This program:

1. Reads a CFG from file
2. Removes left recursion and left factoring
3. Computes FIRST and FOLLOW sets
4. Constructs an LL(1) parsing table
5. Parses input strings using a stack-based approach
6. Generates parse trees and error reports
---
