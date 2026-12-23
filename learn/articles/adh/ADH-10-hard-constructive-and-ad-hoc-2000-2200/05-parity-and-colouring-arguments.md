---
id: ADH-10.05
title: "Parity and colouring arguments"
level: L6
hard: false
prereqs: [ADH-10.04]
cues: ["colouring argument", "domino tiling", "two cells removed", "Gomory theorem", "Hamiltonian cycle"]
---

> [!story] The damaged chessboard
> A chessboard has lost two opposite corners. 62 cells are left. A domino covers two neighbouring cells. Can 31 dominoes cover the board?
>
> The number fits. People try for a long time and always end with two single cells. Then somebody points at the colours. Opposite corners have the **same** colour. So 32 cells of one colour and 30 of the other are left. Every domino covers one of each. Case closed, without trying a single covering.

### The picture: count each colour separately

> [!picture] Paint the board and count again
> A plain count of cells is too coarse. Colours split it into several counts, and each must fit.
>
> | On the board | In the proof |
> |---|---|
> | a domino | one black and one white cell |
> | the colouring | a function of the position, here `(r + c) mod 2` |
> | the balance of the colours | the invariant |
> | two holes of the same colour | the balance is broken |
> | a round trip through all cells | the construction for holes of different colour |

![Each domino covers one cell of each colour](img/domino.svg)

### The idea in plain words

A colouring gives each cell a class. If every piece covers the classes in a fixed proportion, then the whole covered area must have this proportion too. If it does not, a covering is impossible. The art lies in the choice of the colouring: it must suit the **piece**, and it does not have to be the chessboard pattern.

### A tiny example by hand

A board with 2 rows and 4 columns. The cells are numbered 0 to 7 row by row. The program walks through all cells in a closed loop: 1, 2, 3, 7, 6, 5, 4, 0.

{{trace: ADH-10/domino.trace.md}}

The cells 0 and 3 are missing. They have different colours: 0 is black, 3 is at row 0 and column 3, so white.

> [!pause] Predict first
> Remove 0 and 3 from the loop. How long are the two remaining pieces?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One piece is 1, 2 with length 2. The other is 7, 6, 5, 4 with length 4. Both are even, so each can be cut into dominoes: 1–2, 7–6, 5–4.
>
> </details>

### The precise version

Let the board have `h` rows and `w` columns, with `h, w ≥ 2` and an even number of cells. Two cells are removed.

**Theorem** (Gomory). The rest can be covered with dominoes exactly when the two removed cells have different colours.

1. Same colour: impossible, by counting.
2. Different colours: build a closed loop through all cells.
3. The removed cells cut the loop into two pieces. Each has an even length.
4. Cut each piece into neighbouring pairs.

{{code: ADH-10/domino.teach.cpp region=solve}}

**The loop.** Leave column 0 free. Go through the rows like a snake in the columns 1 to `w − 1`: the first row to the right, the next to the left. After an **even** number of rows the snake ends at column 1 in the last row. Step to column 0 and go straight back up. If the number of rows is odd, exchange rows and columns: that is what `flip` does.

### Why it works

**In one breath.** Along the loop the colours alternate, so between two cells of different colour lies an even number of cells.

**Same colour is impossible.** Each domino covers a black and a white cell. The full board has as many black as white cells, since it has an even number of cells and the loop alternates. Without two cells of the same colour, the numbers differ by 2. No set of dominoes can cover that.

**Different colours always work.** Neighbours on the loop are neighbours on the board, so the colours alternate. Let the removed cells be at the positions `i < j` in the loop. As the colours differ, `j − i` is odd. The piece between them has `j − i − 1` cells, an even number. The other piece has `h·w − 2 − (j − i − 1)` cells, which is even too. A path with an even number of cells is covered by taking pairs from one end to the other.

**Check on the tiny example.** The positions of 3 and 0 in the loop are 2 and 7. The difference is 5, odd. ✓

### What it costs

`O(h·w)` for building the loop and cutting it. A general covering of a board with many holes needs a matching ([[GR-10]]). For two holes, the theorem is faster and also explains the answer.

### Example problem E1: two missing cells

> **Problem.** A board with `h` rows and `w` columns has lost two cells. Print a covering with dominoes or `NO`.
>
> Limits in the local tests: `2 ≤ h, w ≤ 5`.
>
> Example: `2 4` without the cells 0 and 3 gives three dominoes; without 0 and 2 the answer is `NO`.

**From first reading to a plan.** First count. An odd number of cells means `NO`. Then paint. If the colours are balanced, look for a construction that works for **every** position, not for a search.

**Testing.** The answers are compared with a backtracking search. Every printed covering is checked: neighbours, no cell twice, no cell left out.

{{code: ADH-10/domino.contest.cpp region=snippet}}

### Choosing other colourings

**Straight pieces with three cells.** Paint with three colours by `(r + c) mod 3`. Each straight piece, horizontal or vertical, covers all three colours once. On an 8 × 8 board the colours appear 21, 22 and 21 times. If one cell is removed and the rest is covered, the removed cell must have the colour that appears 22 times. The same holds for the colouring `(r − c) mod 3`. Together only four cells are possible: those at the rows and columns 2 and 5, counted from 0.

**Straight pieces with four cells.** Can a 10 × 10 board be covered with 1 × 4 pieces? The number `100/4 = 25` fits. Paint with four colours by `(r + c) mod 4`. The colours appear 25, 26, 25 and 24 times. Not equal, so it is impossible.

**T-shaped pieces.** A T-shaped piece with four cells covers 1 or 3 cells of one colour in the chessboard pattern. So an even number of such pieces is needed for a balanced board: a 6 × 6 board needs 9, which is odd, so it is impossible.

**Knights.** A knight changes colour with every move. After an odd number of moves it is on the other colour. So a closed tour through all cells exists only if the number of cells is even.

> [!pause] Quick check
> A 5 × 5 board, and a bug on each cell. At a signal, each bug crawls to a neighbouring cell. Must some cell be empty afterwards?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes. There are 13 cells of one colour and 12 of the other. The bugs from the 12 cells land on the 13. At least one of these stays empty.
>
> </details>

### Parity without a board

The same thinking works wherever things come in pairs or change sides:

- **Handshakes.** In any group, the number of people with an odd number of handshakes is even, because the sum of all numbers is twice the number of handshakes.
- **Turning glasses.** Seven glasses stand upright. In each move, turn exactly four. Can all be upside down? Each move changes the number of upright glasses by 4, 2, 0, −2 or −4. It stays odd. So it never becomes 0.
- **Permutations.** Each swap of two elements changes the parity of the number of inversions. So after an even number of swaps, only half of all orders are possible.

Engel's book has a whole chapter of colouring proofs [[book:ENG:39|(chapter 2)]].

### Where the picture breaks

> [!picture] Where the colours stop helping
> A colouring can prove "impossible". It cannot prove "possible".
>
> | The picture suggests | What is true |
> |---|---|
> | balanced colours mean that it works | two holes can cut off a corner cell; with **more** than two holes, balance is not enough |
> | the chessboard pattern is the right one | the colouring must fit the piece |
> | one colouring decides | try several; each gives a new condition |
> | a loop exists on every board | not with one row, and not with an odd number of cells |

### Mistakes and misconceptions

> [!watch] Concluding "possible" from the colours
> Take a 4 × 4 board and remove the two neighbours of a corner and two cells of the other colour elsewhere. The balance is right, but the corner cell has no neighbour left. The theorem speaks about exactly **two** holes.

> [!watch] Using the theorem for a board with one row
> In a row of 4 cells, remove the cells 1 and 2 (counted from 0). They have different colours, but the cells 0 and 3 are single. There is no loop with one row. The condition `h, w ≥ 2` matters.

> [!watch] Building the loop with an odd number of rows
> For 3 rows, the snake ends on the far side and cannot step into column 0. The last step jumps over the board. The code exchanges rows and columns in this case.

> [!watch] Computing the colour from the cell number
> For `w = 4`, the cells 0 and 4 lie below each other and have different colours, but both numbers are even. Use `(r + c) mod 2`, not `number mod 2`.

> [!watch] Removing the same cell twice
> If both holes are the same cell, 7 cells are left on the 2 × 4 board. The test for the colours gives "same" and prints `NO`, which is right. In other programs this case crashes.

> [!watch] Letting the second piece of the loop end
> The second piece goes past the end of the list to its beginning. Without the index modulo `n`, the cells before the first hole stay uncovered.

> [!watch] Searching by backtracking
> For 5 × 5 it is fast. For 20 × 20 with an impossible pair of holes it runs practically for ever, although one count is enough.

### Check yourself

**1. Predict.** A 7 × 7 board loses one corner. Is a covering by dominoes possible?

<details class="answer">
<summary>Answer</summary>

Yes. 48 cells are left. The corner has the more frequent colour (25 against 24), so the balance is right. One construction: the rest of the first row is a 1 × 6 strip, and below it lies a 6 × 7 board.

</details>

**2. Predict.** The same board loses a neighbour of the corner instead.

<details class="answer">
<summary>Answer</summary>

Impossible. That cell has the rarer colour. 25 and 23 cells are left.

</details>

**3. Compute by hand.** How many cells of each colour has a 3 × 5 board?

<details class="answer">
<summary>Answer</summary>

8 and 7. The corner colour is in the majority.

</details>

**4. True or false.** If a covering exists, each colouring with equal parts per piece is balanced.

<details class="answer">
<summary>Answer</summary>

True. Each piece contributes equally to each colour, so the total does too.

</details>

**5. Find the bug.** "The board has 100 cells and 100 is divisible by 4, so 1 × 4 pieces can cover it."

<details class="answer">
<summary>Answer</summary>

Divisibility is only the first condition. With four colours the counts are 25, 26, 25 and 24.

</details>

**6. What changes if.** a third and a fourth cell are removed, balanced again?

<details class="answer">
<summary>Answer</summary>

The theorem no longer applies. Use bipartite matching: black cells on the left, white on the right.

</details>

**7. Explain it back.** Why must the distance between the holes along the loop be odd?

<details class="answer">
<summary>Answer</summary>

The colours alternate along the loop. Different colours means an odd number of steps. The cells in between are one fewer, which is even.

</details>

### Change one thing

The dominoes may also be placed **diagonally**. Predict what happens to the argument.

A diagonal domino covers two cells of the same colour in the chessboard pattern. The balance is no longer invariant. Try stripes: colour the rows alternately. A diagonal and a vertical domino cover one cell of each kind, but a horizontal one covers two of the same. So no simple colouring forbids anything, and more boards become possible.

### Quick recap

- Choose a colouring in which each piece covers a fixed number of each colour.
- Unequal counts prove that a covering is impossible.
- Equal counts prove nothing by themselves.
- For two holes of different colour, a closed loop gives a covering.
- Parity also works for handshakes, glasses, swaps and knights.
