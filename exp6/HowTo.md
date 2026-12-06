# Experiment 6 — Design and Implementation of a Lexical Analyzer

![Difficulty: Easy](https://img.shields.io/badge/Difficulty-Easy-brightgreen)

**Tool:** C compiler (GCC or Clang)  
**Language:** C  
**Required file:** [Experiment6-LexicalAnalyzer.c](Experiment6-LexicalAnalyzer.c)

## 1. Aim

To implement a simple lexical analyzer in C that reads a statement and classifies its lexemes as keywords, identifiers, operators, integer literals or special symbols.

Unlike an automata simulation, this experiment does not require JFLAP or a `.jff` file. It requires a C compiler and a terminal.

## 2. Understand the experiment

A lexical analyzer (scanner) is the first phase of a compiler. It reads characters and groups them into tokens. The parser then checks their arrangement against grammar rules.

For example, the statement `int marks = 100;` contains these five tokens:

| Lexeme (actual text) | Token category |
| --- | --- |
| `int` | Keyword |
| `marks` | Identifier |
| `=` | Operator |
| `100` | Literal |
| `;` | Special Symbol |

A keyword is a reserved word. An identifier is a name. An operator performs an operation. A literal is a fixed value. Special symbols structure a program.

The included program is a small teaching scanner. It recognizes nine keywords (`int`, `float`, `char`, `if`, `else`, `while`, `for`, `return`, `void`), identifiers beginning with a letter and containing letters or digits, integer literals, single-character operators (`+ - * / = % < > !`), and special symbols (`( ) { } [ ] , ;`). It skips whitespace and other unrecognized characters.

## 3. Get the files ready

1. Download [Experiment6-LexicalAnalyzer.c](Experiment6-LexicalAnalyzer.c). On GitHub, open the file and use the download raw file option, or open Raw and save the text as a `.c` file.
2. Keep the C file and this guide in the same folder, for example a folder named `Experiment-6` inside Downloads.
3. Make sure the filename ends in `.c`, not `.c.txt`. The file is plain text, not a Word document.
4. Open the file in any plain-text editor to read the program. VS Code is optional. Do not paste C code into JFLAP.

## 4. Check your C compiler

### Windows (Command Prompt)

Press Windows + R, type `cmd` and press Enter. Type:

```cmd
gcc --version
```

If a version is printed, GCC is available. If Windows says that GCC is not recognized, it is not available on the current PATH. Use an existing configured C compiler in the lab, or install GCC if permitted. VS Code alone is not a compiler.

One installation option is MSYS2: install it from its official distribution, open its **UCRT64** terminal, run `pacman -Syu` (reopen that terminal and repeat if instructed), then run `pacman -S --needed mingw-w64-ucrt-x86_64-gcc`. For Command Prompt use, add the installed `ucrt64\bin` folder (usually `C:\msys64\ucrt64\bin`) to the Windows user PATH, reopen Command Prompt, and run `gcc --version` again. If installing software is prohibited, use the compiler already provided on the lab computer.

### macOS (Terminal)

Open Terminal using Spotlight (Command + Space, then type Terminal). Type:

```bash
clang --version
```

If missing, run `xcode-select --install` and complete the installation prompt. Then reopen Terminal and check again. Apple Clang is sufficient; a separate GCC installation is unnecessary.

### Linux (Terminal)

Run `gcc --version`. If GCC is missing on Debian/Ubuntu, `sudo apt install build-essential` installs the usual compiler tools (if authorized).

## 5. Compile and run

### Windows — Command Prompt

The following assumes the files are inside Downloads/Experiment-6. If stored elsewhere, use that folder instead. Run each command separately.

```cmd
cd /d "%USERPROFILE%\Downloads\Experiment-6"
dir
gcc -std=c11 -Wall -Wextra Experiment6-LexicalAnalyzer.c -o lexer.exe
lexer.exe
```

The `dir` output should include `Experiment6-LexicalAnalyzer.c`. If you are using PowerShell instead of Command Prompt, use `cd "$HOME\Downloads\Experiment-6"` and launch the executable using `./lexer.exe` or `.\lexer.exe`.

### macOS or Linux — Terminal

```bash
cd ~/Downloads/Experiment-6
ls
cc -std=c11 -Wall -Wextra Experiment6-LexicalAnalyzer.c -o lexer
./lexer
```

On macOS, `cc` typically invokes Apple Clang. On Linux it often invokes GCC. You can also explicitly use `clang` or `gcc` if available.

The compiler turns the `.c` file into an executable named `lexer.exe` (Windows) or `lexer` (macOS/Linux). A successful compilation may print nothing. Running the executable should display:

```text
Enter a source statement:
```

Type the statement at that prompt and press Enter. The program prints the tokens and exits. To test another statement, run the executable again. You do not need to recompile unless you change the C file.

## 6. Test the program

### Test 1 — Variable declaration

Input:

```c
int marks = 100;
```

Expected output (spacing may vary):

```text
int     : Keyword
marks   : Identifier
=       : Operator
100     : Literal
;       : Special Symbol
```

### Test 2 — Conditional expression

Run the executable again and enter:

```c
if(total>=50)
```

Expected output, in the order in which tokens occur:

```text
if      : Keyword
(       : Special Symbol
total   : Identifier
>       : Operator
=       : Operator
50      : Literal
)       : Special Symbol
```

The simplified program treats `>=` as two separate operators. A full C lexer would treat it as one token.

### Test 3 — Arithmetic and identifiers with digits

Input:

```c
float total1=50+20;
```

Expected output:

```text
float   : Keyword
total1  : Identifier
=       : Operator
50      : Literal
+       : Operator
20      : Literal
;       : Special Symbol
```

Additional practice: `return 0;`, `while(x!=0)`, `void main(){}` and `ifx=12345;`. `ifx` is an identifier because it does not exactly match the keyword `if`.

## 7. Understand the C program

Open [Experiment6-LexicalAnalyzer.c](Experiment6-LexicalAnalyzer.c) in a text editor. The following sections explain the code in order.

### Header files

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>
```

- `stdio.h`: reads input with `fgets()` and prints results with `printf()`.
- `string.h`: compares strings with `strcmp()` and searches for characters with `strchr()`.
- `ctype.h`: provides `isalpha()`, `isalnum()` and `isdigit()`.

### Keyword list and function

```c
const char *keywords[] = {
    "int", "float", "char", "if", "else", "while", "for", "return", "void"
};

int isKeyword(const char str[])
{
    int i;
    for (i = 0; i < 9; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}
```

`strcmp()` returns zero when two strings are equal. The function returns 1 if a lexeme is a known keyword and 0 otherwise.

### Read input

```c
char input[100], token[100];
int i = 0, j;
```

`input` stores the whole line, `token` temporarily stores one word or number, `i` is the current position in the line, and `j` is the current position in the token. Both arrays can hold 99 characters plus the terminating null character. `fgets()` reads a line including spaces. The included program also checks for end-of-file and rejects overlong lines.

### Scan until the end

```c
while (input[i] != '\0') {
    /* Classify the current character and advance i. */
}
```

`'\0'` marks the end of a C string; it is not the digit `'0'`.

### Words: keywords or identifiers

```c
if (isalpha((unsigned char)input[i])) {
    j = 0;
    while (isalnum((unsigned char)input[i])) {
        token[j++] = input[i++];
    }
    token[j] = '\0';
    if (isKeyword(token))
        printf("%s\t:\tKeyword\n", token);
    else
        printf("%s\t:\tIdentifier\n", token);
}
```

`isalpha()` checks for a letter. `isalnum()` checks for a letter or digit. The loop copies a complete word, then checks whether it is a keyword. `token[j++] = input[i++]` means copy the current character, then increase both indexes by one. Setting `token[j]` to `'\0'` makes the collected text a valid C string.

### Numbers: integer literals

```c
else if (isdigit((unsigned char)input[i])) {
    j = 0;
    while (isdigit((unsigned char)input[i])) {
        token[j++] = input[i++];
    }
    token[j] = '\0';
    printf("%s\t:\tLiteral\n", token);
}
```

`isdigit()` identifies digits. All consecutive digits are grouped together, so `100` is one literal, not three.

### Operators and special symbols

```c
else if (strchr("+-*/=%<>!", input[i])) {
    printf("%c\t:\tOperator\n", input[i]);
    i++;
}
else if (strchr("(){}[],;", input[i])) {
    printf("%c\t:\tSpecial Symbol\n", input[i]);
    i++;
}
else {
    i++;
}
```

`strchr()` searches a string for a character. If found, it returns a non-null pointer. Operators and special symbols are printed one at a time. The final `else` skips whitespace and unsupported characters. Every branch must advance `i` so the scanner does not get stuck.

## 8. Dry run

For `int marks = 100;`, the scanner begins with `i = 0`:

| Characters processed | Action |
| --- | --- |
| `int` | Collect letters and find a keyword match. |
| Space | Skip it. |
| `marks` | Collect letters; no keyword match, so identifier. |
| Space | Skip it. |
| `=` | Found in operator list. |
| Space | Skip it. |
| `100` | Collect consecutive digits into one literal. |
| `;` | Found in special symbol list. |
| Newline and end | Skip newline; stop at the null terminator. |

## 9. Scope and limitations

This is not a complete C lexer. It handles one input line of at most 99 characters. It does not recognize every C keyword, underscore-containing identifiers, decimal or character/string literals as complete tokens, comments as comments, or multi-character operators as single tokens. For instance, `3.14` produces separate integer literals `3` and `14`, and `//comment` is not skipped as a comment. Unknown characters are ignored rather than reported as errors. The scanner does not check syntax or execute the input statement.

The example policy words `ALLOW` and `DENY` are keywords in a hypothetical policy language, not in this C keyword list. To demonstrate that separate language, add the two words to the list and adjust the keyword count (or compute it with `sizeof`).

## 10. Troubleshooting

| Problem | Solution |
| --- | --- |
| `gcc` or `clang` not found | Check compiler installation and PATH; reopen terminal after PATH changes. |
| Cannot find the C file | Run `dir` or `ls`, check the working folder and exact filename. |
| File ends in `.txt` | Enable filename extensions in the file manager and rename it to `.c`. |
| Program not found after compilation | Ensure compilation succeeded; run `lexer.exe` in CMD, `.\lexer.exe` in PowerShell or `./lexer` on macOS/Linux. |
| Program immediately exits after printing tokens | Normal; it processes one line per run. |
| `>` missing from output | Ensure the operator list includes `>` and recompile. |
| `>=` appears as two tokens | Expected in this teaching implementation. |
| Input too long | Use a single line of at most 99 characters. |
| Typed code into shell instead of program | Launch the executable first; wait for the input prompt. |

## 11. Viva questions

| Question | Short answer |
| --- | --- |
| What is lexical analysis? | First compiler phase, which converts characters into tokens. |
| What is a lexeme? | Actual character sequence, e.g. `marks`. |
| What is a token? | A categorized unit, e.g. identifier. |
| What is a keyword? | A reserved word with predefined meaning. |
| What is an identifier? | A name of a program element. |
| What is a literal? | A value written directly in a program. |
| What does `strcmp()` return for equal strings? | Zero. |
| What does `strchr()` do? | Finds a character within a string. |
| What is the output of a lexer? | A stream of tokens. |
| What is the difference between a lexer and a parser? | The lexer identifies tokens; the parser checks grammatical structure. |
| Why is `fgets()` used instead of `scanf("%s", ...)`? | It can read a full line containing spaces and limits input length. |
| What is the time complexity? | O(n) for n input characters when the keyword list is fixed. |

## 12. Result and completion checklist

The lexical analyzer classifies the supported input tokens correctly. Applications include compiler and interpreter design, syntax highlighting, and code analysis.

- [ ] Check that a C compiler is available.
- [ ] Open or write the C program.
- [ ] Compile successfully.
- [ ] Run the executable and enter `int marks = 100;`.
- [ ] Run again with `if(total>=50)` and check the seven tokens.
- [ ] Save the C file and record the output if required.
- [ ] Explain `isalpha`, `isalnum`, `isdigit`, `strcmp` and `strchr` for the viva.

Quick revision: **Read a line → Scan each character → Collect words/numbers → Classify → Print tokens.**

Keep the two files in the same folder:

```text
Experiment-6/
├── HowTo.md
└── Experiment6-LexicalAnalyzer.c
```
