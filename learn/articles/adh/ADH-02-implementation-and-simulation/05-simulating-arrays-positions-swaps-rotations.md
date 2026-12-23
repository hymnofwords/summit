---
id: ADH-02.05
title: "Simulating arrays (positions, swaps, rotations)"
level: L2
hard: false
prereqs: [ADH-02.04]
cues: ["simulating arrays", "positions swaps rotations", "rotate left by k", "start offset", "virtual rotation", "track one element", "where is element x", "which element is at position p", "replay operations backwards", "std rotate", "swap two positions", "k modulo n", "shell game", "do not move what you can remember"]
---

### Do the operations, or remember them

A common implementation problem gives you an array and a list of operations: swap these two positions, rotate the whole row, reverse a piece. At the end it asks for the final array, or for the position of one element, or for the element at one position. The statement describes what to do, and the direct program does it, literally, operation by operation.

That is correct, and it is sometimes far too slow. If the array has 200,000 cells and there are 200,000 rotations, doing each rotation by moving every cell costs about 4·10¹⁰ steps. The idea of this section is to ask, for each kind of operation: **do I have to move the data, or can I remember what happened instead?** A rotation does not need to touch a single element if you keep one number that says where the row starts.

This section covers positions, swaps and rotations. They show the three ways to simulate: **move everything**, **move a marker** and **follow one element**. Which one fits depends on what the question asks.

> [!picture]
> **Everyday picture: the shell game.** Six cups stand in a row on a table, each with a number under it. A player says *swap the first and the fourth* and swaps them. Then *slide the row two places to the left, and the first two cups go round to the back*. Moving every cup by hand for every instruction is tiring, and the table is not that big. A lazy dealer instead leaves the cups where they are and moves a small paper arrow that says *the row starts here*. A swap changes two cups. A slide moves the arrow. At the end the dealer reads the row from the arrow.
>
> | At the table | In the program |
> |---|---|
> | the cups, each with a number | the array of values |
> | swapping two cups | `swap(a[i], a[j])`: cost 1 |
> | sliding the whole row | a **rotation**: naive cost about `n`, with a marker cost 1 |
> | the paper arrow | an integer `start`, the storage index of position 1 |
> | reading the row at the end | printing `cup[(start + i) % n]` for each position |
> | watching one particular cup | **tracking** one element: one number, `pos` |

![Six cups stay on the table. A rotation only moves the start arrow two cups along, so the row now reads 3 1 5 6 4 2.](img/cups.svg)

### The idea in plain words

There are three ways to answer a question about a shuffled row.

1. **Move everything.** Keep the array and perform each operation as written. It is the simplest and the safest, and it costs the size of the array for each rotation. Use it when the sizes are small, or as the brute force that checks the other two.
2. **Move a marker.** For operations that shift the whole row, keep a number `start` and *convert positions to storage indices* when you swap. Swaps still change cells. Rotations change one number.
3. **Follow one element.** If the question is about one cup (*where does cup 4 end up*), you do not need the other five. Keep its position `pos` and update it by the rule of each operation. Each operation costs one step, whatever the size of the row.

A fourth idea completes the picture. A question may be the other way round: *which cup is at position 3 at the end?* The operations are a function from starting positions to ending positions, and the answer to the reversed question is found by **replaying the operations from the last to the first, each one undone**.

Throughout, two bookkeeping facts decide whether the code is right: positions in the statement usually start at 1, and a rotation by `k` can have a huge `k` that only matters modulo `n`.

### The precise version

The operations in the game are `S a b` (swap the cups at positions `a` and `b`) and `R k` (the first `k` cups go to the back, in the same order, so the row slides `k` places to the left). Cup `i` starts at position `i`.

**Way 1, move everything.** One line per operation, and the library does the rotation:

{{code: ADH-02/cups.cpp region=naive-cups}}

The call `rotate(first, middle, last)` makes `middle` the new first element, which is exactly "the first `k` go to the back". The `a % n` guards a rotation larger than the row. This version is the **reference**: simple enough to be correct by inspection.

**Way 2, move a marker.** The cups never move except for swaps. `start` is the storage index of position 1, so position `p` lives at storage index `(start + p - 1) % n`:

{{code: ADH-02/cups.cpp region=offset-cups}}

A rotation by `k` moves the first `k` cups to the back, which means position 1 is now where position `k + 1` was, so `start` grows by `k`. Every swap converts both positions to storage indices first. At the end one pass reads the row. The cost is `O(n + q)` for `n` cups and `q` operations.

**Way 3, follow one cup.** Keep only the position of the cup that matters:

{{code: ADH-02/cups.cpp region=track-one}}

A swap moves the cup only if it sits at one of the two positions, and then it moves to the other. A rotation by `a` moves every cup `a` places to the left, wrapping round, so `pos` becomes `(pos - a) mod n`. The double remainder `((x % n) + n) % n` is the standard way to get a non-negative result ([[LNG-05.02]]). The cost is `O(q)` and no array at all.

Here is the six-cup game from the picture, run by all of these at once, one operation at a time:

{{trace: ADH-02/cups.trace.md}}

The first column is the operation. *Real row* is what the naive method has after it. *Start index* and *storage row* are the marker method: notice that `R 2` and `R 9` change only the start index, while the storage row changes only on swaps. The last column is the tracked position of cup 4. The program also checks 3000 random games and asserts that the naive row, the marker row, and the tracked positions agree.

### Example 1 · Reading the trace by hand

Take the six-cup trace and follow it as a reader would.

- **Start.** The row is `1 2 3 4 5 6`, the marker is at 0, and cup 4 sits at position 4.
- `S 1 4`. Positions 1 and 4 trade cups, so the row is `4 2 3 1 5 6`. Cup 4 is now at position 1, as the last column says. The storage row changed in the same two cells because the marker is still 0.
- `R 2`. The first two cups, `4` and `2`, go to the back: `3 1 5 6 4 2`. The storage row is the same as before, `4 2 3 1 5 6`, and the marker is now 2, which reads from the third storage cell: `3 1 5 6`, then wrapping `4 2`. Cup 4 moved from position 1 to position 5: `(0 - 2) mod 6 = 4`, in 1-based terms, 5.
- `S 2 6`. Positions 2 and 6 are storage cells `(2 + 2 - 1) % 6 = 3` and `(6 + 2 - 1) % 6 = 1`. The cups `1` and `2` there are exchanged. The real row becomes `3 2 5 6 4 1`, and cup 4 stays at position 5.
- `R 9`. Nine places is `9 mod 6 = 3` places, so the marker goes from 2 to 5. The real row is `6 4 1 3 2 5`. Cup 4 moves from position 5 to position 2.
- `S 3 3`. Swapping a position with itself changes nothing. A program must not break on it. In the naive code `swap(row[2], row[2])` is fine. The marker code is the same.

When your own trace disagrees with the program, the first difference tells you which formula is wrong, and it is nearly always the wrap-around or a 0-based against 1-based slip.

### Example 2 · Rotation arithmetic: left, right and huge

Statements give rotations in several flavours, and each one is a line of arithmetic.

- **Rotate left by** `k` (the first `k` go to the back): `start += k`, and for one element `pos -= k`.
- **Rotate right by** `k` (the last `k` go to the front): it is a left rotation by `n - k`, or equivalently `start -= k` with a non-negative remainder.
- **A huge** `k`. With `k` up to 10⁹, only `k mod n` matters, because `n` places bring the row back to where it started. Take the remainder first, or keep `start` always reduced as the code does.
- **A rotation by 0 or by** `n`. No change. The formulas already give this, which is a good sign: if a special case is *not* needed, the formula is probably right.

For the library call, `rotate(v.begin(), v.begin() + k % n, v.end())` rotates left, and the right rotation is `rotate(v.begin(), v.end() - k % n, v.end())`. One caveat on the types: if `k` is a `long long`, take the remainder *before* adding it to an iterator, because iterator arithmetic with a huge value is undefined behaviour.

### Example 3 · The question the other way round

Suppose the problem asks: *after all operations, which cup is at position 3?* You could run the whole simulation and read position 3. The tracking method also works, if you replay the operations **backwards** and undo each one:

{{code: ADH-02/cups.cpp region=track-back}}

A swap undoes itself. A left rotation by `a` is undone by moving every position `a` places to the right, `pos + a`. When all the operations are undone, `pos` is where the cup *started*, and since cup `i` started at position `i`, the number of the cup is `pos + 1`. For the six-cup game with four operations, the program finds that position 3 holds cup 1, and from the other direction that cup 4 is at position 2 (both agree with the final real row `6 4 1 3 2 5`).

This *replay backwards* idea shows up often: the operations form a function, and a question about the inverse is answered by running the steps in reverse order with each step inverted. It is the same trick as undoing a list of edits. It makes sense whenever there are many operations and few questions.

> [!why]
> **Why remembering beats moving.** An operation that shifts the whole row changes every cell's address by the same amount, so it can be described by the *amount*, which is one number. Writing the amount costs one step. Applying it to every cell costs `n` steps, and almost all of that work is never looked at, because only the final row (or a single cup) is needed. The marker is lazy evaluation in its simplest form: record the change, apply it when somebody asks. Swaps do not shift the whole row, so they must touch their two cells, and they are cheap anyway. The general lesson reaches well beyond cups: if many operations will be applied and only the end result matters, look for a compact description of their combined effect.

### What it costs

With `n` cups and `q` operations:

| Method | Swap | Rotate | Total | Memory |
|---|---|---|---|---|
| move everything | 1 | about `n` | `O(n · q)` in the worst case | `O(n)` |
| move a marker | 1 | 1 | `O(n + q)` | `O(n)` |
| follow one cup | 1 | 1 | `O(q)` | `O(1)` |

For `n = q = 2·10⁵`, with half of the operations rotations, the first row is about 2·10¹⁰ cup moves, far past the 10⁸ steps a second can do ([[CPX-01.03]]). The next section works this out as a table. The other two are well under a million steps.

The printing at the end is `O(n)` for any method that prints the whole row. When the answer is a single number, tracking is the cheapest.

### Where the picture breaks

The shell game is fair for swaps and rotations, and not for everything you will meet:

- **The marker trick only works for operations on the whole row.** Rotating or reversing a *piece* of the row changes a different set of cells each time, so no single number describes it. Many segment reversals need a smarter structure (a later article).
- **Cups have no copies.** In a real array two cells can hold the same value, and *where is value 7* may have several answers.
- **A dealer reads the row from the arrow at the end.** In a program, any question asked *during* the game, such as *what is at position 5 now*, needs the same conversion `(start + 4) % n`.
- **Cups are not removed.** If operations insert or delete elements, the row changes length, and the marker idea needs a different structure.

### Common mistakes

> [!watch]
> **A rotation counted in the wrong direction.** Symptom: all answers are mirrored. Cause: `rotate left by k` coded as `start -= k`. Fix: check the direction on a six-cup example by hand, as in the trace above, before trusting a formula.

> [!watch]
> **Forgetting** `k mod n`. Symptom: an out-of-range access, or a wrong row, when `k` is larger than `n`. Cause: using `k` directly as an index offset. Fix: reduce with `% n` first, and keep `start` reduced.

> [!watch]
> **Negative remainders.** Symptom: a negative index and a crash or a garbage value. Cause: `(pos - a) % n` is negative in C++ when `pos < a`. Fix: add `n` and take the remainder again: `((pos - a) % n + n) % n`.

> [!watch]
> **Mixing 1-based and 0-based positions.** Symptom: swaps off by one, answers shifted. Cause: the statement counts from 1 and the array from 0. Fix: convert once, at the point where a position is read from the input, and keep the rest of the code 0-based.

> [!watch]
> **Doing the rotation for real in a loop.** Symptom: correct on small tests and a time limit on the large one. Cause: `rotate` or `insert` / `erase` at the front inside a loop of `q`. Fix: count the steps (`n · q`) before coding ([[CPX-01.04]]), and use a marker or tracking when it is too many.

> [!watch]
> **Replaying the operations forwards for an inverse question.** Symptom: the answer is the cup at the *tracked* position, not at the asked one. Cause: the question is the reverse direction. Fix: decide first whether the question is "where does it go" (forwards) or "what ends up here" (backwards).

> [!watch] **Overwriting a value during a swap.** Symptom: one number appears twice, and another one is gone. Cause: `a[i] = a[j]; a[j] = a[i];` copies `a[j]` into both places. Fix: `swap(a[i], a[j])`, or keep the first value in a helper variable.


### Check yourself

**Which seat number does the next instruction mean?** Seats hold A, B, C, D in that order. Remove the second person, then remove the second person again. Who is left if instructions refer to the current line?

<details class="answer">
<summary>Show the reasoning</summary>

After B leaves, the line is A, C, D. C now occupies position 2, so A and D remain. Crossing out the original seat number twice leaves C behind. Write the state after each instruction before choosing whether to keep gaps or close them.

</details>

1. **Q1:** After `R 2` on the row `1 2 3 4 5 6`, what is the row?

<details class="answer">
<summary>Show answer</summary>

`3 4 5 6 1 2`. The first two cups, `1` and `2`, go to the back in the same order.

</details>

2. **Q2:** The marker is at `start = 4` and `n = 6`. Which storage index holds position 5?

<details class="answer">
<summary>Show answer</summary>

`(4 + 5 - 1) % 6 = 8 % 6 = 2`. Storage cell 2 holds position 5.

</details>

3. **Q3:** Why is `(pos - a) % n` unsafe, and what is the safe form?

<details class="answer">
<summary>Show answer</summary>

In C++ the result of `%` takes the sign of the left operand, so it can be negative. The safe form is `((pos - a) % n + n) % n`.

</details>

4. **Q4:** The problem asks only where cup 7 ends up, with `n = q = 2·10⁵`. Which method fits?

<details class="answer">
<summary>Show answer</summary>

Tracking one element: `O(q)` time and no array. The marker method also works at `O(n + q)`, and moving everything would be too slow if there are many rotations.

</details>

5. **Q5:** How do you undo a left rotation by `a` when replaying backwards?

<details class="answer">
<summary>Show answer</summary>

Move the position `a` places to the right, `(pos + a) % n`. A swap undoes itself.

</details>

### Variants and extensions

- **Reversal of the whole row.** A flag `reversed` that flips the meaning of every position works like the marker. It combines with `start` if both appear.
- **Rotation of a segment.** Needs `O(length)` per operation with `std::rotate`, which is fine when the total is small.
- **Cyclic shifts of strings.** The same marker idea works for a string that is rotated many times and read once.
- **Many questions after one game.** Compute the whole final row once with the marker and answer each question by lookup.
- **Permutations.** A list of swaps defines a permutation. Applying it again and again is the topic of cycles in a later article.
- **Positions in a grid.** Rotating a row or a column of a grid uses the same marker per row ([[LNG-12.02]]).

### What to practise next

- **Drill 1:** write the naive and the marker versions, generate small random games, and compare the final rows. Then increase `n` and `q` and time both.
- **Drill 2:** add an operation `T` (reverse the whole row) to the marker version, with a flag, and test it against the naive version.
- **Drill 3:** for a game with `q` operations and `m` questions of the kind *which cup is at position `p`*, decide when it is cheaper to replay backwards `m` times than to build the full row once.

### Quick recap

- Ask for each operation: must I move the data, or can I remember what happened?
- A whole-row rotation is one number: keep a start marker, and convert positions with `(start + p - 1) % n`.
- If the question is about one element, follow its position and ignore the rest.
- For "what is at position `p`", replay the operations backwards, each one undone.
- Reduce `k` modulo `n`, use the double remainder for negatives, and convert 1-based positions once.
- Keep the naive version as the reference and compare on small random games.
