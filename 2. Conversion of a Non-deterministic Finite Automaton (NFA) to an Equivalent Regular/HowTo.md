# Experiment 2 — NFA to Regular Expression using JFLAP 7.1

## 1. What are we going to do?

Construct a finite automaton (FA) for a student registration number, test it, and use JFLAP's state elimination tool to obtain an equivalent regular expression (RE). Then test the generated expression by converting it back into an NFA.

This is the reverse of RE-to-NFA conversion. This time you draw the states and arrows yourself; JFLAP helps derive the expression. No programming is required.

## 2. Understand the problem

A valid registration number must start with uppercase `S`, followed by at least one digit (`0` through `9`). Nothing else is allowed. `S9` and `S123` are valid, but `S`, `123` and `SA12` are not. The shortest valid string contains two characters, for example `S0`.

### Diagram to construct

```text
                                      digit (0–9)
                                         ↻
Start ──> (q0) ── S ──> (q1) ── digit ──> ((q2))
```

The double parentheses represent the final state. The curved arrow is a self-loop (a transition from a state back to itself).

| State | Purpose |
| --- | --- |
| q0 | Initial state; waits for uppercase S |
| q1 | S has been read; waits for the first digit |
| q2 | At least one digit has been read; accepts more digits |

| From | To | Input |
| --- | --- | --- |
| q0 | q1 | S |
| q1 | q2 | Any single digit 0–9 |
| q2 | q2 | Any single digit 0–9 |

A state is final only if the string can end there successfully. Therefore only q2 is final. This is a valid NFA and is deterministic on all defined transitions; a complete DFA would also need a rejecting trap state for missing transitions.

## 3. Open JFLAP

If JFLAP is already running, skip the launch commands.

On Windows, double-click `JFLAP7.1.jar` or open Command Prompt in the folder containing it. For example, if it is in Downloads:

```cmd
cd /d "%USERPROFILE%\Downloads"
java -jar JFLAP7.1.jar
```

On macOS, if the JAR is in Downloads:

```bash
cd ~/Downloads
java -jar JFLAP7.1.jar
```

If the filename or directory differs, use the actual filename and directory. Java must be installed.

## 4. Create the finite automaton from scratch

### Step 1 — Select the correct editor

1. In the JFLAP main window, click **Finite Automaton**.
2. A new window opens with a blank canvas and tools along the top.
3. The first toolbar icon is normally the arrow/pointer (Attribute Editor); the next is a circle (State Creator); the next is an arrow (Transition Creator). Hover over an icon to identify it if unsure.

### Step 2 — Create three states

1. Click the **State Creator** tool (circle icon).
2. Click an empty spot on the left side of the canvas. A yellow circle named `q0` appears.
3. Click an empty spot to its right. This creates `q1`.
4. Click another empty spot farther right. This creates `q2`.
5. Leave enough horizontal space between states for the transition labels. If necessary, use the pointer tool to move states apart.

### Step 3 — Mark the initial and final states

1. Select the **Attribute Editor** (pointer icon).
2. Right-click `q0` (on a Mac, secondary-click or Control-click).
3. Select **Initial**. A small incoming arrow appears to the left of q0.
4. Right-click `q2` and select **Final**. Its circle becomes double outlined.
5. Do not mark q1 as final or q0 as final.

### Step 4 — Create the transition q0 → q1

1. Click the **Transition Creator** tool (arrow icon).
2. Press and hold the mouse button on q0.
3. Drag to q1 and release the mouse button.
4. A transition label text box appears. Type uppercase `S` and press Enter.
5. Check that an arrow labelled S points from q0 to q1.

### Step 5 — Create the transition q1 → q2 for digits

1. Keep the Transition Creator selected.
2. Drag from q1 to q2, then release.
3. Type `[0-9]` and press Enter. JFLAP 7.1 supports character ranges on finite-automaton transition labels. This denotes any one digit, not ten consecutive digits.
4. If the range is not recognized in your installation, remove that transition using the Deleter tool and use the explicit alternative below.

### Step 6 — Create the self-loop on q2

1. Keep the Transition Creator selected.
2. Press on q2, drag slightly away and back to q2, then release on q2. A click on q2 with the tool may also create a self-loop.
3. Type `[0-9]` in the label box and press Enter.
4. Check that a curved arrow begins and ends at q2.

### Explicit alternative to range notation

For maximum compatibility, create ten separate transitions from q1 to q2, each with a single digit: `0`, `1`, `2`, `3`, `4`, `5`, `6`, `7`, `8`, `9`. Repeat for q2 to q2. Use the Transition Creator each time and press Enter after each symbol. JFLAP may display the labels together. Do not type all ten digits in one field, and do not type a comma-separated list in one field. Use either the range method or the explicit method, not both.

The included NFA file uses the explicit method (21 individual transitions total, including S). Both methods describe the same language when range notation is supported.

### Step 7 — Save your automaton

Select **File → Save As** (or **Save** if Save As is unavailable for a new file). Choose a folder and name the file `Experiment2-NFA.jff`. Do not overwrite a provided file unless you intend to replace it.

## 5. Test the automaton

1. Select **Input → Multiple Run**.
2. Click the first cell in the Input column. If needed, double-click to edit.
3. Type `S123`, press Enter to commit the value, and move to the next row.
4. Enter the remaining inputs, one per row. Do not add quotes, spaces or commas.
5. Click **Run Inputs** at the bottom of the window.
6. Read the Result column. It should match the following table.

| Input | Expected result | Reason |
| --- | --- | --- |
| S123 | Accept | S followed by three digits |
| S45 | Accept | S followed by two digits |
| S9 | Accept | S followed by one digit |
| S10001 | Accept | S followed by five digits |
| 123 | Reject | Does not begin with S |
| SA12 | Reject | A is not a digit |
| S | Reject | No digit follows S |
| S0 | Accept | Zero is a permitted digit |
| s123 | Reject | Lowercase s is not uppercase S |
| S12A | Reject | Letters are not permitted after S |

If valid strings are rejected, return to the Editor tab and verify the start and final markers, arrow directions, uppercase S and digit labels. You can also use **View Trace** after selecting a result to examine its processing path.

## 6. Convert the FA to a regular expression

### Step 1 — Open the conversion tab

1. Return to the **Editor** tab of the original automaton.
2. Select **Convert → Convert FA to RE** (the menu may spell out Regular Expression).
3. The **Convert FA to RE** tab appears. Read the instruction displayed above the canvas. It changes as you complete each stage.

### Step 2 — Prepare the transition graph

The algorithm requires one final state distinct from the initial state. Our q2 already meets that condition, so no additional final state is needed.

If JFLAP asks you to merge parallel transitions, click **Do It**. With the explicit-digit automaton, this combines digit alternatives using the union operator `+`. You can also merge individual groups using the appropriate transition-collapse tool.

If JFLAP requests missing/empty transitions, click **Do It** again. This fills the missing state-to-state links, including missing self-loops, with empty-set transitions. There are nine ordered state pairs for three states, including self-loops. These empty-set labels mean no possible path; they are not lambda transitions. This is normal and does not change the language.

### Step 3 — Eliminate the intermediate state

1. When the prompt says to remove noninitial, nonfinal states, click **Do It** to let JFLAP perform the requested operation. If the tool requires manual state selection, use the **Collapse State** tool (hover over the icons to identify it) and click q1.
2. If a transition table opens, use its **Do It** or **Do All** control if present to fill the proposed transition expressions. Otherwise follow its prompt to enter the new expressions; the useful q0→q2 expression is `S(0+1+2+3+4+5+6+7+8+9)` when using separate digit transitions. Other surviving labels are unchanged or empty-set, as appropriate. Click **Finalize** when enabled.
3. Only q0 and q2 should remain. Do not eliminate the initial or final state.
4. Follow any remaining instruction, using **Do It** as available, until the resulting regular expression is displayed and **Export** becomes enabled.
5. Click **Export**. A separate Regular Expression editor opens with the derived expression.

Button availability can vary with the current conversion stage. Do not search for Experiment 1's `Do All` button on the main FA-to-RE toolbar; it uses `Do It`. Read the on-screen instruction whenever a control is disabled.

### Step 4 — Understand the expression

In common programming regex notation, the result is:

```text
S[0-9]+
```

Here the trailing plus means one or more digits in common programming regex engines. For full-string matching, the whole input must match this pattern.

In JFLAP's regular-expression syntax, `+` means OR/union, not one or more. A portable equivalent for the JFLAP expression editor is:

```text
S(0+1+2+3+4+5+6+7+8+9)(0+1+2+3+4+5+6+7+8+9)*
```

- `S`: compulsory first character.
- First digit group: exactly one compulsory digit.
- Second digit group with `*`: zero or more extra digits.

The converter may order the digits differently or display extra parentheses. If you used range transitions, it may show an expression such as `S[0-9]([0-9])*`. If that expression fails when converting it back to an NFA, use the explicit union expression above. Do not type `S[0-9]+` into the JFLAP RE editor expecting the programming-regex meaning of `+`.

### Step 5 — Save the regular expression

In the exported RE editor, choose **File → Save As** (or **Save**) and use `Experiment2-RE.jff`. Preserve the generated expression if required for submission; if range notation fails in the next stage, keep the original and use a separate copy with the portable expression.

## 7. Verify that both representations accept the same language

The Regular Expression editor does not have the FA's Multiple Run interface. To test the expression:

1. In the exported RE editor, select **Convert → Convert to NFA**.
2. Click **Do All** and then **Export**.
3. In the resulting NFA window, select **Input → Multiple Run**.
4. Enter the same inputs from Section 5, one per row.
5. Click **Run Inputs**.
6. Check that all results match the original automaton. The generated NFA may have more states; that is normal.

Matching sample results illustrate equivalence. The state elimination algorithm and the construction of the expression establish equivalence for all strings.

## 8. Use the ready-made files (optional shortcut)

- [Experiment2-NFA.jff](Experiment2-NFA.jff): Open using **File → Open** in JFLAP. The three states and all individual digit transitions are already constructed. Start with Section 5 to test it, then Section 6 to perform the conversion.
- [Experiment2-RE.jff](Experiment2-RE.jff): Open using **File → Open** to view the equivalent expression with explicit unions. Follow Section 7 to convert and test it.

Download the actual files, not the HTML view of a file in a browser. Keep the `.jff` extension. These shortcuts are useful for checking work, but practice creating the original automaton yourself.

## 9. Screenshots and result

Capture the original FA diagram, Multiple Run results, state elimination result and exported RE. Optionally capture the second Multiple Run test for the RE-generated NFA. On Windows use `Win + Shift + S`; on macOS use `Command + Shift + 4`.

Result (after successfully performing the experiment): An equivalent regular expression was obtained from the given finite automaton using state elimination. The original automaton and the equivalent expression accepted and rejected the expected test strings.

## 10. Viva questions and answers

| Question | Answer |
| --- | --- |
| What is an NFA? | A finite automaton that can have zero, one or multiple transitions for a state and input symbol; it can also have empty-string transitions. |
| What is a regular expression? | A notation describing a regular language. |
| Can every NFA be converted into an RE? | Yes; both describe regular languages. |
| What is state elimination? | Removing intermediate states while updating transitions so that the language is preserved. |
| Why is q1 not final? | A registration number must include at least one digit. |
| Why does q2 have a loop? | To allow any number of additional digits. |
| What does `+` mean in JFLAP RE syntax? | Union (OR). |
| What does `*` mean? | Zero or more repetitions. |
| What is lambda? | The empty string; a lambda transition consumes no character. |
| What is the empty set? | A language containing no strings, not even the empty string. |
| DFA versus NFA? | A complete DFA has exactly one transition per state and alphabet symbol; an NFA may have zero or multiple. |
| Applications? | Registration validation, lexical analysis, pattern matching and input validation. |

## 11. Quick revision and completion checklist

```text
Finite Automaton → Create q0, q1, q2 → q0 Initial, q2 Final
→ q0 to q1: S → q1 to q2: digit → q2 loop: digit
→ Input / Multiple Run → Run Inputs
→ Editor → Convert / Convert FA to RE
→ Do It (merge and fill missing transitions as requested)
→ Collapse q1 → Export → Save RE
→ Convert RE to NFA → Do All → Export → Multiple Run
```

- [ ] Three states exist and only q2 is final.
- [ ] q0 is initial and all arrow directions and labels are correct.
- [ ] The original FA passes the test cases.
- [ ] State elimination has been completed and the RE exported.
- [ ] The RE-generated NFA gives the same results.
- [ ] Both files and required screenshots are saved.

## 12. Troubleshooting

- No states appear: select State Creator before clicking the canvas.
- Cannot mark a state: select the pointer tool before right-clicking.
- A transition shows lambda: its text field was left empty; edit it and enter the intended symbol.
- All valid strings reject: check uppercase S, digit transitions and the double circle on q2.
- S is accepted: q0 or q1 may have been incorrectly marked final, or a lambda path may have been added.
- Conversion looks cluttered: the extra empty-set arrows are expected during state elimination.
- Export is disabled: complete the stage described above the canvas.
- RE rejects valid strings: use the explicit JFLAP expression in Section 6, including the star and both digit groups.
