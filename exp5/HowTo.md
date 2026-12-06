# Experiment 5 — Design and Simulation of a Turing Machine using JFLAP

![Difficulty: Medium](https://img.shields.io/badge/Difficulty-Medium-orange)

**Requirements:** JFLAP 7.1, a working Java installation, and a Windows, macOS or Linux computer. No programming is required.

## 1. Aim and problem

Design a single-tape Turing machine (TM) that accepts exactly the language `L = { a^n b^n | n >= 1 }` over the input alphabet `{a,b}`. All the `a` characters must come before the `b` characters, there must be the same number of each, and there must be at least one of each.

For example, imagine `a` represents an uploaded document and `b` a scanned document. We check that every upload has a corresponding scan, with all uploads listed before the scans.

- Accepted: `ab`, `aabb`, `aaabbb`, `aaaabbbb`.
- Rejected: `aab`, `abb`, `abab`, `aaabb`, the empty string.

## 2. What is a Turing machine?

A Turing machine has a tape divided into cells and a head that reads one cell at a time. It can replace the symbol in that cell and move left (`L`), right (`R`) or stay (`S`). It also has states that determine what to do next. Unlike a finite automaton, it can revisit and modify its input. Unlike a PDA, it uses a tape instead of a stack.

The tape initially contains the input, surrounded by blank cells. The head starts on the first input symbol. The tape symbols used here are `a`, `b`, `X`, `Y` and the blank symbol `□`. `X` marks a processed `a`; `Y` marks a processed `b`. Uppercase `X` and `Y` are working symbols, not allowed input characters. Enter only lowercase `a` and `b` when testing strings in the stated alphabet.

The matching algorithm is:

1. Find the first unprocessed `a` and replace it with `X`.
2. Move right until the first unprocessed `b` is found; replace it with `Y`.
3. Move left until reaching the blank before the input, then move one cell right.
4. Repeat. If no unprocessed `a` remains and a `Y` is found, scan right to verify that all remaining cells are marked.
5. Accept on reaching the blank after the marked symbols. If a required transition is missing, halt and reject (using final-state acceptance).

Example: `aabb` → `Xabb` → `XaYb` → `XXYb` → `XXYY` → Accept.

## 3. Open JFLAP and create the states

1. Launch JFLAP. If necessary, open a terminal in the folder containing the JAR and run `java -jar JFLAP7.1.jar`.
2. On the main JFLAP screen, click **Turing Machine**. Do not select Multi-Tape Turing Machine or Turing Machine With Building Blocks.
3. If a choice is shown, use **Standard Turing Machine**. This experiment uses one tape only.
4. The editor opens with a white canvas and a toolbar. Select the **State Creator** icon (circle with a plus sign).
5. Click the white canvas five times, leaving enough space between clicks, preferably left to right. The states will be named `q0`, `q1`, `q2`, `q3`, `q4`.
6. Select the pointer icon (**Attribute Editor**). Right-click `q0` and select **Initial**. On macOS, a secondary click or Control-click can be used. A start arrow should appear.
7. Right-click `q4` and select **Final**. A double circle should appear. Leave q1, q2 and q3 as ordinary states.

| State | Job |
|---|---|
| q0 | Find and mark the next unprocessed a, or start final checking. |
| q1 | Move right to find a matching b and mark it. |
| q2 | Move left to the blank before the input and return to q0. |
| q3 | Scan the remaining marked symbols. |
| q4 | Accept. No outgoing transitions. |

## 4. Understand the transition editor

Select the **Transition Creator** icon (arrow). Drag from the center of the state you want to leave to the center of the destination state, then release. For a self-loop, drag from a state back onto itself. A small editor opens.

Each transition contains three fields: **Read**, **Write**, and **Move**. The transition `a; X, R` means read `a`, replace it with `X`, move one cell right. `X; X, R` keeps the symbol unchanged and moves right. Enter each field separately; do not type the punctuation between fields. Select or type the direction as the editor allows. Press Enter to commit the transition. To add another transition between the same two states, repeat the drag and enter the new values. Do not overwrite the previous transition.

**Important:** a blank tape symbol `□` is entered by leaving the Read or Write field completely empty (delete any existing content). Do not type a space, `B`, `lambda`, `λ` or the square glyph. The Move field must still be specified. JFLAP displays the empty field as a blank tape symbol. Unlike PDA lambda, a TM blank refers to an actual empty tape cell.

## 5. Enter the 13 transitions exactly

Use the Transition Creator tool for every row. Each row is one separate transition.

| # | From | To | Read | Write | Move | Why |
|---|---|---|---|---|---|---|
| 1 | q0 | q0 | `X` | `X` | `R` | Skip previously marked a. |
| 2 | q0 | q1 | `a` | `X` | `R` | Mark the next a. |
| 3 | q1 | q1 | `a` | `a` | `R` | Skip remaining a while looking for b. |
| 4 | q1 | q1 | `Y` | `Y` | `R` | Skip previously marked b. |
| 5 | q1 | q2 | `b` | `Y` | `L` | Mark matching b; begin returning left. |
| 6 | q2 | q2 | `a` | `a` | `L` | Move left over a. |
| 7 | q2 | q2 | `X` | `X` | `L` | Move left over X. |
| 8 | q2 | q2 | `Y` | `Y` | `L` | Move left over Y. |
| 9 | q2 | q0 | **empty** | **empty** | `R` | Reached left blank; restart at first input cell. |
| 10 | q0 | q3 | `Y` | `Y` | `R` | No unmarked a remains; start final check. |
| 11 | q3 | q3 | `X` | `X` | `R` | Move over marked a, if encountered. |
| 12 | q3 | q3 | `Y` | `Y` | `R` | Move over marked b. |
| 13 | q3 | q4 | **empty** | **empty** | `S` | Reached right blank; accept. |

The word **empty** in this table is an instruction to leave the field blank, not text to type. Check the case of every symbol and the direction of every arrow.

Conceptual diagram (parallel loops are grouped for readability):

```mermaid
flowchart LR
    start(( )) --> q0((q0))
    q0 -->|"X; X, R"| q0
    q0 -->|"a; X, R"| q1((q1))
    q1 -->|"a; a, R / Y; Y, R"| q1
    q1 -->|"b; Y, L"| q2((q2))
    q2 -->|"a; a, L / X; X, L / Y; Y, L"| q2
    q2 -->|"□; □, R"| q0
    q0 -->|"Y; Y, R"| q3((q3))
    q3 -->|"X; X, R / Y; Y, R"| q3
    q3 -->|"□; □, S"| q4(((q4)))
```

If `S` is unavailable, enable **Allow stay for tape head on transition** in the JFLAP main window's Preferences under Turing Machine preferences. Alternatively, `R` works for transition 13 when accepting by final state, since q4 has no outgoing transitions. The ready-made file uses `S`.

## 6. Run the experiment

1. Check that **Accept by Final State** is enabled in JFLAP's Turing Machine preferences. Do not use a mode that accepts every halt; invalid inputs intentionally stop in non-final states.
2. In the machine's Editor window, select **Input → Multiple Run** (not the transducer option).
3. Click the first empty input row and type `ab`. Press Enter to commit the row. Continue with the inputs below, one per row.
4. Click **Run Inputs** at the bottom of the window. Read the Result column.
5. To test the empty string, use **Enter Lambda** in the Multiple Run panel if available. This inserts an empty input, not a literal lambda character on the tape.

| Input | Expected result | Reason |
|---|---|---|
| `ab` | Accept | One matching pair |
| `aabb` | Accept | Two matching pairs |
| `aaabbb` | Accept | Three matching pairs |
| `aaaabbbb` | Accept | Four matching pairs |
| `aab` | Reject | Missing b |
| `abb` | Reject | Extra b |
| `abab` | Reject | An a follows a b |
| `aaabb` | Reject | Missing b |
| `a` | Reject | No b |
| `b` | Reject | No initial a |
| `ba` | Reject | Incorrect order |
| Empty string | Reject | n must be at least 1 |

## 7. Dry run for `aabb`

The following trace groups unchanged scan steps for readability. Blank tape cells surround the displayed tape.

| Stage | State | Tape | Explanation |
|---|---|---|---|
| Start | q0 | `aabb` | Head at first a. |
| First mark | q1 | `Xabb` | First a changed to X, head moves right. |
| Match first b | q2 | `XaYb` | First b changed to Y, head moves left. |
| Rewind | q0 | `XaYb` | Left blank found; start scanning again. |
| Second mark | q1 | `XXYb` | Second a changed to X. |
| Match second b | q2 | `XXYY` | Second b changed to Y. |
| Rewind | q0 | `XXYY` | Return to beginning. |
| Final check | q3 | `XXYY` | Skip Xs, then scan marked Ys. |
| End | q4 | `XXYY` | Right blank found; accept. |

For `abab`, the first matching pair is marked, but the final check sees another unmarked `a` and cannot continue. For `abb`, an extra unmarked `b` remains during final checking. For `aab`, q1 reaches the right blank before finding a matching b. All three halt outside q4 and are rejected.

To watch individual head moves, return to the Editor, select **Input → Step** (or the step simulation option available in your version), enter `aabb` and repeatedly click Step until acceptance. Alternatively, choose a completed row in Multiple Run and use **View Trace** if available.

## 8. Save and record the output

1. Return to the Editor tab and select **File → Save As**.
2. Enter the filename `Experiment5-TM.jff`. Choose the JFLAP file format and save.
3. Capture screenshots of the completed editor diagram, Multiple Run results, and optionally a step-by-step tape configuration. On Windows use `Win + Shift + S`; on macOS use `Command + Shift + 4`.
4. Reopen the saved file in JFLAP to check that it still works.

## 9. Use the ready-made file

Download [Experiment5-TM.jff](Experiment5-TM.jff), open JFLAP, choose **File → Open**, select the file and choose **Standard Turing Machine** if asked. If the file is hidden by the chooser, select **All Files**. Then choose **Input → Multiple Run** and test the strings. No automatic conversion is needed.

## 10. Troubleshooting

| Problem | Fix |
|---|---|
| Wrong editor opens | Use the standard one-tape Turing Machine editor, not PDA or building blocks. |
| Cannot enter a blank | Delete Read/Write contents; never type a literal space or lambda. |
| S direction unavailable | Enable Allow stay in Turing Machine preferences, or use R on the last transition. |
| Valid strings reject | Check uppercase X/Y, missing loops, q2-to-q0 direction, blank fields, q0 initial and q4 final. |
| Invalid strings accept | Check final-state acceptance, no other final states and no extra transitions; q0 must not accept blank. |
| Machine appears to run indefinitely | Inspect q2 loops (all L) and q2→q0 blank transition (R). Check q0 and q1 scan directions (R). |
| Multiple Run result is empty | Press Enter after editing the input cell, click Run Inputs, and inspect any error dialog. Try the step simulation. |
| File not visible | In File → Open switch filter to All Files; check the extension is exactly .jff. |
| Diagram is crowded | Move states farther apart using the pointer or adjust Automaton Size. |

## 11. Viva questions

1. **What is a Turing machine?** A mathematical computation model with a tape, read/write head, states and transition rules.
2. **What are its components?** `M = (Q, Σ, Γ, δ, q0, B, F)`: states, input alphabet, tape alphabet, transition function, initial state, blank and final states.
3. **How is a TM different from a finite automaton?** A TM can modify its tape and move its head both ways; a finite automaton has finite-state memory and only reads input.
4. **What is the tape used for?** Input and working storage.
5. **What are L, R and S?** Move left, move right and stay in place.
6. **What is the blank symbol?** An empty tape cell, displayed as a square in JFLAP.
7. **Why do we use X and Y?** They mark already matched a and b symbols.
8. **What language is accepted?** One or more a symbols followed by exactly the same number of b symbols.
9. **What is acceptance and rejection?** Acceptance occurs when q4 is reached; rejection occurs when the machine halts in a non-final state. This particular machine halts on every input over `{a,b}`.
10. **What is a universal Turing machine?** A TM capable of simulating another TM given its description and input.
11. **Where are Turing machines useful?** Computability, complexity, formal verification and theoretical analysis of algorithms.
12. **Is the empty string accepted?** No, because n >= 1 and q0 has no blank transition.

## 12. Quick revision and completion checklist

- [ ] Open standard Turing Machine (one tape).
- [ ] Create q0 through q4; mark q0 initial and q4 final.
- [ ] Enter all 13 transitions from the table.
- [ ] Leave blank Read/Write fields truly empty on transitions 9 and 13.
- [ ] Use final-state acceptance.
- [ ] Test accepted and rejected strings through Multiple Run.
- [ ] Save the JFF file and capture results.

**Result:** The constructed Turing machine recognizes `a^n b^n` for `n >= 1` by repeatedly marking matching symbols, rewinding the tape, and checking the remaining symbols before acceptance.

**Verification note:** The ready-made XML file was independently simulated on all 8,191 strings over `{a,b}` of length 0–12 and additional longer valid inputs; all matched the expected language. It has not been live-tested in the JFLAP GUI. The symbols X and Y are reserved tape markers, not user input.
