# Experiment 3 — CFG to CNF and GNF using JFLAP 7.1

![Difficulty: Medium](https://img.shields.io/badge/Difficulty-Medium-orange)

## 1. Aim and prerequisites

Convert a Context-Free Grammar (CFG) into Chomsky Normal Form (CNF) and Greibach Normal Form (GNF), without changing the strings it generates. You need JFLAP 7.1 and a working Java installation. No programming is required.

On Windows, if JFLAP is in Downloads, open Command Prompt and run:

```cmd
cd /d "%USERPROFILE%\Downloads"
java -jar JFLAP7.1.jar
```

On macOS, in Terminal:

```bash
cd ~/Downloads
java -jar JFLAP7.1.jar
```

Adjust the folder and filename if your JAR is elsewhere or has a different name. If JFLAP is already open, skip these commands.

## 2. Understand the given grammar

```text
S → AB | b
A → aA | a
B → bB | b
```

- `S` is the start symbol. `A` and `B` are also variables (non-terminals).
- Lowercase `a` and `b` are terminals: actual characters in the final string.
- `→` means "can be replaced by". `|` means OR; each alternative is a separate production.
- `A` generates one or more `a` characters, and `B` generates one or more `b` characters.
- `S → b` also permits the single character `b`.

The language is `{b} ∪ {a^m b^n : m ≥ 1, n ≥ 1}`. The number of a's and b's does not need to be equal. For example, `aabbb` is valid, but `ba`, `aaa` and `bb` are not.

Example derivation: `S → AB → aAB → aaB → aabB → aabb`.

## 3. Part A — Enter the original CFG

1. Launch JFLAP. From the main menu, click **Grammar** (not Finite Automaton).
2. A grammar editor opens with a table. **LHS** means left-hand side; **RHS** means right-hand side. The arrow in the middle is already supplied.
3. Click or double-click the first empty cell under LHS and type `S`. Press Enter or Tab to commit the entry. Double-click the corresponding RHS cell and type `AB`. Press Enter to commit it.
4. Enter the remaining rows in exactly the same manner. Use a separate row for every alternative. JFLAP expands the table as you fill it. Do not type the arrow, vertical bar, quotes or spaces into either cell. Keep an `S` production first because the first rule determines the start symbol.

| Row | LHS | RHS |
| --- | --- | --- |
| 1 | S | AB |
| 2 | S | b |
| 3 | A | aA |
| 4 | A | a |
| 5 | B | bB |
| 6 | B | b |

5. Check that all six rows match the table, especially lowercase vs uppercase.
6. Click **File → Save As** (or **Save** if the file is new), choose a folder, enter `Experiment3-CFG.jff`, and save. If practising with the included file, save edits under a different name to preserve the original.

## 4. Test the original grammar

1. In the grammar editor, select **Input → Multiple Run** (the multi-run brute-force parser; wording may vary). If asked for a parser, select the regular/CFG brute-force parser.
2. Enter each test string in a separate row in the input column and press Enter to commit the cell. Click the next empty row to enter another string.
3. Click **Run Inputs**. If your interface has only a single-string parser, use **Input → Brute Force Parse**, enter one string, start the parse, and repeat. Do not use the unrestricted-grammar parser for this CFG.
4. Compare with the expected results below. For the empty string, use the **Enter Lambda** option if available, rather than leaving an ordinary unused row blank.

| Input | Expected result |
| --- | --- |
| b | Accept |
| ab | Accept |
| aab | Accept |
| abb | Accept |
| aabb | Accept |
| aaabbb | Accept |
| aabbb | Accept |
| a | Reject |
| aaa | Reject |
| bb | Reject |
| ba | Reject |
| aba | Reject |
| empty string (lambda) | Reject |

Return to the **Editor** tab when finished.

## 5. Part B — Convert CFG to Chomsky Normal Form (CNF)

### What is CNF?

Each rule must have one of these two shapes (for this grammar, which does not generate the empty string):

- `A → BC`: exactly two variables on the RHS.
- `A → a`: exactly one terminal on the RHS.

`A → aA` is NOT CNF because it mixes a terminal and a variable. `A → B` is a unit production and is not allowed. `A → ABC` has too many variables. A special start-symbol epsilon rule can be permitted for languages containing the empty string; it is not needed here.

### Automatic conversion in JFLAP

1. Open the original CFG in the Grammar editor. Click the **Editor** tab if a parser is open.
2. Click **Convert → Transform Grammar**. This is the CNF conversion command in standard JFLAP 7.1.
3. JFLAP may display one or more stages: **Lambda Removal**, **Unit Removal**, **Useless Removal**, then **Chomsky Converter**. In each cleanup stage that appears, click **Do All** to finish the current operation (repeat if needed), then **Proceed** to advance. If the stage has no work, use **Proceed** when enabled. Do not export midway unless you intentionally want an intermediate grammar.
4. This particular CFG has no lambda rules, unit rules or useless variables, so JFLAP may skip those stages and open Chomsky Converter directly.
5. In **Chomsky Converter**, click **Do All**. You can use **Do Step** or **Convert Selected** if you want to observe each transformation. Wait for the completion message and for **Export** to become enabled.
6. Click **Export** to open the final grammar in a new editor window.
7. Save it as `Experiment3-CNF.jff` (or use a different name if comparing against the included file).
8. Verify that each RHS is either two uppercase variables or one lowercase terminal. Repeat the test cases in Section 4 on the exported grammar.

### Understand the conversion manually

`S → AB`, `S → b`, `A → a` and `B → b` already satisfy CNF. The only rules needing changes are `A → aA` and `B → bB`.

Introduce two fresh variables `C → a` and `D → b`:

- Replace `A → aA` with `A → CA`.
- Replace `B → bB` with `B → DB`.
- Leave all other rules unchanged.

The resulting CNF is:

```text
S → AB | b
A → CA | a
B → DB | b
C → a
D → b
```

Enter these as eight separate rows if you need to create the CNF manually:

| LHS | RHS |
| --- | --- |
| S | AB |
| S | b |
| A | CA |
| A | a |
| B | DB |
| B | b |
| C | a |
| D | b |

JFLAP may choose different names for the new variables (such as X and Y). This does not change the language. CNF is not unique.

## 6. Part C — Convert CFG to Greibach Normal Form (GNF)

### What is GNF?

Every RHS must begin with exactly one terminal, followed by zero or more variables. Examples: `A → a`, `A → aB`, `A → aBC`. `A → AB` and `A → ab` are not GNF.

Standard JFLAP 7.1 has automatic CNF transformation, but no direct CFG-to-GNF command. For this simple example, derive GNF manually and then enter and test it in JFLAP. This is a short substitution, not a lengthy algorithm.

### Manual conversion

Original grammar:

```text
S → AB | b
A → aA | a
B → bB | b
```

1. Check every production. All except `S → AB` already start with a terminal and contain only variables after it.
2. In `S → AB`, the first variable is `A`. Its alternatives are `aA` and `a`.
3. Substitute each alternative for the first `A`, keeping the trailing `B`:
   - `AB` becomes `(aA)B = aAB`.
   - `AB` becomes `(a)B = aB`.
4. Keep the original `S → b` rule and all A and B productions unchanged.

Final GNF:

```text
S → aAB | aB | b
A → aA | a
B → bB | b
```

### Enter the GNF in JFLAP

1. Open a **new Grammar** window using File → New → Grammar, or the JFLAP main menu. Do not overwrite the original CFG.
2. Type these seven rows, using the same LHS/RHS editing procedure as Section 3:

| Row | LHS | RHS |
| --- | --- | --- |
| 1 | S | aAB |
| 2 | S | aB |
| 3 | S | b |
| 4 | A | aA |
| 5 | A | a |
| 6 | B | bB |
| 7 | B | b |

3. Check that every RHS begins with a lowercase terminal and any remaining symbols are uppercase variables.
4. Save as `Experiment3-GNF.jff`.
5. Use the same parser and test strings in Section 4. The results must match the original CFG and CNF.

Example GNF derivation: `S → aAB → aaB → aabB → aabb`.

## 7. Ready-made JFLAP files

Keep these files in the same directory as this guide. Launch JFLAP, click **File → Open**, choose a `.jff` file and click **Open**. Each opens in the Grammar editor.

| File | Purpose |
| --- | --- |
| [Experiment3-CFG.jff](Experiment3-CFG.jff) | Original six-rule grammar. Open this to demonstrate automatic CNF conversion or derive GNF. |
| [Experiment3-CNF.jff](Experiment3-CNF.jff) | Completed eight-rule CNF. Open to inspect or test the result. |
| [Experiment3-GNF.jff](Experiment3-GNF.jff) | Completed seven-rule GNF. Open to inspect or test the result. |

All three encode the same language. The XML files and normal-form restrictions have been checked programmatically, and their generated languages compared for all strings of length up to 10 over `{a,b}`. Actual JFLAP GUI testing is still required on your computer.

## 8. Troubleshooting

| Problem | Fix |
| --- | --- |
| I see circles instead of a grammar table. | You opened Finite Automaton. Open Grammar instead. |
| I entered `AB\|b` in one RHS. | Delete that row and enter `AB` and `b` on separate rows, each with LHS `S`. |
| The start symbol is wrong. | Make sure a production with LHS `S` appears first. |
| I cannot find Convert CFG to CNF. | Use Convert → Transform Grammar. |
| I cannot find Convert CFG to GNF. | Derive the GNF manually and enter it in a new Grammar editor. |
| Proceed or Export is disabled. | Finish the current stage using Do All or Do Step, then use the enabled button. |
| The converter skipped a cleanup stage. | There were no applicable productions to remove. This is normal for this CFG. |
| My CNF uses different variable names. | This is fine if rules satisfy CNF and the same language is generated. |
| The string b is rejected. | Check that `S → b` was retained in every grammar. |
| The string bb is accepted. | Check that you did not accidentally add `S → B` or change the start symbol. |
| The input result is blank. | Commit the input cell with Enter, click Run Inputs, or use the single-string brute-force parser. |
| Windows opens the file in a text editor. | Open the file from within JFLAP using File → Open, rather than double-clicking in Explorer. |

## 9. Screenshots and result

Capture the original grammar table, CNF conversion/output, GNF grammar table and parser results. On Windows, use Win + Shift + S; on macOS, use Command + Shift + 4. Capture only the JFLAP window to avoid exposing unrelated desktop information.

After completing and verifying both transformations, the result can be stated as: The given CFG was converted into equivalent CNF and GNF, and sample strings produced matching acceptance results.

## 10. Viva questions

| Question | Answer |
| --- | --- |
| What is a CFG? | A grammar with one non-terminal on the left of each production. |
| What is G = (V,T,P,S)? | Variables, terminals, productions and start symbol. |
| What is CNF? | For a nonempty-string grammar, rules have the form A → BC or A → a. |
| What is GNF? | Rules begin with one terminal followed by zero or more variables. |
| Is A → aA CNF? | No; it mixes a terminal and variable on the RHS. |
| Is A → aA GNF? | Yes. |
| What is a unit production? | A rule such as A → B with just one variable on the RHS. |
| What is a lambda production? | A rule that produces the empty string. |
| What is a useless variable? | A variable that cannot participate in a derivation of a terminal string from the start symbol. |
| Why is CNF useful? | It supports algorithms such as CYK parsing. |
| Why is GNF useful? | Each production emits a terminal, which is useful in top-down parsing and theoretical constructions. |
| Does conversion change the language? | No, an equivalent grammar generates the same strings. |
| Why is b valid but bb invalid here? | The direct S → b alternative produces exactly one b; S → AB requires at least one a before the b's. |

## 11. Exam-day checklist

- [ ] Open Grammar and enter the six original productions, one per row.
- [ ] Save the original CFG and test it.
- [ ] Use Convert → Transform Grammar; complete any stages; Do All → Export.
- [ ] Verify the CNF and save it.
- [ ] Substitute the two A alternatives into S → AB; retain S → b.
- [ ] Enter the seven GNF productions in a new Grammar window and save.
- [ ] Test both final grammars using the same inputs.
- [ ] Record the final grammars and results.

**Quick memory trick:** CNF = two variables OR one terminal; GNF = one terminal first, then variables.
