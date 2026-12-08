# Advcalc

Advcalc is a small interactive interpreter for arithmetic expressions, written in C.
It reads one line at a time from standard input, parses it with a recursive-descent
parser built from a BNF grammar, and prints the result immediately.

The program was originally written as a university course project. This repository
contains a cleaned-up version: the monolithic source file is split into focused
modules, the global mutable state is gone, and the expression parser is separated
from the tokenizer and the variable store.

## Features

- Integer arithmetic with the usual precedence: `*` binds tighter than `+`/`-`,
  which bind tighter than `&`, which binds tighter than `|`.
- Parenthesised sub-expressions.
- Variable assignment (`x = 1 + 2`) and lookup. Undefined variables evaluate to `0`.
- Bitwise functions: `xor(a, b)`, `ls(a, b)` (left shift), `rs(a, b)` (right shift),
  `lr(a, b)` (rotate left), `rr(a, b)` (rotate right), and the prefix operator `not(a)`.
- Hexadecimal and octal literals are accepted (`0x10` is `16`).
- `%` starts a comment that runs to the end of the line.
- Invalid input prints `Error!` instead of terminating the program.

## Project layout

```
.
├── Makefile
├── README.md
├── src
│   ├── lexer.c        # Turns a line into tokens
│   ├── lexer.h
│   ├── main.c         # REPL: reads lines, dispatches to expression/assignment
│   ├── parser.c       # Recursive-descent parser and evaluator
│   ├── parser.h
│   ├── symbol_table.c # Variable names and values
│   ├── symbol_table.h
│   ├── token.c        # Token predicates shared by the parser
│   └── token.h
└── tests
    ├── session.expected
    └── session.in
```

## Building

```sh
make
```

This produces the `advcalc` executable in the repository root.

## Running

```sh
./advcalc
```

Then type an expression and press Enter. End the session with `Ctrl+D`.

```
> x = 1
> y = 3 + x * (5 + 7)
> y
15
> xor(350, 65)
287
> (3 + 5))
Error!
> (((1+3))) * (7 - 2) % comment
20
```

Assignments do not print anything. Reassigning an existing variable updates it.

## Grammar

```
<expression>    -> <variable> "=" <or> | <or>
<or>            -> <and> ("|" <and>)*
<and>           -> <additive> ("&" <additive>)*
<additive>      -> <multiplicative> (("+" | "-") <multiplicative>)*
<multiplicative>-> <factor> ("*" <factor>)*
<factor>        -> <constant> | <variable> | <function> | "not(" <or> ")"
                 | "(" <or> ")"
<function>      -> "xor(" <or> "," <or> ")" | "ls(" <or> "," <or> ")"
                 | "rs(" <or> "," <or> ")"  | "lr(" <or> "," <or> ")"
                 | "rr(" <or> "," <or> ")"
```

## How it works

Parsing and evaluation happen in a single pass. Every grammar rule above is one
function in `src/parser.c`, and each function returns the value of the text it
consumed. The parser keeps exactly one token of lookahead, so `|`, `&`, `+`, `-`
and `*` can be recognised without backtracking.

`Parser` owns all state that used to live in file-scope variables: the lexer
position, the lookahead token and an error flag. Once the flag is set the whole
parse unwinds and the caller prints `Error!`. Variables live in `SymbolTable`,
which is a fixed-capacity array of names and values passed explicitly to the
parser, so a single process can hold many independent parses.

The input line is dispatched by `src/main.c`:

1. Strip the comment that starts at `%`.
2. Trim surrounding whitespace; an empty statement is ignored.
3. If the statement contains `=`, parse the left-hand side as a variable name and
   evaluate the right-hand side as an expression, storing the result.
4. Otherwise evaluate the statement as an expression and print the value.

## Tests

```sh
make test
```

The target runs the interpreter on `tests/session.in` and diffs the output
against `tests/session.expected`. The expected file was produced by the original
implementation, so the test also guards the behaviour of the refactor.

## Notes and limitations

- Values are 64-bit signed integers; there is no floating point support.
- Variable names are alphabetic only. Names that collide with the keywords
  `not`, `xor`, `ls`, `rs`, `lr` and `rr` cannot be assigned.
- Rotations by `0` or `64` positions rely on the hardware shift semantics and are
  not guarded.
- The symbol table holds at most 128 variables; assignments beyond that are
  silently ignored.
