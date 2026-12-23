A lightweight lexical analyzer written in C that reads a C source file, extracts tokens, classifies them, and generates a basic symbol table. This academic project demonstrates the first phase of compiler design using standard C libraries.

## Features

- Recognizes 32 traditional C keywords.
- Identifies identifiers, operators, literals and delimiters.
- Recognizes single-character and supported multi-character operators.
- Skips whitespace, comments and preprocessor directive lines.
- Handles quoted strings, character literals and escaped characters during token extraction.
- Generates a basic symbol table containing variable names and data types.
- Uses modular functions for token extraction and classification.

## How It Works

```mermaid
flowchart TD
    A[Open input.c] --> B[Extract next token]
    B --> C{Token available?}
    C -->|Yes| D[Classify token]
    D --> E[Print token and type]
    E --> F[Update symbol table when applicable]
    F --> B
    C -->|No| G[Display symbol table]
    G --> H[Close program]
```

## Token Classification

| Token type | Examples |
| --- | --- |
| Keyword | `int`, `float`, `return` |
| Identifier | `main`, `total`, `count` |
| Operator | `+`, `+=`, `==`, `<<=` |
| Literal | `10`, `3.14`, `'A'`, `"Hello"` |
| Delimiter | `;`, `,`, `(`, `)`, `{`, `}` |
| Unknown | Unrecognized tokens |

## Getting Started

### Prerequisites

- A C compiler such as GCC or Clang.
- A terminal or command prompt.

### Compile and Run

Place `lexical_analyzer.c` and `input.c` in the same directory. Open a terminal in that directory and compile:

```bash
gcc -std=c99 -Wall -Wextra lexical_analyzer.c -o lexical_analyzer
```

On Linux or macOS:

```bash
./lexical_analyzer
```

On Windows (PowerShell):

```powershell
.\lexical_analyzer.exe
```

The program reads `input.c` from the current working directory and displays the classified tokens and symbol table in the terminal.

## Example

### Sample Input (`input.c`)

```c
int main() {
    int a = 10;
    float b = 2.5;
    a += 5;
    return 0;
}
```

### Expected Output

```text
TOKEN                TYPE
-----------------------------------
int                  Keyword
main                 Identifier
(                    Delimiter
)                    Delimiter
{                    Delimiter
int                  Keyword
a                    Identifier
=                    Operator
10                   Literal
;                    Delimiter
float                Keyword
b                    Identifier
=                    Operator
2.5                  Literal
;                    Delimiter
a                    Identifier
+=                   Operator
5                    Literal
;                    Delimiter
return               Keyword
0                    Literal
;                    Delimiter
}                    Delimiter

SYMBOL TABLE
-----------------------------------
VARIABLE             DATA TYPE
a                    int
b                    float
```

## Core Functions

| Function | Purpose |
| --- | --- |
| `getToken()` | Extracts the next token from the source file. |
| `isKeyword()` | Checks whether a token is a recognized keyword. |
| `isIdentifier()` | Checks identifier naming rules and excludes keywords. |
| `isOperator()` | Checks the supported operator list. |
| `isLiteral()` | Recognizes supported numeric and quoted literals. |
| `isDelimiter()` | Recognizes delimiter characters. |
| `isDatatype()` | Checks supported variable data types. |
| `addSymbol()` | Adds a variable and its type to the symbol table, avoiding duplicate names. |

## Concepts Demonstrated

File handling (`fopen`, `fgetc`, `ungetc`, `fclose`), strings, arrays, structures, pointers, character classification, modular programming and lexical analysis.

## Limitations

This is an educational implementation, not a complete standards-compliant C lexer. It supports a subset of C literal formats and declarations, does not perform macro expansion or scope-aware symbol tracking, and uses fixed-size storage for tokens and symbol entries. Scientific notation, hexadecimal literals and complex declarations are not fully supported.

## Academic Project

Developed as a C programming project at PSG College of Technology, Coimbatore.

The project demonstrates how raw source code can be converted into meaningful tokens before subsequent stages of compilation.
