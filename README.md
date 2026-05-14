# TextJedi Lexical Analyzer

A standalone lexical analyzer (lexer) developed in **C** for the TextJedi programming language. This project was built as part of the Programming Languages coursework at Ege University.

## 🚀 Features
The analyzer scans a `.tj` source file character by character and outputs a `.lx` file containing the recognized tokens. It successfully identifies:
* **Keywords** (`new`, `int`, `text`, `size`, etc.)
* **Identifiers** (up to 30 characters)
* **Integer Constants** (unsigned)
* **String Constants** (unlimited size)
* **Operators** (`+`, `-`, `:=`)
* **Comments** (`/* ... */`) and **End of line marks** (`;`)

## 🛡️ Error Handling
The lexer includes robust error detection, throwing warnings directly to the terminal for:
- Identifiers exceeding the 30-character limit.
- Unclosed string constants.
- Unclosed comment blocks (A big lexeme left open).

## 🛠️ Usage
Compile the source code using GCC:
```bash
gcc src/main.c -o la

./la test/myscript