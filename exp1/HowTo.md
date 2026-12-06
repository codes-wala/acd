# Experiment 1 — Regular Expression to NFA using JFLAP 7.1

## 1. What are we going to do?

We will enter a regular expression into JFLAP, let JFLAP automatically convert it into a Non-deterministic Finite Automaton (NFA), and test whether different passwords follow the required rules. No programming or manual drawing is required.

## 2. Understand the question

An online banking portal accepts a password only if:

1. Its first character is an English letter (uppercase A–Z or lowercase a–z).
2. Its middle contains zero or more English letters or digits (0–9).
3. Its last character is a digit (0–9).

For example, `A123` is valid, `123Admin` is invalid, and `Password` is invalid. The shortest valid password has two characters, such as `A1`. Special characters and spaces are not allowed by this particular pattern.

The conceptual regular expression is:

```text
[A-Za-z][A-Za-z0-9]*[0-9]
```

JFLAP does not use this character-class syntax. We must list the characters explicitly using `+` (OR). The `*` means zero or more repetitions. Adjacent groups must occur in sequence.

## Ready-made JFLAP files (optional shortcut)

- [Experiment1-RE.jff](Experiment1-RE.jff): In JFLAP, select **File → Open**, choose this file, and continue from Section 5 to convert the preloaded regular expression into an NFA.
- [Experiment1-NFA.jff](Experiment1-NFA.jff): Open this file using **File → Open**, then follow Section 6 to test the completed, simplified equivalent NFA directly. It is not the larger automatically generated diagram.

## 3. Open JFLAP

These steps assume Java and JFLAP7.1.jar are already installed/downloaded.

1. On Windows, open File Explorer and find `JFLAP7.1.jar`.
2. Double-click it. If it does not open, open Command Prompt, navigate to the folder containing the JAR, and run the following command. For example, if the JAR is in Downloads:

   ```cmd
   cd /d "%USERPROFILE%\Downloads"
   java -jar JFLAP7.1.jar
   ```

   If the filename or folder is different, use the actual name or path. On macOS, the equivalent Downloads command is `cd ~/Downloads`, followed by `java -jar JFLAP7.1.jar` in Terminal.
3. A small JFLAP window appears with buttons such as Finite Automaton, Mealy Machine, Grammar and Regular Expression.
4. Click **Regular Expression** (not Finite Automaton).
5. A new editor window opens. Locate the text field below the instruction **Edit the regular expression below**. Maximize the window if needed.

## 4. Enter the regular expression

1. Click inside the regular expression text field.
2. If anything is already written there, select it and delete it.
3. Copy the entire line inside the code block below. Do not copy the backticks surrounding it.
4. Paste it into the field using `Ctrl + V` on Windows or `Command + V` on Mac.

```text
(A+B+C+D+E+F+G+H+I+J+K+L+M+N+O+P+Q+R+S+T+U+V+W+X+Y+Z+a+b+c+d+e+f+g+h+i+j+k+l+m+n+o+p+q+r+s+t+u+v+w+x+y+z)(A+B+C+D+E+F+G+H+I+J+K+L+M+N+O+P+Q+R+S+T+U+V+W+X+Y+Z+a+b+c+d+e+f+g+h+i+j+k+l+m+n+o+p+q+r+s+t+u+v+w+x+y+z+0+1+2+3+4+5+6+7+8+9)*(0+1+2+3+4+5+6+7+8+9)
```

This is one continuous line: no spaces or actual line breaks. It may appear to wrap or extend beyond the visible field; that is fine.

The first group contains 52 letters, the second contains 52 letters and 10 digits followed by `*`, and the third contains 10 digits. The star applies only to the middle group.

**Checkpoint:** The expression is pasted in the Regular Expression editor. If screenshots are required, capture this window now.

Optional: save the expression itself using **File → Save As**, with a name such as `Experiment1-RE.jff`.

## 5. Convert the regular expression into an NFA

1. In the JFLAP editor menu bar, click **Convert**.
2. Click **Convert to NFA** (the conversion tab may be labeled **Convert RE to NFA**).
3. A conversion screen opens with a preliminary diagram and a toolbar containing **Do Step**, **Do All**, and **Export**.
4. Click **Do All**. This automatically completes the conversion; you do not need to create any states or transitions yourself.
5. Check that the conversion screen indicates that the automaton is complete. The **Export** button should now be available.
6. Click **Export**. This opens the resulting finite automaton in a separate editor window.

**Important:** The generated diagram may look very crowded, with hundreds of states and overlapping arrows. This is expected for the long expression. Do not delete states or transitions to make it look simpler. You may adjust the Automaton Size slider if available.

**Checkpoint:** You have exported the NFA and are in its finite automaton editor. Capture the completed conversion or exported NFA if screenshots are required.

## 6. Test the NFA with multiple inputs

1. In the exported NFA window (not the regular expression window), click **Input** in the menu bar.
2. Select **Multiple Run**.
3. A testing panel opens with a table containing **Input** and **Result** columns.
4. Click the first blank cell in the Input column. Type `A123` without quotes.
5. Press Enter to commit the cell. Click the next blank input row and enter `Cyber2025`. If the cell does not accept typing immediately, double-click it.
6. Repeat for each of these inputs, one password per row, in this order:

   ```text
   A123
   Cyber2025
   Admin9
   Test12345
   123Admin
   Password
   @Admin1
   9Cyber
   ```

7. Make sure there are eight populated rows, without extra spaces. Click **Run Inputs** (normally near the bottom of the testing panel).
8. Look at the Result column. JFLAP should show Accept or Reject for each input.

### Expected output

| No. | Input | Expected result | Reason |
|---|---|---|---|
| 1 | A123 | Accept | Starts with a letter, ends with a digit |
| 2 | Cyber2025 | Accept | Starts with a letter, ends with a digit |
| 3 | Admin9 | Accept | Starts with a letter, ends with a digit |
| 4 | Test12345 | Accept | Starts with a letter, ends with a digit |
| 5 | 123Admin | Reject | Starts with a digit |
| 6 | Password | Reject | Does not end with a digit |
| 7 | @Admin1 | Reject | Starts with a special character |
| 8 | 9Cyber | Reject | Starts with a digit and ends with a letter |

**Checkpoint:** Four inputs should be accepted and four rejected. Capture a screenshot showing both the NFA and the results table.

Optional extra tests: `A1` (Accept), `a0` (Accept), `A` (Reject), `1` (Reject), `A@1` (Reject). These are optional additional checks.

## 7. Save your work

1. Return to the exported NFA editor tab if necessary.
2. Click **File → Save As** (or Save if Save As is unavailable).
3. Select the folder where you want to keep your practical files.
4. Enter `Experiment1-NFA.jff` as the filename and click Save.
5. Verify that the file exists in the chosen folder. You can reopen it later using **File → Open** in JFLAP.

The `.jff` file stores the automaton; do not rely on it to preserve the multiple-run results. Save a screenshot separately.

On Windows use `Win + Shift + S` to capture screenshots; on Mac use `Command + Shift + 4`. Save your screenshots with descriptive names, for example `01-RE`, `02-NFA`, and `03-Results`.

## 8. Understand the NFA for viva

A simplified equivalent NFA has three states:

```text
                    letters or digits
                          ↻
Start ──> (q0) ──letter──> (q1) ──digit──> ((q2))
```

- q0: Initial state; reads the compulsory first letter.
- q1: Middle state; loops on letters and digits.
- q2: Final state; reached by reading the last digit. It has no outgoing transitions in this simplified NFA.

| From | Input | To |
|---|---|---|
| q0 | Letter | q1 |
| q1 | Letter or digit | q1 |
| q1 | Digit | q2 |

The labels above are conceptual groups of symbols, not literal transition labels to type into JFLAP. The generated NFA need not have exactly three states.

Example: `A123` has an accepting path q0 → q1 (A) → q1 (1) → q1 (2) → q2 (3). At q1, each digit can lead to q1 or q2. An NFA accepts when at least one possible path consumes the entire input and ends at a final state.

### Important viva questions

| Question | Short answer |
|---|---|
| What is a regular expression? | A notation describing a pattern or regular language. |
| What is an NFA? | A finite automaton that may have zero or multiple transitions for a given state and input symbol. |
| What is a DFA? | A finite automaton with exactly one transition for each state and input symbol. |
| Can every regular expression be converted to an NFA? | Yes, an equivalent NFA exists for every regular expression. |
| What does `+` mean in JFLAP? | Union / OR. |
| What does `*` mean? | Zero or more repetitions (Kleene star). |
| What is a lambda transition? | A transition that consumes no input symbol. |
| What is an accepting state? | A state in which a computation can accept after consuming the entire input. |
| Which languages do NFAs recognize? | Regular languages. |
| Why is this NFA nondeterministic? | A digit at q1 may lead to either q1 or q2. |
| What is the shortest valid password? | Two characters, e.g. A1. |
| Where are regular expressions used? | Input validation, pattern matching and lexical analysis. |

## 9. Troubleshooting

| Problem | What to do |
|---|---|
| JFLAP does not open | Run `java -version` in a terminal and check the JAR name and location. |
| Expression is invalid | Copy the exact expression again; check for spaces, line breaks, missing parentheses or plus signs. Do not use `[A-Za-z]` in JFLAP. |
| Export is disabled | Click Do All and check that conversion is complete. |
| Input menu is missing | Click Export first and switch to the exported NFA window. |
| Diagram looks messy | This is expected; do not modify its transitions. |
| Results are blank | Commit each input cell and click Run Inputs. |
| A valid password is rejected | Check capitalization, accidental spaces and whether the full expression was pasted. |
| A menu looks different | Ensure you are using JFLAP 7.1 and the correct editor or conversion tab. |

## 10. Result (write after verifying your output)

The equivalent NFA was successfully constructed from the given regular expression using JFLAP, and the input strings were simulated to verify whether they were accepted or rejected.

## 11. Exam-day quick revision

```text
Open JFLAP
  → Regular Expression
  → Paste expression
  → Convert → Convert to NFA
  → Do All
  → Export
  → Input → Multiple Run
  → Enter eight test strings
  → Run Inputs
  → Verify four Accept and four Reject
  → Save NFA and screenshots
```

### Completion checklist

- [ ] Opened the Regular Expression editor.
- [ ] Entered the complete expression.
- [ ] Converted using Do All and exported the NFA.
- [ ] Entered all eight test strings and clicked Run Inputs.
- [ ] Verified all eight expected results.
- [ ] Saved the NFA as a .jff file and captured screenshots if required.
