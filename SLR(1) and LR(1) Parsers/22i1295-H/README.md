# LL(1), SLR(1), and LR(1) Parser Project

## Programming language
C++

## Compilation instructions
From the `src/` directory:
```bash
g++ -std=c++17 main.cpp -o main
```

## Execution instructions
```bash
./main
```
Optional custom files:
```bash
./main <grammar_file> <input_file>
```

## Input file format specification
The program reads a grammar file and an input-string file from the `input/` folder. Grammar lines use one production per line. Input strings are read one line at a time.

## Grammar file format
```text
NonTerminal -> production1 | production2 | ...
```
Use `@` for epsilon.

## Input string file format
Each line is one input string. Tokens must be space-separated.

## Sample grammar and input files
`grammar2.txt` contains the expression grammar with addition and multiplication. `input_valid.txt` contains valid expressions. `input_invalid.txt` contains invalid expressions. `grammar3.txt` is the classic SLR(1) conflict example. `grammar_with_conflict.txt` is a dangling-else style grammar.

## Known limitations
Inputs must be space-separated, epsilon is represented with `@`, and the implementation is intended for grammars used in the assignment tests.
