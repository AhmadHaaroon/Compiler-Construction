# JSON to XML Translator

## Team
- Roll Number 1 — Name
- Roll Number 2 — Name
- Section: X

---

## Build Instructions

Make sure you have Flex, Bison, and g++ installed (see installation guide).

```bash
make
```

To clean generated files and rebuild from scratch:

```bash
make clean
make
```

---

## Run Instructions

```bash
./json2xml < input.json
```

Or type JSON directly (press `Ctrl+D` when done):

```bash
./json2xml
```

Run all tests and compare output to expected XML:

```bash
make test
```

---

## AST Structure

The AST uses a single `ASTNode` struct (defined in `ast.h`) with a `NodeType` enum.

### Node Types

| Type     | Description                          | Fields used              |
|----------|--------------------------------------|--------------------------|
| OBJECT   | A JSON object `{ ... }`              | `pairs` vector           |
| ARRAY    | A JSON array `[ ... ]`               | `children` vector        |
| STRING   | A string value `"hello"`             | `value` string           |
| NUMBER   | A numeric value `42` or `3.14`       | `value` string           |
| BOOL     | `true` or `false`                    | `value` string           |
| NUL      | JSON `null`                          | nothing                  |

### Design Decisions

- **OBJECT** nodes store a `std::vector<std::pair<std::string, ASTNode*>>` — a list of (key, child) pairs in order.
- **ARRAY** nodes store a `std::vector<ASTNode*>` — a list of child nodes in order.
- **Scalar** nodes (STRING, NUMBER, BOOL) store their value as a `std::string`.
- The **destructor** (`~ASTNode()`) recursively deletes all children, so `delete root_node` cleans up the entire tree.
- There is no separate `ast.cpp` — the struct is fully defined in `ast.h`.

---

## File Structure

```
json2xml/
├── scanner.l       — Flex lexer: tokenizes JSON input
├── parser.y        — Bison parser: validates grammar, builds AST, contains main()
├── ast.h           — ASTNode struct definition
├── xml_gen.h       — XML generator header
├── xml_gen.cpp     — Traverses AST and prints XML; also prints AST (bonus)
├── Makefile        — Build and test instructions
├── README.md       — This file
└── tests/          — Test JSON files and expected XML outputs
```

The following files are **auto-generated** by `make` and should not be edited:
- `parser.tab.cpp` / `parser.tab.h` (from Bison)
- `lex.yy.cpp` (from Flex)

---

## Assumptions and Limitations

- JSON keys are assumed to be valid XML tag names (as stated in the assignment).
- Supported escape sequences inside strings: `\"`, `\\`, `\n`, `\t`.
- Scientific notation is supported (e.g. `1.5e10`).
- The program stops at the first lexical or syntax error and prints a message with line and column number.
- Input must come from stdin (standard input redirection with `<`).

---

## Bonus Features Implemented

- **Pretty-printed XML** — output is indented for readability (+2)
- **AST printing** — `print_ast()` in `xml_gen.cpp`; uncomment in `parser.y` to enable (+2)
- **Column-based error messages** — errors include line and column number (+2)
- **Scientific notation** — the lexer NUMBER rule accepts `1.5e10`, `2E-3`, etc. (+2)
