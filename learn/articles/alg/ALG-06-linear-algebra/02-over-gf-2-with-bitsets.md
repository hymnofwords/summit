---
id: ALG-06.02
title: "Over GF(2) with bitsets"
level: L7
hard: false
prereqs: [ALG-06.01]
cues: ["Gaussian elimination over GF(2)", "bitset", "XOR equations", "lights out", "parity constraints"]
---

> [!story] The corridor with magic switches
> In a corridor there are lamps and switches. Each switch turns several lamps at once: those that are on go off, and those that are off go on. Pressing a switch twice does nothing. Which switches must be pressed so that exactly the wished lamps are on?
>
> There is no "a little" here, only yes and no. So we calculate with two numbers, 0 and 1, and `1 + 1 = 0`. This makes elimination simpler, and a computer can treat 64 columns in a single step.

### The picture: one equation per lamp

> [!picture] Lamps and switches
> For each lamp, count the pressed switches that act on it. The lamp changes if the number is odd.
>
> | In the corridor | In the program |
> |---|---|
> | switch `j` | the variable `j`, 1 = pressed |
> | lamp `i` | the row `i` |
> | "switch `j` acts on lamp `i`" | bit `j` in the row `i` |
> | the wished state (changed or not) | the bit `vars` in the row |
> | taking two equations together | `a[i] ^= a[r]` |

![No division is needed: the only non-zero number is 1.](img/gf2.svg)

### The idea in plain words

It is the method of [[ALG-06.01]] with two simplifications. The only number other than 0 is 1, so nothing has to be divided. And subtracting is the same as adding, namely XOR. A whole row fits in a few machine words.

### A tiny example by hand

`a + b = 1`, `b + c = 1`, `a + c = 0`. The first three bits belong to `a, b, c`, the last one is the right-hand side.

{{trace: ALG-06/gf2.trace.md}}

The third row disappears: it follows from the other two. `c` is free. For `c = 0`: `a = 0`, `b = 1`. For `c = 1`: `a = 1`, `b = 0`. So there are two solutions.

> [!pause] Predict first
> What if the third equation is `a + c = 1`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The sum of all three left sides is 0, but that of the right sides is `1 + 1 + 1 = 1`. A contradiction: no solution.
>
> </details>

### The precise version

`a[i]` is a `bitset` with `vars + 1` bits used. For each column `c`: search for a row from `r` on with the bit `c`, swap it up, and XOR it onto **all** other rows with this bit. At the end:

- a row with zeros on the left and a 1 on the right: no solution,
- otherwise `2^(vars − r)` solutions.

{{code: ALG-06/gf2.teach.cpp region=solve}}

### Why it works

The numbers 0 and 1 with addition and multiplication modulo 2 obey the usual rules, since 2 is prime. So everything from [[ALG-06.01]] holds, including the proof. Subtraction is XOR because `−1 = 1`.

**Why pressing twice or changing the order does not matter:** addition can be done in any order, and `x + x = 0`.

**In one breath.** It is the same elimination, in a world with only two numbers.

**Check on the tiny example.** `a = 0, b = 1, c = 0`: `0 + 1 = 1`, `1 + 0 = 1`, `0 + 0 = 0` ✓.

### What it costs

`O(rows · pivots · vars/64)`. In a local run, a random matrix with 2048 rows and 2048 columns took 0.023 seconds. Without packing the bits, it would be up to 64 times more work.

`std::bitset` needs its size at compile time. If the sizes in a statement vary a lot, choose the maximum, or work with a vector of `uint64_t`.

### Example problem E1: lamps

> **Problem.** In how many ways can switches be chosen so that exactly the wished lamps are on?
>
> Limits in the local tests: `n, m ≤ 10`.
>
> Example: rows with only zeros.

**From first reading to a plan.** Signal words: "twice does nothing", "even or odd", "toggles". First bring the start state to the right-hand side: right-hand side = start XOR wish.

**Testing.** All `2^m` choices.

{{code: ALG-06/gf2.contest.cpp region=snippet}}

### Finding the solution and the shortest one

The program above only counts. To print a solution, remember the pivot row of each column. Set the free variables to 0. Then each pivot variable is the right-hand bit of its row.

**With the fewest presses:** there are `2^k` solutions for `k` free variables. For small `k`, try them all. For large `k` this is a hard problem in general (finding the nearest code word). In statements, the structure must help then.

### Lights Out

On an `n` by `n` board, a press changes a cell and its neighbours. That gives `n²` unknowns. For `n = 40` those are 1600: fine with bitsets.

There is a better way. If you know the presses of the **first row**, all others are forced: a lamp in row 1 that is still wrong can only be repaired from row 2 below it, and so on. So only `n` unknowns are left. Follow them symbolically downwards (each cell is a bitset over the first row). The last row gives `n` equations.

Is the solution unique? The number of pivots of the board matrix tells it: for `n = 1, 2, 3` it is 1, 4, 9, so all variables are determined. For `n = 4` it is 12 of 16, and for `n = 5` it is 23 of 25. So on the 4 by 4 board, only one state in `2^4 = 16` can be solved, and then in 16 ways.

> [!pause] Quick check
> How many of the states of the 5 by 5 board can be solved?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One in `2^(25 − 23) = 4`.
>
> </details>

**By hand on the 3 by 3 board, all lamps on.** Let the presses of the first row be `a, b, c`. A cell in the second row must be pressed exactly if the lamp above it is still on after the first row.

- Above left: the lamp is on at the start and is changed by `a` and `b`. So the press below it is `1 + a + b`.
- In the middle: `1 + a + b + c`. On the right: `1 + b + c`.
- The third row in the same way: the lamp (2, 1) is changed by `a` above it, by itself and by its right neighbour. So the press below it is `1 + a + (1 + a + b) + (1 + a + b + c) = 1 + a + c`.
- In the middle, `1 + b + (1 + a + b) + (1 + a + b + c) + (1 + b + c) = 0`, and on the right again `1 + a + c`.

Now the lamps of the third row must go off. The left one: `1 + (1 + a + b) + (1 + a + c) + 0 = 1 + b + c = 0`. The middle one: `1 + (1 + a + b + c) + (1 + a + c) + 0 + (1 + a + c) = a + b + c + 0 = 0`. The right one: `1 + a + b = 0`.

From the first and the last follows `a = c`. The middle one then says `b = 0`, and so `a = c = 1`. The presses: the four corners and the centre. Three unknowns in place of nine were enough.

### Further places where GF(2) hides

- **Cycles in a graph.** Give each edge a bit. The sets of edges with an even degree at each vertex are the solutions of `n` equations. There are `m − n + (number of components)` free variables. So a connected graph has `2^(m − n + 1)` such sets.
- **Products that are squares.** For each number, note for every prime whether its exponent is odd. A product is a square exactly when the sum of these vectors is 0 ([[ALG-06.08]]).
- **Path XOR.** The largest XOR of a path from 1 to `n` in a graph with weights: take any path, and a basis of the cycle values.
- **Two states with memory.** Shift registers and simple random generators are linear over GF(2). From enough output bits, elimination recovers the internal state.
- **Parity statements.** "An odd number of the persons `a`, `b`, `c` tell the truth." With only two persons per statement, a disjoint-set structure with parity is enough ([[DS-06]]).

### Several right-hand sides, and questions about them

"Which of `q` wished states can be reached?" Do not eliminate `q` times. Give each row its own extra bits: append the identity matrix, so that each row remembers from which old rows it was made. For a new right-hand side `b`, a zero row with the memory `t` demands that the XOR of the `b_i` with `i` in `t` is 0. That costs `O(rows/64)` per zero row.

If the switches are thought of as vectors, there is a shorter way: put them into a XOR basis ([[ALG-03.01]]) and test whether the wish can be reduced to 0.

### Where the picture breaks

> [!picture] Where the corridor differs
> Two states are essential. As soon as there are three, the method changes.
>
> | The picture suggests | What is true |
> |---|---|
> | it works for lamps with three colours | then calculate modulo 3, with division, without bitsets |
> | the order of pressing matters | no; a solution is a set |
> | few switches are enough | the number of presses is not considered at all |
> | each lamp can be controlled | not if two rows are equal: then two lamps always change together |

### Mistakes and misconceptions

> [!watch] The start state forgotten
> The right-hand side says which lamps have to **change**. For lamps that are on at the start and are to stay on, it is 0.

> [!watch] Rows and columns exchanged
> Each row is one equation, so it belongs to one lamp. The input often lists for each **switch** the lamps that it changes. If you write such a line into one row, you solve the exchanged system, and with 3 switches and 5 lamps even the size is wrong. Set the bit in row "lamp", column "switch".

> [!watch] Forgetting the bit for the right-hand side in the XOR
> From `a = 1` and `a + b = 1` follows `b = 0`. If only the coefficients are combined, the second row says `b = 1`, because its right-hand side was not changed. Store the right-hand side as an extra column in the same `bitset`. Then one `^=` changes everything together.

> [!watch] The size of the bitset too small
> `vars + 1` bits are needed. With 64 variables, `bitset<64>` has no room for the right-hand side.

> [!watch] Counting with `1 << k` for `k ≥ 31`
> With 40 free switches there are `2^40` solutions. `1 << 40` is undefined for an `int`, and even `1LL` ends at 62. With 1000 free switches, no built-in type is large enough. Statements ask for the number modulo a prime. Double and reduce `k` times.

> [!watch] Clearing only downwards and then reading off
> The rows are `x + y = 1` and `y = 1`. Read off directly, the first one gives `x = 1`. But it still contains the pivot variable `y`, and the right value is 0. Either clear the column above the pivot too, or put in the values from the bottom upwards.

> [!watch] OR in place of XOR
> "The lamp is on if at least one of its switches is pressed" sounds like the same problem. But pressing two switches gives `1 OR 1 = 1`, not 0, so rows cannot be added to each other. Elimination gives nonsense here. Look for the word "toggles". For OR, other methods are needed.

### Check yourself

**1. Compute by hand.** `a + b + c = 1`, `a + b = 0`.

<details class="answer">
<summary>Answer</summary>

Two solutions. Subtracting gives `c = 1`, and `a = b` can be 0 or 1.

</details>

**2. Predict.** How many solutions are there with 10 switches, 7 pivots and no contradiction?

<details class="answer">
<summary>Answer</summary>

`2^3 = 8`: three variables are free, and each can be 0 or 1.

</details>

**3. True or false.** If a state can be reached in exactly 4 ways, every state can be reached in exactly 4 ways.

<details class="answer">
<summary>Answer</summary>

False. Every **reachable** state has 4 ways, but some may not be reachable.

</details>

**4. Find the bug.** `if (i > r && a[i][c]) a[i] ^= a[r];` with the reading off "`x_c` = right-hand bit".

<details class="answer">
<summary>Answer</summary>

It clears only below. The upper rows still contain later variables.

</details>

**5. What changes if.** each switch may be pressed at most once, and the order matters?

<details class="answer">
<summary>Answer</summary>

Nothing for the first part: twice would be useless anyway. The order plays no part, so only the number of **sets** is asked. If orders are counted, multiply each set of size `k` by `k!`.

</details>

**6. Compute by hand.** The number of edge sets with even degrees in the complete graph with 4 vertices?

<details class="answer">
<summary>Answer</summary>

8. There are `6 − 4 + 1 = 3` edges outside a spanning tree, and each can be chosen freely.

</details>

**7. Explain it back.** Why are 64 columns treated in one step?

<details class="answer">
<summary>Answer</summary>

XOR works on all bits of a machine word at the same time, and the columns do not influence each other.

</details>

### Change one thing

A lamp has three states 0, 1, 2, and a press moves it on by one. Predict the changes.

Calculate modulo 3. A switch can be pressed 0, 1 or 2 times. The pivot can be 2, its inverse is 2. Without bitsets the time is `O(n³)`, or each row is stored as **two** bitsets with a clever addition.

### Quick recap

- Even and odd: linear equations modulo 2.
- XOR a row onto all others that have the bit.
- `2^(free variables)` solutions or none.
- 64 columns per step; `n = 2000` is easy.
- Right-hand side = start XOR wish.
