# Experiment 7 — FIRST and FOLLOW Sets and LL(1) Predictive Parser

![Difficulty: Medium](https://img.shields.io/badge/Difficulty-Medium-orange)

## 1. Aim

Construct FIRST and FOLLOW sets for a context-free grammar, build an LL(1) parsing table, and implement a predictive parser in C to accept or reject input strings.

No JFLAP, Java, or `.jff` files are needed for this experiment.

## 2. Files in this folder

| File | Purpose |
| --- | --- |
| [Experiment7-Basic.c](Experiment7-Basic.c) | Short classroom demonstration using `strcmp` to check three predefined strings. Easy to reproduce, but not a genuine parser. |
| [Experiment7-LL1Parser.c](Experiment7-LL1Parser.c) | Recommended implementation: a real stack-based LL(1) parser for the given grammar. Prints the grammar, FIRST/FOLLOW sets, parsing table and individual parsing steps. |
| [HowTo.md](HowTo.md) | This guide. |

Download the C file you want to run. Each file is a separate program with its own `main()` function. Compile them separately, not together. If asked to implement an actual predictive parser, use the LL(1) parser file. The basic program is only a demonstration of the two sample outputs.

## 3. Understand the grammar

```text
E  -> T E'
E' -> + T E' | epsilon
T  -> id
```

- `E` is the start symbol (expression).
- `T` is a term, which produces the terminal token `id`.
- `E'` is the remaining part of an expression. It can add another term or disappear.
- `|` means OR.
- `epsilon` (also printed as `e` in the programs) means the empty string.
- `$` marks the end of input. The parser handles this automatically; do not type it.

The language is one or more literal `id` tokens separated by `+`. For example, `id`, `id+id`, and `id+id+id+id` are all grammatically valid. The program expects the token spelling `id`, not actual variable names such as `x` or `marks`.

The grammar does not accept multiplication, parentheses, numbers, an empty expression or consecutive plus signs.

## 4. FIRST sets

FIRST(X) describes which terminal may begin a string derived from X. Include epsilon if X can derive the empty string.

1. `T -> id`, so FIRST(T) = { id }.
2. `E' -> + T E' | epsilon`, so FIRST(E') = { +, epsilon }.
3. `E -> T E'`. T cannot disappear and starts with id, so FIRST(E) = { id }.

## 5. FOLLOW sets

FOLLOW(X) describes which terminal may occur immediately after X. It can also contain the end marker `$`, but never epsilon.

1. E is the start symbol, so FOLLOW(E) = { $ }.
2. E' occurs at the end of `E -> T E'`, so FOLLOW(E') inherits FOLLOW(E): { $ }.
3. T is followed by E'. Add FIRST(E') except epsilon, namely `+`. Since E' can disappear, also add FOLLOW(E). The occurrence of T in `E' -> + T E'` gives the same result.

| Non-terminal | FIRST | FOLLOW |
| --- | --- | --- |
| E | `{ id }` | `{ $ }` |
| E' | `{ +, epsilon }` | `{ $ }` |
| T | `{ id }` | `{ +, $ }` |

## 6. Build the LL(1) parsing table

LL(1) means read input Left-to-right, produce a Leftmost derivation, using 1 lookahead token.

For every production A -> alpha, insert it under each terminal in FIRST(alpha), excluding epsilon. If alpha can disappear, also insert the production under every symbol in FOLLOW(A).

| Non-terminal | id | + | $ |
| --- | --- | --- | --- |
| E | E -> T E' | Error | Error |
| E' | Error | E' -> + T E' | E' -> epsilon |
| T | T -> id | Error | Error |

No cell has multiple productions, so the grammar is LL(1).

## 7. Check that a C compiler is installed

### Windows (Command Prompt)

1. Press Windows + R, type `cmd` and press Enter.
2. Enter `gcc --version` and press Enter.
3. If version details appear, the compiler is available. If not, install a C compiler (for example GCC through MSYS2 or use an installed C IDE). In an MSYS2 UCRT64 terminal, the GCC package can be installed with `pacman -S mingw-w64-ucrt-x86_64-gcc` after completing the MSYS2 setup and updates. You can compile in that terminal or add its `ucrt64/bin` directory to Windows PATH, then reopen CMD. On a managed computer, ask the administrator if installations are restricted.

### macOS (Terminal)

1. Press Command + Space, search for Terminal and open it.
2. Enter `clang --version`.
3. If the compiler is missing, run `xcode-select --install` and follow the installation prompt.

## 8. Compile and run the actual LL(1) parser

Save the downloaded `.c` file in Downloads or a folder of your choice. If you use a different folder, navigate there instead. The file extension must be `.c`, not `.c.txt`.

### Windows CMD

```cmd
cd /d "%USERPROFILE%\Downloads"
dir
gcc -std=c11 -Wall -Wextra Experiment7-LL1Parser.c -o parser.exe
parser.exe
```

If using PowerShell, navigate with `cd "$HOME\Downloads"`, compile using the same gcc command, and run `./parser.exe` (or `.\parser.exe`).

### macOS

```bash
cd ~/Downloads
ls
clang -std=c11 -Wall -Wextra Experiment7-LL1Parser.c -o parser
./parser
```

After compiling, no output normally means compilation succeeded. The executable is a new file named `parser.exe` (Windows) or `parser` (macOS).

When the prompt `Enter input string (Example: id+id):` appears, type `id+id` and press Enter. Do not type the input as a shell command. You should see the parsing trace followed by `String Accepted.`

To test another string, run the executable again and enter `id++id`. The final line should be `String Rejected.`

## 9. Run the short demonstration instead (optional)

Use these commands from the folder containing the files:

Windows CMD:

```cmd
gcc -std=c11 -Wall -Wextra Experiment7-Basic.c -o basic.exe
basic.exe
```

macOS:

```bash
clang -std=c11 -Wall -Wextra Experiment7-Basic.c -o basic
./basic
```

The basic program prints precomputed sets and uses `strcmp` to accept only `id`, `id+id`, and `id+id+id`. It does not construct a stack or consult a parsing table. `strcmp` returns 0 when two strings are equal. This shortcut cannot correctly recognize the entire grammar; for example, `id+id+id+id` is valid but the basic program rejects it. Use the full parser for a correct implementation.

## 10. Understand how the full C program works

- `enum` assigns integer IDs to non-terminals and tokens. `R` is an internal name for E'. `ID` is the complete two-character token `id`.
- `table[3][3]` contains the four production numbers. Row indices correspond to E, E', T; column indices correspond to id, +, $. Zero represents an invalid table entry.
- `lookahead()` skips whitespace and detects the next token without consuming it. It returns END at the end of the input and INVALID for unsupported characters.
- `parse()` initializes a stack containing END and E. The rightmost item is the stack top.
- If the top is a non-terminal, consult the parsing table. Pop the non-terminal, then push the production RHS in reverse order. For epsilon, push nothing.
- If the top is a terminal, it must match the lookahead. Pop it and advance the input pointer by two characters for `id` or one for `+`.
- Accept when both the top and lookahead are END. Reject an invalid lookahead, empty table cell or terminal mismatch.

The FIRST/FOLLOW sets and table are derived by hand above and encoded in the program. This is a genuine table-driven parser for this fixed grammar, not a general grammar-input or automatic FIRST/FOLLOW generator. The stack only needs a few entries for this grammar; the input buffer supports up to 1023 characters. The full parser allows whitespace between tokens.

## 11. Dry run: id+id

The stack is shown bottom to top. The rightmost symbol is the top. `$` is conceptual and is automatically provided by the parser.

| Step | Stack before action | Remaining input | Action |
| --- | --- | --- | --- |
| 1 | $ E | id+id$ | E -> T E' |
| 2 | $ E' T | id+id$ | T -> id |
| 3 | $ E' id | id+id$ | Match id |
| 4 | $ E' | +id$ | E' -> + T E' |
| 5 | $ E' T + | +id$ | Match + |
| 6 | $ E' T | id$ | T -> id |
| 7 | $ E' id | id$ | Match id |
| 8 | $ E' | $ | E' -> epsilon |
| 9 | $ | $ | Accept |

For `id++id`, after matching the first plus, the top of the stack is T and the lookahead is another plus. The table entry M[T,+] is Error, so the parser rejects.

## 12. Test cases

Run the program separately for each input.

| Input | Full parser | Basic demo |
| --- | --- | --- |
| id | Accepted | Accepted |
| id+id | Accepted | Accepted |
| id+id+id | Accepted | Accepted |
| id+id+id+id | Accepted | Rejected (demo limitation) |
| id++id | Rejected | Rejected |
| +id | Rejected | Rejected |
| id+ | Rejected | Rejected |
| id*id | Rejected | Rejected |
| id + id | Accepted | Rejected (demo limitation) |
| Empty input (press Enter) | Rejected | Rejected |

Both programs were compiled and tested with GCC and Clang using C11 and strict warning flags. They passed 140 test inputs each on each compiler, including valid, malformed and long inputs, against their respective intended behavior. Windows and macOS execution commands were not tested on those operating systems.

## 13. Troubleshooting

| Problem | Solution |
| --- | --- |
| gcc is not recognized | Install/configure a compiler, or use an existing C IDE. |
| No such file or directory | Check the current folder and exact `.c` filename. Use `dir` or `ls`. |
| Multiple definition of main | Compile only one C file at a time. |
| Executable not found | Check the compile command for errors. On macOS/PowerShell use the `./` prefix. |
| Valid long expression rejected | Use the full parser, not the basic demo. The full parser also has a 1023-character input limit. |
| x+y rejected | This experiment expects literal `id` tokens; enter `id+id` instead. |
| id+id$ rejected | Do not type the end marker. |

## 14. Record the result

Save the C file. Capture the output for `id+id` and `id++id`, including the FIRST/FOLLOW sets and parsing table in the full implementation. Record that the parser accepts grammatically valid expressions and rejects invalid ones.

## 15. Viva questions

| Question | Answer |
| --- | --- |
| What is a CFG? | A grammar with a single non-terminal on each production's LHS, used to describe context-free languages. |
| What is FIRST? | The set of possible first terminals, plus epsilon when the sequence is nullable. |
| What is FOLLOW? | The set of terminals that can immediately follow a non-terminal, plus the end marker when applicable. |
| What is LL(1)? | Left-to-right input, leftmost derivation, one lookahead token. |
| What is a predictive parser? | A top-down parser that selects productions using lookahead without backtracking for an LL(1) grammar. |
| Why use the parsing stack? | It stores symbols that still need to be expanded or matched. |
| Why push RHS symbols in reverse? | So the leftmost RHS symbol is processed first. |
| What is left recursion? | A non-terminal can derive a form beginning with itself, for example E -> E+T. |
| Why remove left recursion for LL(1)? | It prevents non-progressing recursive expansion and is incompatible with LL(1) predictive parsing. |
| Does epsilon belong to FOLLOW? | No. |
| What is the difference between lexer and parser? | A lexer creates tokens; a parser checks the grammatical sequence of those tokens. |
| Where is LL(1) parsing used? | Compiler syntax analysis, interpreters and grammar-based input validation. |

## 16. Exam-day revision checklist

- [ ] Recall the three non-terminals and four production alternatives.
- [ ] Calculate FIRST and FOLLOW sets.
- [ ] Draw the 3-by-3 LL(1) table.
- [ ] Write the C program appropriate to the requested task.
- [ ] Compile and run the program.
- [ ] Test `id+id` and `id++id`.
- [ ] Save the C file and capture results if needed.

**Result:** FIRST/FOLLOW sets and the LL(1) parsing table are constructed, and the table-driven parser validates expressions of the given grammar.
