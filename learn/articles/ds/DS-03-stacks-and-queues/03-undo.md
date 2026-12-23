---
id: DS-03.03
title: "Undo"
level: L2
hard: false
prereqs: [DS-03.02]
cues: ["undo", "undo and redo", "two stacks", "text editor", "backspace", "browser back and forward", "reverse the latest change", "record the change", "inverse of an action", "history of actions", "redo is cleared by a new action", "snapshots versus records", "backtracking by undoing", "state before the action", "step back"]
---

### Going back, one step at a time

You type three letters, delete one, and press **undo**. The deleted letter comes back. You press undo again, and the last typed letter disappears. Then you press **redo**, and it returns. Every editor, drawing program and spreadsheet has this, and it is a pure stack problem: **undo must reverse the most recent change first**, so the changes are kept on a stack.

A program that supports undo needs to answer two questions.

1. *What do I remember about each change?* Enough to reverse it.
2. *Where do I put a change that has been undone?* On a second stack, in case the user wants it back.

This section builds an editor with four commands (type a letter, delete the last letter, undo, redo) from two stacks, shows why a new change must wipe the redo stack, and compares the method with the heavy but easy-to-trust way of saving a snapshot of the whole text each time.

> [!picture]
> **Everyday picture: a trail of breadcrumbs.** Walking through a forest, you drop a breadcrumb at every step. To go back you pick the crumbs up, newest first. To walk forward again over a path you came back along a moment ago, you need the crumbs you picked up, so you carry them with you. But the moment you take a **new** turn, the old forward path is no longer ahead of you, and the crumbs you carried belong to a path you are not on. You drop them.
>
> | In the forest | In the editor |
> |---|---|
> | each step you take | a change to the text |
> | crumbs on the path behind you | the undo stack, newest on top |
> | picking up the newest crumb to step back | undo: pop a change and reverse it |
> | the crumbs you are carrying | the redo stack |
> | walking forward again | redo: pop from the redo stack and do it again |
> | taking a new turn | any new change |
> | dropping the crumbs you carried | the redo stack is cleared |

![A trail of four stones for states 0 to 3 with a marker at state 2. An arrow back is undo, an arrow forward is redo, and a new action from state 2 starts a new stone while the old state 3 is dropped from the trail.](img/crumbs.svg)

### The idea in plain words

**The smallest undo: backspace.** Imagine a line where the key `#` means "delete the previous letter". Process the keys left to right and keep the text so far in a stack: a letter is pushed, and `#` pops (if there is anything to pop). The final stack is the text. For `ab#c` the stack goes `a`, `ab`, `a`, `ac`, so the text is `ac`. This already uses the idea: the last letter typed is the first to go.

**Remember how to reverse the change.** For a full undo you need to store, for each change, **only as much as is needed to undo it**. There are only two kinds of change in our editor:

- *Typed a letter `c` at the end.* To undo, remove the last letter. We store `('T', c)`.
- *Erased the last letter `c`.* To undo, put `c` back at the end. We store `('E', c)`. The letter must be stored, because once it is erased the text no longer knows it.

Each record says what was done. Undoing a record does the opposite; doing it again repeats it.

**Two stacks.**

- `undoStack`: the changes that are in effect, newest on top.
- `redoStack`: the changes that were undone, the most recently undone on top.

The four commands:

| command | what it does |
|---|---|
| type `c` | add `c` to the text; push `('T', c)` on `undoStack`; **clear** `redoStack` |
| backspace | if the text is empty, nothing happens (record nothing). Otherwise push `('E', last letter)` on `undoStack`, remove the letter, **clear** `redoStack` |
| undo | if `undoStack` is empty, nothing happens. Otherwise pop a record, reverse it, and push it on `redoStack` |
| redo | if `redoStack` is empty, nothing happens. Otherwise pop a record, do it again, and push it on `undoStack` |

**Why a new change clears the redo stack.** After you undo twice, the redo stack holds two changes that lead *forward* from your current text. If you now type a new letter, the text has gone off in a different direction, and those two changes no longer fit: redoing "erase `c`" on text that no longer ends in `c` would make nonsense. So the forward trail is dropped. This is the same as dropping the crumbs in the picture.

**Things that do not count as a change.** Backspace on an empty text did nothing, so it is **not** recorded: otherwise undo would "undo" an action that never happened, and the user would press undo and see no change. Undo and redo themselves are not changes either: they move records between the two stacks, and they never clear anything.

**The heavy alternative: snapshots.** Save the complete text after every change, in a list, with a position in it. Undo moves the position back, redo moves it forward, and a new change cuts the list at the position and appends. This is easy to believe, which makes it a good second opinion. Its cost is large: a text of length `n` that has had `n` changes stores about `n²/2` letters. For a text editor with long documents that is too much, and for a contest with `n = 2·10^5` it is far too slow. The stack version stores one small record per change: `O(n)` in total.

The two editors give the same final text on every sequence of commands, which is what the random test in the demo checks.

**Other places the same idea appears.** A web browser's *back* and *forward* buttons are exactly the two stacks: the pages you left go on one, the pages you backed out of on the other, and opening a new link clears the forward stack. A search that tries a move and then takes it back ([[SRC-04]]) uses the same pattern: remember what you changed, and reverse it in the opposite order.

### The precise version

The simplest case first, a line with `#` as backspace:

{{code: DS-03/undo.cpp region=backspace-line}}

The full editor with type, backspace, undo and redo, built on two stacks of small records:

{{code: DS-03/undo.cpp region=editor}}

And the snapshot editor, used as a second opinion:

{{code: DS-03/undo.cpp region=snapshots}}

{{trace: DS-03/undo.trace.md}}

The first table runs four `#` lines: `ab#c` gives `ac`, and `x#y#z` gives `z`. The second table follows the editing session `Ta Tb Tc B U U R Tx R U U U U` step by step with the size of each stack. Steps 5 and 6 are two undos: the erased `c` returns, then the typed `c` leaves, and the redo stack grows to 2. Step 7 redoes one. Step 8 types `x`, which clears the redo stack to 0, and step 9, a redo, does nothing. The final four undos walk all the way back to the empty text, with 4 records waiting on the redo stack. The last line states that the two-stack editor matched the snapshot editor on 120,000 random commands.

### Example 1 · Undo and redo by hand

Start with an empty text.

1. Type `a`, `b`, `c`. Text `abc`. Undo stack: `Ta Tb Tc`. Redo stack: empty.
2. Backspace. The last letter `c` goes; the record `Ec` is pushed. Text `ab`. Undo stack: `Ta Tb Tc Ec`.
3. Undo. Pop `Ec`: it was an erase, so put `c` back. Text `abc`. Push `Ec` on redo. Undo stack: `Ta Tb Tc`. Redo stack: `Ec`.
4. Undo again. Pop `Tc`: it was a typing, so remove the last letter. Text `ab`. Redo stack: `Ec Tc` (with `Tc` on top).
5. Redo. Pop `Tc` from the redo stack, type `c` again. Text `abc`. Undo stack: `Ta Tb Tc`. Redo stack: `Ec`.
6. Type `x`. Text `abcx`. The redo stack, with `Ec` in it, is **cleared**.
7. Redo: nothing to redo, so nothing happens. The text stays `abcx`.

Step 6 is the one people forget. If the redo stack were kept, step 7 would erase a letter by redoing `Ec`, and the `c` of the older timeline would be deleted from a text that now ends in `x`.

### Example 2 · Why the order matters

Why does undo pop the **newest** record, and not the oldest or a random one? Suppose the changes were: type `a`, type `b`, erase `b`. The text is `a`. If undo took the oldest change, it would try to remove the `a` that was typed first, while `b` was already erased. The result would be wrong. Only by undoing the newest change first is the text at each moment exactly the text that the record expects: the erase of `b` expects `a` as the text, the typing of `b` expects `a`, and so on back to the start.

This is the same argument as for brackets: **the latest unfinished thing must be dealt with first**.

### Example 3 · A longer random check

The demo applies 40 random commands to each of 3000 fresh editors, a total of 120,000 commands, and after each command compares the text of the two-stack editor with the text of the snapshot editor. Equal texts after every single command, for every one of these random scripts, give good confidence that both the records and the clearing rule are right. A test like this is cheap to write, and it catches the typical mistakes: forgetting to clear redo, recording an empty backspace, or pushing the wrong record to the redo stack.

> [!why]
> **Why storing the change beats storing the state.** The text is the only state, but the *changes* are small and the states are big. A change is `O(1)` in size, a snapshot is `O(n)`. If every action stored a full snapshot, a long session would take memory proportional to the square of its length. Storing the change and reversing it keeps the cost linear, and it works for anything where a change can be reversed: a move in a game, a cell in a spreadsheet, an edit in a drawing. The only requirement is that each change carries enough information to be reversed (in our editor, the erased letter).

### What it costs

| Task | Time per command | Memory |
|---|---|---|
| type, backspace, undo, redo (two stacks) | `O(1)` amortised per command | `O(number of changes)` |
| clearing the redo stack | `O(size of redo)` for one clear, `O(1)` amortised per command | vector capacity retained |
| snapshot editor | `O(length of text)` per change | `O(changes × length)` |

A new edit can discard many redo records at once. Charge each discarded record to the undo command that put it there. Each undo creates at most one such charge, so all the clears together take linear time in the number of commands. Vector growth also has amortised constant cost per push. Calling `clear()` removes the records but keeps the allocated slots for reuse ([[CPX-02]]).

For `q = 2·10^5` commands the stack editor is instant. The snapshot editor on the same input would try to hold billions of letters.

### Where the picture breaks

- **Breadcrumbs are all alike.** A crumb says only "I was here". An undo record must say *what to reverse*, and for an erased letter it must carry the letter itself.
- **Walking forward is not a repeat.** In the forest you walk the same path again. In an editor, redo applies the stored change to the current text, and that is only meaningful if the text is exactly as it was when the change was undone. That is why a new change breaks redo.
- **You can drop a crumb anywhere.** Real editors also allow changes in the middle of the text, and then a record needs the position of the change, and not only the letter. The structure is the same, with a bigger record.
- **Real programs group changes.** Typing a whole word is usually one undo step. Grouping decides *when a record is closed*, which is a design choice and not part of the stack idea.
- **Undo history has a limit.** Real editors keep the last few thousand records, and drop the oldest. That needs a deque, not a stack, because you remove from the bottom.

### Common mistakes

> [!watch]
> **Not clearing the redo stack on a new change.** Symptom: redo brings back a change that no longer fits, so the text becomes wrong after "type, undo, type, redo". Cause: the new change left the redo stack alone. Fix: clear it in every command that really changes the text (type and backspace), and in no other.

> [!watch]
> **Recording a change that did not happen.** Symptom: undo seems to do nothing the first time you press it, or the text after undo is off by one letter. Cause: backspace on an empty text pushed a record. Fix: return early when there is nothing to erase.

> [!watch]
> **Forgetting to store the erased letter.** Symptom: after undoing a backspace the wrong letter, or a blank, appears. Cause: the record said "erase" but not what was erased. Fix: store the letter in the record before you remove it.

> [!watch]
> **Moving the record the wrong way.** Symptom: redo does nothing, or undo repeats. Cause: the popped record went back to the same stack. Fix: undo moves a record from the undo stack to the redo stack, and redo moves it back.

> [!watch]
> **Doing the reverse in the wrong direction.** Symptom: undoing a typing adds a letter, or redoing an erase restores the letter. Cause: the action was applied as-is. Fix: undo of `T` removes, undo of `E` adds, redo of `T` adds, redo of `E` removes. A small table in a comment helps.

> [!watch]
> **Using a snapshot per change for big inputs.** Symptom: memory limit exceeded. Cause: the easy-to-trust method stores `O(n²)` letters. Fix: keep records, and use snapshots only as a test oracle on small inputs.

> [!watch] **Undoing a group in the wrong order.** Symptom: after undoing "replace all", the text is scrambled. Cause: one command consisted of several small changes, and they were undone from first to last. Each later change relied on the earlier ones. Fix: undo from the last to the first, and mark where a group begins.


### Check yourself

1. **Q1:** After typing `a`, `b`, undo, undo, redo, what is the text and what does each stack hold?

<details class="answer">
<summary>Show answer</summary>

The text is `a`. The undo stack holds `Ta`. The redo stack holds `Tb`. The two undos emptied the text, and the redo brought back the `a`.

</details>

2. **Q2:** After typing `a`, undo, typing `b`, redo, what is the text?

<details class="answer">
<summary>Show answer</summary>

`b`. Typing `b` cleared the redo stack, so the redo found nothing to redo.

</details>

3. **Q3:** Why is backspace on an empty text not recorded?

<details class="answer">
<summary>Show answer</summary>

Nothing changed, so there is nothing to undo. A record for it would make the next undo look like it does nothing, and would clear the redo stack for no reason.

</details>

4. **Q4:** What must a record for "erase the last letter" contain?

<details class="answer">
<summary>Show answer</summary>

The kind of change (erase) and the letter that was erased. Without the letter, undo cannot put it back.

</details>

5. **Q5:** A text of length 1000 has had 1000 changes. Roughly how many letters does the snapshot editor store, and how many records does the two-stack editor store?

<details class="answer">
<summary>Show answer</summary>

The snapshot editor stores about `1000 × 1001 / 2 ≈ 500,000` letters. The two-stack editor stores 1000 small records.

</details>

6. **Q6:** The text was `cat`, and backspace made it `ca`. The record says "erased `t` at the end". What does undo do with it, and what does redo do afterwards?

<details class="answer">
<summary>Answer</summary>

Undo appends the stored `t`, and the text is `cat` again. Redo erases the last letter once more, which gives `ca`. The same record serves both, read in opposite directions.

</details>

### Variants and extensions

- **Changes in the middle.** Store the position with each record. The two-stack scheme is unchanged.
- **Group undo.** Treat several changes as one record, or push a marker that says "undo up to here".
- **A limited history.** Keep only the last `k` records by using a deque and dropping from the bottom ([[DS-03.04]]).
- **Browser history.** The back and forward buttons are the same two stacks. A new link clears the forward stack.
- **Undo in a search.** A backtracking search makes a move, explores, and then reverses the move on the way back ([[SRC-04]]).
- **Persistent versions.** If you need to return to *any* old version, not only step back, you want a structure that keeps every version ([[DS-13]]).

### What to practise next

- **Drill 1:** by hand, run `Tx Ty B U R U U R R` and write the text and both stack sizes after each command.
- **Drill 2:** write both editors, and compare them on random scripts of 40 commands over three letters ([[CON-03.07]]).
- **Drill 3:** add a command "type a whole word" as one record, and make undo remove the whole word.

### Quick recap

- Undo reverses the most recent change first, so the changes live on a stack.
- Store a record that says what was done and carries enough to reverse it: for an erase, the erased letter.
- Two stacks: undo moves a record to the redo stack, redo moves it back.
- A new change that really changes the text clears the redo stack. Undo and redo themselves do not.
- Do not record an action that changed nothing, such as backspace on an empty text.
- Snapshots are a good test oracle but use `O(n²)` memory. Records use `O(n)`.
