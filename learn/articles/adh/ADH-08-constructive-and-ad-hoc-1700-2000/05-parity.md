---
id: ADH-08.05
title: "Parity"
level: L5
hard: false
prereqs: [ADH-08.04]
cues: ["sliding tiles puzzle solvable", "choose signs to reach a sum", "every move flips two things", "odd or even decides"]
---

> [!story] The puzzle in the drawer
> A 2 × 3 sliding puzzle has tiles 1 to 5 and one gap. A friend hands you a scrambled board. Can it be solved, or did someone pry two tiles out and swap them?
>
> A small board can be searched. A 300 × 300 board has 90,000 cells and more arrangements than could ever be listed. You need a test, not a search.

Parity is the smallest invariant there is: one yes-or-no value. The art is choosing **what** to take the parity of. Often it is two things at once.

### The picture

> [!picture] Two light switches on one cord
> A hall has two lamps wired to a single cord. Every pull flips both. Whatever you do, "the two lamps agree" stays true or stays false for ever.
>
> | In the hall | In the puzzle |
> |---|---|
> | one pull of the cord | one slide |
> | lamp one | parity of the arrangement |
> | lamp two | parity of the gap's distance from home |
> | both lamps off | the solved board |
> | lamps that disagree | an unsolvable board |
>
> **Where the picture breaks:** the lamps show that disagreeing boards are stuck. They cannot show that every agreeing board is reachable. That needs a separate argument.

### The idea in plain words

Read the board row by row as an arrangement of the cells. One slide swaps the gap with a neighbour. That is one swap, so the arrangement changes parity. The gap also moves one step, so its distance to the bottom-right corner changes by one. Both flip together.

### A tiny example by hand

To find the parity of an arrangement, give each tile the cell it belongs in, and follow the arrows until they close. An arrangement of `N` things that forms `c` circles can be sorted in `N − c` swaps, as in [[ADH-06.05]]. The parity of `N − c` is the parity of the arrangement.

**Predict** whether this board is solvable.

{{trace: ADH-08/05.trace.md}}

![A board before and after one slide. The number of swaps and the gap distance both change parity.](img/05.svg)

*One slide, both switches.*

### The precise version

For an $R \times C$ board with $R, C \ge 2$, let $\sigma$ be the parity of $RC - c$, where the gap counts as a tile that belongs in the last cell. Let $\delta$ be the gap's row distance plus column distance from the last cell.

**The board is solvable exactly when** $\sigma \equiv \delta \pmod 2$.

### Why it works

> [!why] Necessary
> The solved board has σ = 0 and δ = 0. Each slide flips both. So every board you can reach has σ and δ of equal parity. Slides can be undone, so a solvable board must satisfy this too.

> [!why] Why it is also enough
> First slide the gap to the last cell. Now δ = 0 and σ must be even. On any 2 × 2 corner, circling the gap moves three tiles one place round, a **three-cycle**. By first walking tiles into that corner and then undoing the walk, you can three-cycle any three tiles. Every even arrangement is a product of three-cycles. So every even arrangement is reachable.

The middle claim, that any three tiles can be brought into one 2 × 2 corner, takes case work on the smallest boards. Here the statement is also confirmed by a breadth-first search of all boards of sizes 2 × 2, 2 × 3 and 3 × 2 in this lesson's tests.

### The proof, walked through the example

The board 4 1 3 / 2 gap 5 has an odd arrangement and a gap one step from home. Slide tile 5 left, which moves the gap right. The board is now 4 1 3 / 2 5 gap. The arrangement is even and the gap distance is 0. Both lamps flipped, and they still agree.

Every board on the way to the solution keeps that agreement. A board with one lamp on and one off can never join them, which is half of all boards. For 2 × 3 that means at most 360 of the 720 arrangements are reachable. The sufficiency argument says all 360 are.

This suggests a good test for any invariant claim: **count**. If the invariant splits the states in two and a search from the goal reaches exactly half, nothing else is hiding. If it reaches fewer, there is a second invariant you have not found yet. Run that count before trusting a "necessary and sufficient" statement, especially on the thin boards, where it fails.

### What it costs

Following the circles is $O(RC)$. Counting inverted pairs by two loops is $O((RC)^2)$, which is $8 \times 10^9$ for 90,000 cells. Use the circles.

### The code

{{code: ADH-08/slide.hpp region=solve}}

### Example problem E1: signs on a row of numbers

> **Problem.** Given `n` and `s`, put `+` or `−` before each of 1, 2, …, `n` so that the result is `s`, or say it cannot be done.

**Two necessary conditions.** The largest total is `T = n(n + 1)/2`, so `|s| ≤ T`. Turning a `+v` into `−v` changes the result by `2v`, an even number. So `s` and `T` have the same parity.

**Sufficient too.** We need the negated numbers to add to `need = (T − s)/2`, a value between 0 and `T`. Go from `n` down to 1 and take each number if it still fits.

Why does this never get stuck? Claim: with the numbers 1 to `v` left, every need from 0 to `v(v + 1)/2` can be met. If `need ≥ v`, take `v`. The rest is at most `v(v − 1)/2`. If `need < v`, skip `v`; then `need ≤ v − 1 ≤ v(v − 1)/2`. Either way the claim holds for `v − 1`. That is induction from [[ADH-08.02]].

{{code: ADH-08/signs.hpp region=solve}}

For `n = 2 × 10^5`, `T` is about $2 \times 10^{10}$, so both `n` and `s` live in `long long`.

### Parity habits worth keeping

- Ask what one move adds. If it is always even, the total's parity is fixed.
- Ask what flips **every** time. Then the parity of the move count is known.
- Pair two things that flip together, as here.
- A chessboard colouring is parity of row plus column.
- In a graph, the number of odd-degree vertices is even.

### The three-cycle, by hand

Take the 2 × 2 corner with the gap bottom right:

| Step | Top row | Bottom row |
|---|---|---|
| start | a b | c gap |
| slide c right | a b | gap c |
| slide a down | gap b | a c |
| slide b left | b gap | a c |
| slide c up | b c | a gap |

The gap is back where it began. The tiles moved `a → b → c → a` around the three places. That is the three-cycle. Repeating it twice turns them the other way. Three slides of this kind generate nothing but even arrangements, which matches the invariant.

### Example problem E2: exactly k steps

> **Problem.** A robot on an unbounded grid starts at (0, 0). Each step moves one square up, down, left or right. Can it stand on (x, y) after exactly `k` steps?

**Necessary.** It needs at least `|x| + |y|` steps. Each step changes row plus column by one, so after `k` steps the parity of `x + y` equals the parity of `k`.

**Sufficient.** Walk straight there in `|x| + |y|` steps. The steps left over are even in number. Spend them in pairs: one step out, one step back.

So the test is `k ≥ |x| + |y|` and `(k − |x| − |y|)` even. It is two lines of code, and the proof is the construction. Watch the types: `x`, `y` and `k` may be near $10^{18}$, so compare `|x|` with `k` first and then `|y|` with `k − |x|`, to avoid an overflowing sum.

The pattern "bound plus parity, and waste the spare moves in pairs" appears in many disguises. Exact swap counts in [[ADH-04.02]] used it too.

### Worked example: lamps that switch in pairs

Seven lamps show `1 0 0 1 1 0 1`. A move flips two **neighbouring** lamps. Can all be switched off, and with how few moves?

**Necessary.** A move changes the number of lit lamps by −2, 0 or +2. So its parity never changes. Four lamps are lit, an even number, so there is hope.

**Sufficient.** Go from left to right. If a lamp is lit, flip it together with its right neighbour. That pushes the light to the right until it meets another and both go out. With an even number nothing is left at the end.

**Fewest moves.** The first lamp can only be changed by the first pair. So it is **forced** whether this pair is used. Then the second is forced, and so on. Pair `i` is used exactly if the first `i` lamps contain an odd number of lit ones. The counts are 1, 1, 1, 2, 3, 3, 4, so five are odd, and five moves are needed.

The parity gave the test, and the prefix parities gave the solution too.

### Where the picture breaks

A 1 × 4 board also passes both lamps' test on many positions it can never reach. There the gap can only shuffle along a line and tiles never pass each other. The theorem needs both sides to be at least 2.

### Mistakes and misconceptions

> [!watch] Ignoring the gap's position
> The 2 × 2 board `1 2 0 3` is one slide from solved. Its arrangement is odd, so a test of swaps alone says no.

> [!watch] Using the odd-width rule on an even width
> "Tiles must have even inversions" is true for odd widths. It fails on the 2 × 2 board `0 1 3 2`.

> [!watch] Applying the test to one row
> The 1 × 4 board `0 2 3 1` passes the formula. It cannot be solved.

> [!watch] Measuring the gap from the wrong corner
> The solved 2 × 3 board has the gap at the bottom right. From the top left, its distance is `1 + 2 = 3`, an odd number, but the arrangement is even. The program says that even the solved board cannot be solved. Measure to the place where the gap **belongs**, and test the goal itself first.

> [!watch] Testing only the size, not the parity
> For `n = 1` and `s = 0` the bound `|s| ≤ 1` holds. But the only sums are +1 and -1. Changing a sign changes the sum by an even number, so `s` must have the same parity as `n(n+1)/2`. Test both.

> [!watch] Taking small numbers first
> For `need = 2` with `n = 2`, taking 1 first leaves 1 unmet. Taking 2 first works.

> [!watch] Computing `n(n + 1)/2` in `int`
> For `n = 2·10^5` the product is 4·10^10, before it is halved. That is twenty times the limit of `int`. The parity you then test belongs to a random number. Write `1LL * n * (n + 1) / 2`.

### Check yourself

**1. Swap two tiles** of a solved board by hand. Is it solvable?

<details class="answer">
<summary>Which lamp flipped?</summary>

No. One swap changes the parity of the arrangement, but the gap stays where it is. A slide always changes both.

</details>

**2. Can a solvable** board need an odd number of slides?

<details class="answer">
<summary>Read the gap distance</summary>

Yes. The number of slides has the parity of δ, so it is odd exactly when δ is odd.

</details>

**3. Signs:** is `n = 5`, `s = 0` possible?

<details class="answer">
<summary>Look at T</summary>

No. `T = 15` is odd, and changing signs keeps the sum odd, so 0 is never reached.

</details>

**4. Which** `n` allow `s = 0` at all?

<details class="answer">
<summary>T must be even</summary>

Those with n(n + 1)/2 even: n leaves remainder 0 or 3 when divided by 4.

</details>

**5. Explain** why reachability is symmetric here.

<details class="answer">
<summary>Undo a slide</summary>

Every slide can be reversed by sliding the same tile back.

</details>

**6. Three lamps** flip each move among ten. Is the parity of lit lamps fixed?

<details class="answer">
<summary>Add three odd changes</summary>

No. It flips on every move, so after m moves it equals the start plus m, mod 2.

</details>

### Change one thing

Let the goal have the gap in the **top left**, followed by 1 to 5. Which two lines of the code change? Change the home cells and the corner you measure from, then test on the goal itself.

**Book shelf.** [[book:ZTZ:104|Zeitz, section 3.4]] has parity proofs. [[book:PAPS:289|Sannemo]] proves that each swap changes the parity of inversions. [[book:ENG:39|Engel, chapter 2]] is full of colouring parity.

> [!pause] Before moving on
> Find two things that flip together and you have a test. Then prove it is enough. Next we face greedy rules whose proofs need more than a swap.
