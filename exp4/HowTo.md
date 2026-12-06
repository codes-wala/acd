# Experiment 4: Design and Simulation of a Pushdown Automaton (PDA)

![Difficulty: Medium](https://img.shields.io/badge/Difficulty-Medium-yellow)

This guide assumes no previous experience with pushdown automata or JFLAP.

## 1. Aim

Create a PDA that accepts exactly the language `L = { a^n b^n | n >= 1 }` and simulate it in JFLAP.

## 2. Understand the task

Imagine a system in which `a` means login and `b` means logout. Every login must have a matching logout, and all logins must occur before any logout. At least one of each is required.

- `ab`, `aabb`, `aaabbb` are valid.
- `aab` and `abb` are invalid because the counts differ.
- `abab` is invalid because an `a` occurs after a `b`.
- The empty string is invalid because `n` must be at least 1.

A finite automaton cannot count arbitrarily many `a`s and remember their number. A PDA has a stack, which lets it store an arbitrary number of markers.

## 3. Understand the stack and transition labels

A stack is like a pile of plates: the last item added is the first item removed (LIFO). JFLAP initializes the PDA stack with uppercase `Z`. We use uppercase `A` as a marker for each lowercase `a` read from the input.

**Important: Keep the initial bottom-of-stack symbol `Z` uppercase everywhere in this experiment.** JFLAP is case-sensitive: `z` and `Z` are different symbols. Do not replace `a, Z; AZ` with `a, z; az`, or use lowercase `z` in the final transition. You may use lowercase `a` instead of uppercase `A` as your own stack marker, but only if you change it consistently in every transition (for example, `a, Z; aZ` and `a, a; aa`). The rest of this guide uses uppercase `A` to distinguish stack markers from input characters.

Each transition has three fields, in this order:

1. **Read:** the input character to consume.
2. **Pop:** the symbol or string that must be at the top of the stack and is removed.
3. **Push:** the replacement string placed on the stack, with its leftmost symbol at the top.

JFLAP displays a transition as `read, pop; push`. For example, `a, Z; AZ` reads `a`, removes `Z` and replaces it with `AZ`, keeping `Z` at the bottom and adding `A` at the top. `a, A; AA` replaces one `A` with two, increasing the number of markers by one. Do **not** enter only `A` in the Push field for that rule; it would leave the count unchanged.

An empty field is shown as lambda (`λ`), or sometimes epsilon (`ε`), and means no input consumed, no symbol popped, or nothing pushed, depending on the field. Leave such fields empty; do not type the Greek symbol, the word `blank`, or a space.

## 4. Open JFLAP

1. Ensure Java and JFLAP 7.1 are installed or downloaded.
2. Open a terminal in the folder containing the JAR and run `java -jar JFLAP7.1.jar` (adjust the filename if necessary). Or launch JFLAP as usual.
3. In the main menu, click **Pushdown Automaton** (not Finite Automaton).
4. When prompted for the type of PDA input, choose **Multiple Character Input** (not Single Character Input). This is required for the five-transition design in this guide because the Push field must accept two-character strings `AZ` and `AA`, even though the Read field uses only one character or none. If you already selected Single Character Input, open a new Pushdown Automaton and choose Multiple Character Input before recreating the states.
5. If prompted for an acceptance method, choose **Final State**. The machine also empties the stack on its final transition, so either standard acceptance mode gives the same language for this construction.

## 5. Create three states

1. Select the **State Creator** tool (circle with a plus sign).
2. Click the white canvas once on the left, once in the middle and once on the right. The states should be named `q0`, `q1` and `q2`.
3. Select the **Attribute Editor** (pointer icon).
4. Right-click `q0`, then choose **Initial**. An incoming start arrow/triangle appears.
5. Right-click `q2`, then choose **Final**. A double circle appears.
6. Leave `q1` as an ordinary state. On macOS, secondary-click or Control-click to open a context menu.

The three states have the following jobs:

| State | Job |
| --- | --- |
| q0 | Read `a`s and push markers |
| q1 | Read `b`s and pop markers |
| q2 | Accept only after all markers have been matched |

## 6. Add all five transitions

Select the **Transition Creator** tool (arrow icon). To create a transition, press the mouse on the starting state, drag to the destination state and release. For a self-loop, start and end on the same state (drag away and back if necessary). Three text fields appear. Type each value into its own field, use Tab to move between fields if needed, and press Enter to finish.

**Do not type commas or semicolons into the fields.** JFLAP adds those separators to the display automatically. Make sure Multiple Character Input is selected and that `Z` is uppercase in every transition involving the bottom marker.

| From | To | Read (first field) | Pop (second field) | Push (third field) | Displayed label |
| --- | --- | --- | --- | --- | --- |
| q0 | q0 | `a` | `Z` | `AZ` | `a, Z; AZ` |
| q0 | q0 | `a` | `A` | `AA` | `a, A; AA` |
| q0 | q1 | `b` | `A` | Leave empty | `b, A; λ` |
| q1 | q1 | `b` | `A` | Leave empty | `b, A; λ` |
| q1 | q2 | Leave empty | `Z` | Leave empty | `λ, Z; λ` |

### Transition 1: First a

Drag q0 to itself. Enter `a`, `Z`, `AZ`. Press Enter. This pushes the first marker while retaining the bottom symbol.

### Transition 2: Additional a's

Create another q0-to-q0 loop. Enter `a`, `A`, `AA`. Press Enter. JFLAP may show both labels on the same loop. That is correct: there are two distinct transitions. Do not replace the first label.

### Transition 3: First b

Drag q0 to q1. Enter `b`, `A` and leave the Push field empty. Press Enter. This removes one marker and switches to the logout phase.

### Transition 4: Additional b's

Create a loop on q1. Enter `b`, `A` and leave the Push field empty. Press Enter. Each additional `b` removes another marker.

### Transition 5: Finish

Drag q1 to q2. Leave Read empty, enter `Z` in Pop, and leave Push empty. Press Enter. This removes the bottom marker without consuming input. It is possible only when no `A` markers remain. The simulator accepts only if all input is also consumed. No transitions should leave q2.

### Expected diagram

```mermaid
flowchart LR
    start(( )) --> q0((q0))
    q0 -->|"a, Z; AZ"| q0
    q0 -->|"a, A; AA"| q0
    q0 -->|"b, A; λ"| q1((q1))
    q1 -->|"b, A; λ"| q1
    q1 -->|"λ, Z; λ"| q2(((q2)))
```

Check for exactly three states and five transition rules. q0 is initial, q2 is the only final state.

## 7. Save the PDA

1. Choose **File > Save As**.
2. Choose your experiment folder.
3. Save as `Experiment4-PDA.jff`.
4. If you have already downloaded the ready-made file, save your own copy under a different name to avoid overwriting it.

## 8. Run multiple test strings

1. From the PDA editor, select **Input > Multiple Run**.
2. If asked for acceptance mode, select **Final State**.
3. Click/double-click the first input cell, type `ab`, and press Enter to commit the cell.
4. Enter each remaining test string in a separate row, pressing Enter after each one.
5. Click **Run Inputs** at the bottom of the window.
6. Observe the Result column. Compare with the expected results below.

| Input | Expected result | Why |
| --- | --- | --- |
| `ab` | Accept | One of each |
| `aabb` | Accept | Two of each |
| `aaabbb` | Accept | Three of each |
| `aaaabbbb` | Accept | Four of each |
| `aab` | Reject | One unmatched a |
| `abb` | Reject | One extra b |
| `abab` | Reject | An a after a b |
| `aaabb` | Reject | One unmatched a |
| `ba` | Reject | Starts with b |
| `a` | Reject | No b |
| `b` | Reject | No a |
| Empty string | Reject | n must be >= 1 |

Use **Enter Lambda** in Multiple Run for the empty-string test if available; do not type a literal lambda as input.

## 9. Watch a single input step by step

Return to the Editor tab and choose **Input > Step with Closure** (or the step-by-state option if available). Enter `aabb` and confirm. Click **Step** repeatedly to see input consumption and stack changes. Closure mode may show multiple configurations or include the final lambda move in the same step.

Conceptual dry run (stack top shown on the left):

| Step | State | Unread input | Stack | Action |
| --- | --- | --- | --- | --- |
| 0 | q0 | aabb | Z | Initial configuration |
| 1 | q0 | abb | AZ | Push first A |
| 2 | q0 | bb | AAZ | Push another A |
| 3 | q1 | b | AZ | Pop A |
| 4 | q1 | empty | Z | Pop A |
| 5 | q2 | empty | empty | Pop Z without consuming input; accept |

For `aab`, the stack still contains `AZ` after the input is consumed, so the final transition is not available. For `abb`, reaching q2 with one unread `b` does not count as acceptance; no continuation is possible. For `abab`, the q1 state has no transition reading `a`.

## 10. Use the ready-made JFLAP file

- [Experiment4-PDA.jff](./Experiment4-PDA.jff) contains the complete three-state PDA and all five transitions. Open JFLAP, choose **File > Open**, select this file, then use **Input > Multiple Run** to test it immediately.
- If the file is not selectable on macOS or Windows, change the file chooser filter to **All Files**. Confirm the file ends in `.jff`, not `.jff.txt`.
- To learn the practical, construct the PDA manually at least once instead of just opening the prepared file.

The saved XML has been parsed and the transition logic independently simulated against all binary strings of lengths 0 through 12 (8,191 strings). This is not a live JFLAP GUI test.

## 11. Troubleshooting

| Problem | Solution |
| --- | --- |
| Only one transition text field appears | You probably opened Finite Automaton. Open Pushdown Automaton instead. |
| Bad format! Push string must have no more than one character! | Single Character Input was selected. Open a new Pushdown Automaton, select Multiple Character Input and recreate the same five transitions. Do not shorten `AZ` or `AA`. |
| Lowercase `z` causes rejection | The initial stack contains uppercase `Z`, not `z`. Use uppercase `Z` in both the first push and final pop transitions. |
| `ab` rejects | Check initial `Z`, uppercase `A`, lowercase input symbols, final q2, and the last lambda transition. |
| `ab` accepts but `aabb` rejects | Check the second q0 loop: `a, A; AA`, not `a, A; A`. |
| `abb` accepts | Make sure the final state has no outgoing transitions and q1 can only read b while popping A. |
| `abab` accepts | Make sure there is no transition reading a from q1 and no return to q0. |
| Empty input accepts | q0 must not be final, and there must not be an empty-input path from q0 to q2. |
| Results are blank | Press Enter to commit the input cell, then click Run Inputs. Check that an initial and final state are set. |
| Cannot enter lambda | Leave the relevant field completely blank. |
| JFF not selectable | Use File > Open and select All Files in the file filter. |

## 12. Screenshots and result

Capture the complete PDA in the Editor and the populated Multiple Run results. On Windows use `Win + Shift + S`; on macOS use `Command + Shift + 4`. Avoid including unrelated desktop windows or private information in screenshots.

Expected result: The PDA recognizes exactly the strings containing one or more a's followed by the same number of b's. Record the actual result after running JFLAP.

## 13. Viva questions

| Question | Answer |
| --- | --- |
| What is a PDA? | A finite-state machine with an additional stack. |
| Why use a stack? | To remember an arbitrary number of unmatched input symbols. |
| What is LIFO? | Last In, First Out. |
| What is push? | Adding symbols to the top of the stack. |
| What is pop? | Removing symbols from the top of the stack. |
| What is Z? | JFLAP's initial bottom-of-stack marker. |
| Why use AA in the second loop? | One A is popped and two are pushed, increasing the count by one. |
| Why can't a DFA recognize this language? | A DFA has only finite memory and cannot remember arbitrarily large counts of a's. |
| What is acceptance by final state? | All input is consumed and a final state is reached. |
| What is acceptance by empty stack? | All input is consumed and the stack is empty. |
| Why is abab rejected? | The PDA cannot read a after entering the b phase. |
| Why is the empty string rejected? | At least one a and one b are compulsory. |
| Can every CFL be recognized by a PDA? | Yes, by a nondeterministic PDA. |
| Where are PDAs useful? | Syntax analysis, context-free parsing, matching parentheses and understanding recursive structures. |

## 14. Exam-day quick revision

Open Pushdown Automaton > select Multiple Character Input > create q0, q1, q2 > q0 initial > q2 final > add the five transitions > save > Input > Multiple Run > enter test strings > Run Inputs.

Remember: select **Multiple Character Input** and keep the bottom marker **uppercase `Z`**.

Memorize these five labels:

```text
q0 -> q0 : a, Z; AZ
q0 -> q0 : a, A; AA
q0 -> q1 : b, A; λ
q1 -> q1 : b, A; λ
q1 -> q2 : λ, Z; λ
```

## 15. Completion checklist

- [ ] Multiple Character Input selected.
- [ ] Uppercase `Z` used consistently as the bottom-of-stack marker.
- [ ] Three states created, with q0 initial and q2 final.
- [ ] Five transition rules entered correctly.
- [ ] PDA saved as a JFF file.
- [ ] All four main valid inputs accepted.
- [ ] All four main invalid inputs rejected.
- [ ] Diagram and test result screenshots captured if needed.
- [ ] Able to explain push, pop, the bottom marker and why abab is rejected.
