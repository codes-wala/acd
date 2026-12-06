# Experiment 8 — DAG for Common Sub-expression Elimination

![Difficulty: Easy](https://img.shields.io/badge/Difficulty-Easy-brightgreen)

## 1. Aim

Understand how a Directed Acyclic Graph (DAG) represents arithmetic expressions and eliminates repeated computations. Implement a small C program that produces optimized intermediate code.

This is a C programming experiment. JFLAP, Java, and `.jff` files are not required.

## 2. Files and which one to use

| File | Purpose |
| --- | --- |
| [Experiment8-Basic.c](Experiment8-Basic.c) | Short classroom-style demonstration. Use this for reproducing the two standard practical examples. |
| [Experiment8-DAG.c](Experiment8-DAG.c) | Actual value-numbered DAG construction, node listing and optimized code. Use this if asked to implement a DAG, rather than just demonstrate elimination. |

Each file is an independent C program with its own `main()` function. Compile them separately, never together. Both accept exactly three assignments, each in the form `a=b+c`. Use single English letters for variables, single letters or digits for operands, and one binary operator (`+`, `-`, `*`, `/`, `%`). Spaces are optional. Do not include semicolons. Both print code; they do not evaluate the arithmetic.

## 3. Understand the experiment

Given:

```text
a=b+c
d=b+c
e=a*d
```

`b+c` appears twice. If `b` and `c` have not changed, compute it once and reuse its value:

```text
t1 = b+c
a = t1
d = t1
e=a*d
```

There were two additions and one multiplication originally. After optimization there is one addition and one multiplication. Assignments are not counted as arithmetic operations. The arithmetic operation count decreases from three to two, not necessarily the execution time by exactly one third.

### Expression tree versus DAG

Before sharing the repeated expression:

```mermaid
graph TD
    E["* (e)"] --> P1["+ (a)"]
    E --> P2["+ (d)"]
    P1 --> B1[b]
    P1 --> C1[c]
    P2 --> B2[b]
    P2 --> C2[c]
```

After sharing the expression:

```mermaid
graph TD
    E["* (e)"] -->|left operand| P["+ (a, d)"]
    E -->|right operand| P
    P --> B[b]
    P --> C[c]
```

To draw this in an exam, draw four nodes: `b`, `c`, `+`, and `*`. Label the addition node with `a, d`, and the multiplication node with `e`. Draw two directed operand edges from `*` to the same `+` node, then edges from `+` to `b` and `c`. There is no cycle.

The graph stores a computation once even if more than one variable refers to its result.

## 4. Prepare your computer

You need a C compiler and a text editor (for example VS Code or Notepad). VS Code itself is not a C compiler.

### Windows

1. Download the C file linked above, or create a new plain-text file in your editor, paste the C program, and save it as `Experiment8-Basic.c`.
2. If using Notepad, choose Save As, set the file type to All Files, and make sure the extension is `.c`, not `.c.txt`.
3. Open Command Prompt (press Windows + R, type `cmd`, then press Enter).
4. Check the compiler:

```cmd
gcc --version
```

If you see a version, continue. If GCC is not recognized, use a computer with GCC installed or set up a GCC distribution such as MSYS2. In MSYS2's UCRT64 terminal, install GCC with `pacman -S mingw-w64-ucrt-x86_64-gcc`. Use that terminal with its Unix-style paths, or add the installation's `ucrt64\bin` directory to Windows PATH and reopen CMD. A lab computer may already have a configured C IDE; open the `.c` file and use its Build and Run action instead.

5. Navigate to the directory containing the C file. If you downloaded it to Downloads:

```cmd
cd /d "%USERPROFILE%\Downloads"
dir
```

If it is elsewhere, replace the path with your actual folder. Check the filename in the listing.

6. Compile and run the Basic version:

```cmd
gcc -std=c11 -Wall -Wextra Experiment8-Basic.c -o dag.exe
dag.exe
```

In PowerShell, use `./dag.exe` (or `.\dag.exe`) to run the executable, and `cd "$HOME\Downloads"` to navigate.

### macOS

1. Open Terminal (Command + Space, type Terminal, press Enter).
2. Check the compiler:

```bash
clang --version
```

If unavailable, run `xcode-select --install` and complete the installation.

3. Navigate to the correct folder and compile:

```bash
cd ~/Downloads
ls
clang -std=c11 -Wall -Wextra Experiment8-Basic.c -o dag
./dag
```

Linux users can substitute `gcc` for `clang`.

Compilation creates an executable. The `.c` file itself is not executable. Recompile after modifying the code.

## 5. Test case 1 — Common expression present

When the program asks for Expression 1, type `a=b+c` and press Enter. For Expression 2, type `d=b+c` and press Enter. For Expression 3, type `e=a*d` and press Enter.

Do not type all three on one line. Do not type the prompt text.

Expected interaction:

```text
Enter Expression 1 (Example: a=b+c): a=b+c
Enter Expression 2 (Example: d=b+c): d=b+c
Enter Expression 3 (Example: e=a*d): e=a*d

Original Code:
a=b+c
d=b+c
e=a*d

Common Sub-expression Found: b+c

Optimized Intermediate Code:
t1 = b+c
a = t1
d = t1
e=a*d
```

The result is correct because the first two right-hand sides are identical and the first assignment does not change either operand.

## 6. Test case 2 — No common expression

Run `dag.exe` (Windows CMD) or `./dag` (macOS/Linux) again. No recompilation is necessary.

```text
Enter Expression 1 (Example: a=b+c): a=x+y
Enter Expression 2 (Example: d=b+c): b=x-y
Enter Expression 3 (Example: e=a*d): c=a*b

Original Code:
a=x+y
b=x-y
c=a*b

No Common Sub-expression Found.
```

The first two right-hand sides differ (`x+y` versus `x-y`), so the program does not optimize them.

## 7. Understand the Basic C program

Read [Experiment8-Basic.c](Experiment8-Basic.c) for the complete executable implementation.

The `readExpression()` helper reads one line with `fgets()`, uses `sscanf()` to extract the destination, two operands and operator, validates them, and stores a normalized five-character expression plus the terminating null character. This avoids overflowing a buffer or attempting to find an equals sign in invalid input.

The important part of `main()` is:

```c
const char *rhs1 = strchr(expr1, '=') + 1;
const char *rhs2 = strchr(expr2, '=') + 1;

if (strcmp(rhs1, rhs2) == 0 &&
    expr1[0] != rhs1[0] && expr1[0] != rhs1[2]) {
    printf("\nCommon Sub-expression Found: %s\n", rhs1);
    printf("\nOptimized Intermediate Code:\n");
    printf("t1 = %s\n%c = t1\n%c = t1\n%s\n",
           rhs1, expr1[0], expr2[0], expr3);
} else {
    puts("\nNo Common Sub-expression Found.");
}
```

- `strchr(expr1, '=')` finds the equals sign. Adding 1 moves the pointer to the first character after it. For `a=b+c`, that pointer represents the string `b+c`.
- `strcmp(rhs1, rhs2)` returns zero when both strings match exactly.
- `expr1[0]` is the destination variable (`a`); `rhs1[0]` and `rhs1[2]` are its two operands.
- The extra conditions ensure that the first assignment does not change one of its own operands, making the second computation different. For example, `b=b+c` followed by `d=b+c` must not reuse the earlier sum.
- `t1` is a fresh temporary because input variable names are limited to one character.
- The program prints the original third assignment unchanged.

This is a simple first-two-expression comparison. It does not build a graph data structure or search the third expression for duplicates. It does not recognize algebraically equivalent rearrangements such as `b+c` and `c+b`.

## 8. Optional: execute a genuine DAG implementation

If the task explicitly requires actual DAG construction, use the second program. It creates operand nodes, creates or reuses operation nodes based on their operator and operand node IDs, and maps each variable to its current value node. When a variable is reassigned, its mapping changes, preventing unsafe reuse of obsolete values. Temporary values are preserved in the emitted intermediate code. The graph contains no cycles because a new operation node refers only to previously created nodes.

Compile on macOS/Linux:

```bash
clang -std=c11 -Wall -Wextra Experiment8-DAG.c -o dag_full
./dag_full
```

Windows CMD:

```cmd
gcc -std=c11 -Wall -Wextra Experiment8-DAG.c -o dag_full.exe
dag_full.exe
```

Use the same three inputs from Test case 1. The output includes:

```text
Optimized Intermediate Code:
t3 = b + c
a = t3
d = t3
t4 = a * d
e = t4

DAG nodes (edges point to operand nodes):
N1: b (initial value or constant)
N2: c (initial value or constant)
N3: + -> N1, N2
N4: * -> N3, N3

Final variable labels:
a -> N3
b -> N1
c -> N2
d -> N3
e -> N4

Redundant arithmetic operations eliminated: 1
```

Temporary names correspond to node IDs. `t3` is the first computed temporary in this example, since N1 and N2 are operand nodes. The program also detects duplicates involving the third statement. It handles exactly three simple, straight-line binary assignments, not arbitrary C programs, nested expressions, functions, memory effects, or general algebraic equivalence.

## 9. Troubleshooting

| Problem | Solution |
| --- | --- |
| `gcc` or `clang` not recognized | Install/configure a C compiler, then reopen the terminal. |
| File not found | Use `dir` or `ls` and navigate to the folder containing the `.c` file. |
| Invalid expression | Use `a=b+c` format, one statement per line; no semicolon or multi-character variable names. |
| Permission denied or command not found | Run the compiled executable, using `./dag` on macOS/Linux or `dag.exe` in Windows CMD. |
| Duplicate not detected | Check that the first two expressions are identical and operands are unchanged; use the full DAG version for duplicates elsewhere. |
| Multiple definition of main | Compile the two C files separately. |

## 10. Viva questions

| Question | Answer |
| --- | --- |
| What is a DAG? | A directed graph without directed cycles. |
| What do nodes represent? | Operand values or computations. |
| What do edges represent? | Dependencies on operand nodes. |
| What is a common sub-expression? | A repeated computation whose operand values have not changed. |
| What is CSE? | Common sub-expression elimination: reuse an already computed result. |
| Why use a DAG instead of an expression tree? | A DAG can share identical computations instead of duplicating them. |
| What is intermediate code? | An internal representation between the input program and target code. |
| Why use temporary variables? | To preserve and reuse intermediate results. |
| Does optimization change the output? | Correct optimization preserves observable behavior. |
| What if an operand is reassigned? | The expression may have a new value; reuse must be checked again. |
| What is `strcmp()`? | A C function that compares strings and returns zero for equality. |
| What is the application? | Compiler code optimization, especially within straight-line basic blocks. |

## 11. Exam-day checklist

- [ ] Open the C program in an editor and compile it.
- [ ] Run the common-expression example and confirm the optimized output.
- [ ] Run the no-common-expression example and confirm the message.
- [ ] Draw the four-node DAG if requested.
- [ ] Know the difference between the short demonstration and actual DAG construction.
- [ ] Save the C file and capture the outputs if required (Windows: Win + Shift + S; macOS: Command + Shift + 4).

## 12. Verification and scope

Both C programs were compiled using GCC and Clang with C11, `-Wall -Wextra -Wpedantic -Werror`. Eleven cases per program per compiler (44 executions) passed, including the two standard examples, changed operands, duplicate expressions in the third statement, whitespace, invalid input, and oversized input. Native Windows and macOS execution has not been tested.

## Result

Repeated arithmetic computations can be represented by shared DAG nodes and reused to produce intermediate code with fewer redundant operations.
