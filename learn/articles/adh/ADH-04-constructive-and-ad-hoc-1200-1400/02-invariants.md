---
id: ADH-04.02
title: "Invariants"
level: L3
hard: false
prereqs: [ADH-04.01]
cues: ["invariants", "invariant", "something that never changes", "parity argument", "odd or even count", "impossible to reach", "can we reach the target state", "prove it is impossible", "exactly k moves", "wasting two moves", "parity of the number of swaps", "out-of-order pairs", "colouring argument", "modulo invariant", "monovariant", "yes or no reachability", "toggle two neighbours", "closed system"]
---

> [!story] The caretaker's switch panel
> A long corridor has `n` lamps in a row. The caretaker's panel has one plate between each two neighbouring lamps, and each plate has a single button. Pressing it flips both lamps next to it: a lit lamp goes dark and a dark lamp lights up. One evening some lamps are lit and the caretaker wants the whole corridor dark. She tries for a while with seven lamps, three of them lit. Whatever she presses, one lamp always stays lit. A young helper notices something: "Every press turns on one lamp and turns off one, or turns two on, or turns two off. The number of lit lamps goes up by two, down by two or stays the same. It is odd now, so it is odd always. Zero is not odd." The helper has not found a way to switch them off. The helper has found a reason why no way exists.

In the last section the key observation turned a process into a count. This section is about a different kind of observation: finding something that *does not change*. Such a quantity or property is called an **invariant**. It gives two powers at once. It can prove that a goal is *impossible* (the goal has a different value of the invariant than the start), and, combined with a construction, it can describe exactly which goals are possible. Problems that ask "can we reach this?" or "can we do it in exactly `K` moves?" are very often invariant problems in disguise.

### The picture: a closed room of marbles

> [!picture] Friends trading marbles in a closed room
> Some friends sit in a room with the doors shut. They may trade marbles with each other in any way they like: swaps, gifts, long chains of exchanges. The pile each person owns changes all the time. The *total* number of marbles in the room never does.
>
> | In the room | In the problem |
> |---|---|
> | the marbles each friend owns | the current state of the puzzle |
> | one trade between two friends | one allowed move |
> | the total number of marbles in the room | the **invariant** |
> | the doors are shut | the move set is complete: no move changes the invariant |
> | a friend claims to own 50 marbles when the room holds 30 | a goal state whose invariant differs from the start: unreachable |
> | someone opens the door and a marble rolls in | a move that does change the quantity: the invariant is broken, and the argument fails |

![Two dashed rooms side by side. The left room is labelled even number lit and holds rows of lamps with zero, two and two lit. The right room is labelled odd number lit and holds rows with one, three and three lit. Arrows run between rows inside each room. A dashed red line between the rooms is marked no move crosses.](img/parity.svg)

The picture shows what an invariant looks like from outside: a *wall* between two groups of states. Every move stays on one side of the wall. If the start is on the left and the goal is on the right, no sequence of moves can bring you there, and you do not need to try any of them.

The trace shows two experiments. First, a successful clearing of the lamps `1 0 1 0 0`, with the lit count printed after each move: it stays even. Second, every arrangement reachable from `1 1 1` found by trying every move: all of them have an odd number of lit lamps, so `0 0 0` is not among them.

{{trace: ADH-04/lamps.trace.md}}

### The idea in plain words

**An invariant is a property that every move preserves.** If the state is `s` and a move takes it to `s'`, the property has the same value for `s` and `s'`. Then it has the same value for every state reachable from `s`.

**Look for invariants by asking what a move cannot do.** Write the allowed moves down in a table. For each move ask: what stays the same? The usual answers are:
- a **sum** (a move shifts something from one place to another);
- a **parity** (a move changes a count by an even amount, or flips something twice);
- a **sum modulo** `m` (a move adds a multiple of `m`);
- a **count of items of one kind** (the move creates and destroys equal numbers of each kind, as in a colouring argument);
- the **parity of a permutation** (every swap flips it);
- an **XOR** of all the values.

**Impossibility is the easy half.** If the invariant of the start differs from the invariant of the goal, answer NO. You do not search.

**Possibility is the hard half.** If the invariants agree, it does not follow that the goal is reachable: there may be a second invariant, or the moves may be too weak. To answer YES, show a construction. A good invariant problem has an answer of the form "reachable exactly when the invariant matches", and the construction proves it.

**A monovariant moves one way only.** Sometimes no quantity stays fixed, but one always goes down (or always up). Then the process must stop. Section 05 uses this idea: the number of out-of-order pairs in a list goes down with every useful swap.

**Exactly** `K` **moves needs a second thought.** Moves can often be wasted in pairs: make a move and undo it. So "exactly `K`" splits into "at least the minimum", "the same parity as the minimum" and "there is something to waste". Parity decides the middle part.

### A tiny example by hand

**Lamps.** Take `1 1 0 1 1`. Four lit lamps, an even number. Press the plate between lamps 1 and 2: both go dark, giving `0 0 0 1 1`. Press the plate between 4 and 5: all dark. Two presses.

Take `1 0 1 0 0`, also an even count. The two lit lamps are not neighbours. Press plate 1-2: lamp 1 goes dark and lamp 2 lights up, giving `0 1 1 0 0`. Press plate 2-3 and both go dark. The first press *moved* a lit lamp one step to the right, and then the two lit lamps met.

Take `1 1 1`. Three lit, odd. The trace lists the only four arrangements reachable: `1 1 1`, `1 0 0`, `0 1 0` and `0 0 1`. All have an odd count. The goal `0 0 0` is not among them.

**Swaps.** Take the permutation `3 1 2` and swap neighbours. Call a pair of positions `i < j` *out of order* if the number at `i` is larger than the number at `j`. For `3 1 2` the pairs `(3, 1)` and `(3, 2)` are out of order: two pairs. A swap of two neighbours changes the order of exactly one pair, the two numbers that were swapped. All other pairs keep their order, because for any third number the two swapped numbers stay on the same side of it. So the pair count goes up or down by exactly one, and its parity flips with every swap.

The sorted list has zero out-of-order pairs. So at least 2 swaps are needed, and the number of swaps must be even. Exactly 3 swaps are impossible; exactly 4 are possible (sort, then swap two neighbours and swap them back).

{{trace: ADH-04/swaps.trace.md}}

### The precise version

**Lamps.** The count of lit lamps `L`. Each move toggles two lamps: if both were lit, `L` drops by 2; if both were dark, `L` rises by 2; if one of each, `L` is unchanged. So `L mod 2` never changes. The goal has `L = 0`. If `L` is odd at the start, the answer is NO. If `L` is even and `n >= 2`, the answer is YES by this construction: take the two leftmost lit lamps, at positions `i < j`. Press the plates `(i, i+1)`, `(i+1, i+2)`, ..., `(j-1, j)` in this order. Every press but the last moves the lit lamp one step to the right (it turns the dark lamp next to it on and itself off). The last press turns off both. Repeat with the next two lit lamps. A single lamp (`n = 1`) has no plate at all, so it can only be switched off if it is dark already.

{{code: ADH-04/snippets.cpp region=lamp-parity}}

**Exactly** `K` **swaps.** Let `P` be the number of out-of-order pairs. Each swap changes `P` by exactly 1. So:
- at least `P` swaps are needed (`K >= P`);
- `K - P` must be even (every swap flips the parity of `P`, and `P = 0` at the end);
- if `K >= P` and `K - P` is even, the sort can be done: sort with `P` swaps (always swap a neighbouring pair that is out of order; each swap removes exactly one pair), then waste `K - P` moves in pairs, swapping two neighbours and swapping them back. That needs at least two numbers; with one number no swap exists.

{{code: ADH-04/snippets.cpp region=swap-parity}}

Rules to remember:

1. **List the moves** and the state they act on, before you look for anything.
2. **Guess a quantity** (a count, a sum, a parity, a remainder) and **check it against every move**, including the ones at the edges.
3. **Compare** the start and the goal. If they differ, the answer is NO.
4. **If they agree, build the solution.** An invariant alone never proves YES.
5. **For "exactly** `K`**",** find the minimum, check the parity, and check that waste moves exist.
6. **Test the claim** against a brute-force search on tiny inputs. A wrong invariant is easy to miss and easy to catch.

### Why it works

**In one breath.** If every move leaves a property alone, then a chain of moves leaves it alone, so the start and the goal must share it. And if you can also build the chain whenever they do share it, the property describes the reachable states exactly.

**The full argument for the lamps.** *Necessity:* each move changes `L` by `-2`, `0` or `+2`, so `L mod 2` is the same before and after each move, and so after any number of moves. The goal has `L = 0`, which is even, so an odd start cannot reach it. *Sufficiency* (for `n >= 2` and `L` even): lit lamps come in an even number, so they can be paired off from the left. For a pair at positions `i < j`, all lamps strictly between them are dark. The press at plate `(k, k+1)` for `i <= k < j - 1` has lamp `k` lit and lamp `k+1` dark, so afterwards lamp `k` is dark and lamp `k+1` is lit: the lit lamp has moved. After `j - 1 - i` such presses the lit lamp is at `j - 1`, next to the lamp `j`, and one more press turns both off. Each pair is cleared without touching lamps outside the interval `i..j`, and the pairs do not interfere. So all lamps end dark.

**The full argument for the swaps.** *One pair changes.* Swap the numbers `x` at position `i` and `y` at position `i + 1`. Take any other position `k`, holding a number `z`. If `k < i`, then `z` stands before both swapped numbers. The pairs it forms with them are `(z, x)` and `(z, y)` before the swap, and `(z, y)` and `(z, x)` after it: the same two pairs. The number of them that are out of order is the count of numbers among `x` and `y` that are smaller than `z`, which does not depend on their order. The same holds for `k > i + 1`. Only the pair `(x, y)` itself flips its status. So `P` changes by exactly `+1` (if `x < y` before) or `-1` (if `x > y`). *Lower bound:* the sorted list has `P = 0`, and each swap reduces `P` by at most 1, so at least `P` swaps are needed. *Parity:* after `K` swaps `P` has changed by a sum of `K` terms each `+1` or `-1`, so `P_final = P + (an amount with the parity of K)`; for `P_final = 0` we need `K ≡ P` modulo 2. *Construction:* while some neighbouring pair is out of order, swap it. Each such swap reduces `P` by exactly 1, so it takes exactly `P` swaps to reach 0, and the list is then sorted. The `K - P` leftover moves (an even number) are done as swap and swap-back of the first two elements.

**Check on the tiny examples.** For the lamps, the experiment in the run below counts every arrangement reachable from all-dark, for 2 to 12 lamps: it is exactly half of all arrangements (`2^(n-1)`), equal to the number of arrangements with an even count lit. For `3 1 2`, `P = 2`: `K = 2` and `K = 4` are possible, `K = 3` and `K = 0` are not.

### What it costs

The lamp test counts the lit lamps: `O(n)` time. The swap test counts out-of-order pairs. The double loop costs `O(n²)`, fine for `n = 3000`. For larger `n` the pairs can be counted in `O(n log n)` with a Fenwick tree (see the data structure articles); the *parity* alone could be read from the cycle structure in `O(n)`, but the test `K >= P` needs the exact number.

The run counts the arrangements of `n` lamps that can be reached from the all-dark row by brute force. It compares that count with the number of arrangements the parity rule allows.

{{code: ADH-04/lamps.run.md}}

The two right-hand columns agree on every row. That is evidence, not a proof, but together with the construction above it is a strong check.

The sizes are small: the swap count `P` is at most `n(n-1)/2`, about `4.5 * 10^6` for `n = 3000`, but `K` can be as large as `10^18`, so `K` and `K - P` must be `long long`.

### Example problem E1: switching lamps in pairs

> **Problem.** There are `n` lamps in a row, each lit or dark. In one move you choose two *neighbouring* lamps and flip both. Print YES if all the lamps can be made dark and NO otherwise.
>
> Limits: `1 <= n <= 2 * 10^5`.
>
> Sample input: `5` and `11011`. Sample output: `YES`.

In the sample four lamps are lit. Press plate 1-2 and plate 4-5 and the row is dark. Another input, `3` and `111`, gives `NO`.

**Plan.**
1. **Invariant.** The parity of the number of lit lamps.
2. **Impossible when** the count is odd.
3. **Possible when** the count is even and `n >= 2`, or when `n = 1` and the lamp is dark.

{{code: ADH-04/lamps.teach.cpp region=solve}}

The line for `n = 1` is there to make a corner visible. With one lamp there is no plate at all, so a lit lamp can never be touched. The parity rule happens to give the right answer there too (one dark lamp is zero lit, which is even; one lit lamp is odd), but it is worth seeing why. A brute-force search on one lamp confirms it in a blink.

The program was compared with a slow one that runs a breadth-first search over every reachable arrangement for 1 to 10 lamps. The hand-made inputs include one dark and one lit lamp, `11`, `10`, `111`, `101`, `1111`, `10001`, `100000`, `101010`, `1000001` and `11111111`.

**Cost.** `O(n)` time.

**Contest version.**

{{code: ADH-04/lamps.contest.cpp region=snippet}}

### Example problem E2: exactly K neighbour swaps

> **Problem.** You are given a permutation of `1..n` and a number `K`. In one move you swap two neighbouring numbers. Print YES if you can arrange the numbers in increasing order using exactly `K` moves, and NO otherwise.
>
> Limits: `1 <= n <= 3000`, `0 <= K <= 10^18`.
>
> Sample input: `3 2` and the permutation `3 1 2`. Sample output: `YES`.

In the sample two moves are enough: swap `3 1` and then `3 2`. With `K = 3` the answer would be NO and with `K = 4` it would be YES.

**Plan.**
1. **Count out-of-order pairs** `P`.
2. **Test** `K >= P` and `(K - P)` even.
3. **If** `K > P`, check that `n >= 2` so that a pair of wasted moves exists.

{{code: ADH-04/exactswaps.teach.cpp region=solve}}

The program was compared with a slow one that finds every arrangement reachable in exactly `t` moves, layer by layer, for `t` up to the given `K` on 1 to 6 numbers and `K` up to 13. The hand-made inputs include a single number with `K = 0` and `K = 2`, `1 2` with `K = 0`, `2 1` with `K = 1`, `1 2` with `K = 2`, `2 1` with `K = 3`, `3 2 1` with `K = 3`, `4` and `5`, `1 2 3 4` with `K = 2`, `2 1 4 3` with `K = 7`, `5 4 3 2 1` with `K = 9` and `2 3 1 5 6 4` with `K = 11`.

**Cost.** `O(n²)` time for the pair count.

**Contest version.**

{{code: ADH-04/exactswaps.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the closed room stops helping
> The room of marbles is a good model of "a quantity that cannot change". It misses several things.
>
> | The room says | What to remember |
> |---|---|
> | the total tells us what is impossible | the total tells us only what is *impossible*; it says nothing about what is possible. Equal totals still need a construction |
> | trades can be undone | in the lamp and swap problems every move can be undone, which is why the reachable set is nicely "all states with the right invariant". In one-way processes (a number that only ever grows) the reachable set can be smaller |
> | the invariant is a total | many invariants are not totals: a parity, a remainder, the colour count of a board, the parity of a permutation |
> | the doors are shut | in a real problem check the *edges*: the first and last lamp, a single lamp, an empty list. A move that exists in the middle may not exist there |

### Mistakes and misconceptions

> [!watch] Stopping at the invariant
> Matching parity does not prove YES. For lamps you still need the clearing procedure; for swaps you still need `K >= P`. An invariant gives a necessary condition, and the construction shows that it is sufficient.

> [!watch] Forgetting the lower bound in "exactly K"
> A permutation with `P = 5` cannot be sorted in 3 moves, even though `3` and `5` have the same parity. Always check `K >= P` as well as the parity.

> [!watch] Forgetting that wasted moves need room
> With a single number there is no neighbouring pair to swap, so `K = 2` is impossible even though `K - P = 2` is even. The check `n >= 2` is easy to forget and easy to find with a brute force on `n = 1`.

> [!watch] Comparing with the wrong goal
> The goal here is "all dark", so the count must reach 0. If the task were "all lit", the goal would have `n` lit lamps and the start would need the same parity as `n`. Write down the goal's value of the invariant before you compare.

> [!watch] Claiming an invariant that is not one
> If a single move changes the quantity, the argument collapses. Test the claim on every kind of move, and run a brute force on very small inputs to catch it.

> [!watch] Counting pairs with `int` limits too tight
> `K` is up to `10^18`. Reading it into an `int` silently loses the answer. Use `long long` for `K` and for the difference `K - P`.

> [!watch] Looking at one move only in the easy place
> Pressing the plate between two lit lamps lowers the count by 2, so you write "every move lowers it by 2". Between a lit and a dark lamp the count stays the same, between two dark ones it rises by 2. An invariant must hold for **every** state of the pressed lamps: list all four cases.

### Check yourself

**1. Invariant.** Three marbles are in box A, five in box B. A move takes one marble from box A and puts it into B, or the other way round. Name an invariant and say whether 2 and 5 marbles are reachable.

<details class="answer">
<summary>Show answer</summary>

The total number of marbles, 8, never changes. The state 2 and 5 has total 7, so it is unreachable. The state 4 and 4 has total 8 and is reachable in one move.

</details>

**2. Hand run.** The lamps are `0 1 1 1 0 0`. Is the answer YES? If so, give a list of plates to press.

<details class="answer">
<summary>Show answer</summary>

Three lamps are lit, an odd number, so the answer is NO. No sequence of plates will work.

</details>

**3. Hand run, a yes.** The lamps are `1 0 0 1`. Give the plates to press.

<details class="answer">
<summary>Show answer</summary>

Two lamps are lit, so it is YES. Press plate 1-2 (giving `0 1 0 1`), plate 2-3 (giving `0 0 1 1`) and plate 3-4 (giving `0 0 0 0`).

</details>

**4. Swaps.** The permutation is `2 3 1`. For which `K` is the answer YES?

<details class="answer">
<summary>Show answer</summary>

The out-of-order pairs are `(2, 1)` and `(3, 1)`, so `P = 2`. The answer is YES for every even `K >= 2`: 2, 4, 6, and so on.

</details>

**5. A different invariant.** A chessboard of 64 squares has two opposite corners removed. Can you cover the remaining 62 squares with 31 dominoes, each covering two neighbouring squares?

<details class="answer">
<summary>Show answer</summary>

No. Opposite corners have the same colour, so after removing them there are 30 squares of that colour and 32 of the other. Each domino covers one square of each colour, so 31 dominoes cover 31 of each. The difference between the colour counts is the invariant.

</details>

**6. Spot the bug.** A student answers the swaps problem with "YES when `K >= P` and `K - P` is even". Which input breaks the rule?

<details class="answer">
<summary>Show answer</summary>

One number with `K = 2`. Here `P = 0` and `K - P = 2` is even, so the rule says YES, but a single number has no neighbouring pair to swap, so no move exists at all and the answer is NO. The rule needs the extra test `n >= 2` whenever `K > P`.

</details>

### Variants and extensions

- **Sum modulo** `m`. If every move adds or removes a multiple of `m` from the total, the total modulo `m` is invariant. The Practice pack has a version where the invariant is the remainder when dividing by `K`.
- **Colouring.** Paint the cells of a board with a pattern so that every piece covers a fixed mix of colours. A mismatch in the totals proves that the tiling is impossible. The chessboard with two corners removed is the classic case.
- **Number-theory view.** [[NT-01]] covers parity arguments, colourings and floor division from the number side, with more worked cases.
- **XOR.** If every move replaces two numbers by their XOR or XORs a pair into a third, the XOR of all numbers is invariant. See [[BITS-02]] for the algebra of XOR.
- **Monovariants.** If a quantity can only decrease (and is bounded below by 0), the process must end. A good tool for proofs of termination and for counting the *exact* number of steps; see [[ADH-04.05]].
- **Parity of a permutation.** The parity of the number of swaps needed to sort a permutation is fixed. It equals the parity of `n` minus the number of cycles. This is the reason why no sequence of swaps of any kind (not only neighbours) can sort a permutation in a number of swaps of the wrong parity.

### What to practise next

- Go on to [[ADH-04.03]] to find patterns from small cases.
- Think of the problem where a move adds 1 to two *different* numbers of a list. What is invariant about the sum? What would the goal "all numbers equal" need?
- Use a brute-force search on 4 lamps and list the arrangements that cannot reach all-dark. Check that every one has an odd count.

### Quick recap

- An invariant is a property that no move changes.
- If start and goal differ in the invariant, the goal is unreachable.
- If they agree, you still need a construction to answer YES.
- A swap of neighbours flips the parity of the out-of-order pair count; so "exactly `K` swaps" needs `K >= P` and `K - P` even.
- Waste moves in pairs; this needs something to waste them on.
- Check edge cases (one lamp, one number): a move that exists in the middle may not exist there.
