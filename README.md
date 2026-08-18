# Lexical Analyzer in C

A C-based lexical analyzer designed to parse source code, strip single and multi-line comments, handle whitespaces, and identify language tokens such as keywords, operators, and identifiers.

## Project Poster

![Lexical Analyzer Poster](poster_image.png)

## Features
- Token recognition for keywords, operators, and literals.
- Strips single-line (`//`) and multi-line (`/* ... */`) comments automatically.
- Multi-file modular C architecture with `Makefile` build integration.

## Getting Started

### Prerequisites
- GCC Compiler
- GNU Make

### Build and Run
```bash
make
./lex_analyzer
