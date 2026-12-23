---
id: MTH-04.01
title: "Invariants"
level: L6
hard: true
prereqs: [DS-09]
cues: ["can we turn a into b", "any number of operations", "add the same value to two elements", "find the quantity no move changes", "necessary and sufficient", "alternating sum", "weights that kill every move", "parity of a permutation"]
---

> [!story] The exchange desk
> A game has a row of accounts. One operation picks an account `i` and an amount `d`, then adds `d` to account `i` **and** to account `i + k`. You may repeat it as often as you like, and all balances are kept modulo `m`. You are given the start and the target. Can you get there?
>
> Trying every sequence is hopeless. With 200,000 accounts there are far more states than atoms in a pebble. You need something you can compute from the start and the target alone.

[[MTH-02.07]] taught what an invariant is: a fact that is true at the start and survives every move. [[ADH-08.01]] added the monovariant. Both handed you the invariant, more or less. At 2000 and above the problem never does. This lesson is about two harder questions. **How do you find it?** And **is it enough**: if it matches, can you really reach the target?

### The picture: a trading hall with fixed prices

> [!picture] The closed room, with several currencies
> In the closed room, people traded coins and the total never changed. Now the room trades different goods. Nobody states a price. Your job is to **invent prices** under which every allowed trade is worth exactly nothing. Then the total value of the room cannot change.
>
> | In the hall | In the problem |
> |---|---|
> | a kind of good | a position in the array |
> | how much of it is in the room | the value at that position |
> | an allowed trade | a move, written as a list of changes |
> | a price for each good | a weight `w[i]` |
> | a trade worth nothing | `w · move = 0` |
> | the value of the room | the invariant `Σ w[i] · a[i]` |

**Where the picture breaks.** Real prices are positive. These weights may be negative, or remainders, or zero. A weight of $-1$ means owning the good costs you.

> [!picture] A chain of see-saws
> Picture accounts `0, k, 2k, …` as beads on a string. A move adds the same amount to two neighbouring beads. Colour the beads black and white in turn. Every move adds as much to black as to white, so **black total minus white total** stays put.
>
> | On the string | In the problem |
> |---|---|
> | one string | positions with the same remainder mod `k` |
> | black and white beads | signs `+1` and `-1` |
> | one move | the same `d` on two neighbours |

**Where this picture breaks.** It only suits moves on two neighbours. A move on three beads in a row needs three colours and a different trick.

### The idea in plain words

Write each move as the change it makes. Look for weights that give every change a total of zero. Each such set of weights is an invariant, and the start and target must agree on it. Then prove the other direction by giving moves that reach the target whenever they do agree.

### A tiny example by hand

Take `k = 1`, `m = 10`, start `3 8 1 6 2` and target `5 2 9 1 3`. Fix the cells from left to right. The move at cells 0 and 1 is the only one that can change cell 0, so its amount is forced.

> [!pause] Predict
> Cell 0 holds 3 and must end at 5. What amount does the first move add, and what happens to cell 1?
>
> <details class="answer">
> <summary>Read cell 0</summary>
>
> It adds 2. Cell 1 goes from 8 to 10, which is 0 modulo 10. You had no choice.
>
> </details>

{{trace: MTH-04/01.trace.md}}

After four forced moves, cells 0 to 3 match. Cell 4 is whatever it is. No move is left that touches it without spoiling cell 3. Whether it matches was decided before you started.

### Finding the invariant instead of guessing it

A move adds $d$ to cells $i$ and $i+1$. We want weights with

$$w_i \cdot d + w_{i+1} \cdot d = 0 \quad\text{for every } d.$$

In words: the move must be worth nothing at any size. That forces $w_{i+1} = -w_i$. Start with $w_0 = 1$ and the rest follows: $1, -1, 1, -1, \ldots$ The alternating sum appears on its own. You did not need to be clever. You solved a small equation per move.

![Five cells with weights plus one and minus one alternating, and a move adding d to two neighbours, which changes the weighted sum by zero.](img/01.svg)

This recipe works for any move of the form "add this pattern, shifted anywhere".

| Moves allowed | Equation on weights | Invariant found |
|---|---|---|
| add `d` to two neighbours | `w[i] + w[i+1] = 0` | alternating sum |
| move `d` from a cell to its neighbour | `-w[i] + w[i+1] = 0` | plain total |
| add `+d, -2d, +d` to three neighbours | `w[i] - 2w[i+1] + w[i+2] = 0` | total, and sum of `i·a[i]` |
| add `1` to three neighbours, values mod 3 | `w[i]+w[i+1]+w[i+2] ≡ 0` | weights with period 3 |

The third row has **two** independent answers, `w[i] = 1` and `w[i] = i`. When the equation allows two free starting weights, expect two invariants. Missing one of them gives a wrong YES.

### The precise version

For a fixed gap $k$, positions split into **chains** $r, r+k, r+2k, \ldots$ for $r = 0, \ldots, k-1$. A move never leaves its chain. Along each chain define

$$A_r(a) = a_r - a_{r+k} + a_{r+2k} - \cdots \pmod m.$$

**Claim.** The target $b$ can be reached from $a$ exactly when $A_r(a) = A_r(b)$ for every $r$.

{{code: MTH-04/trade.hpp region=test}}

The sign flips once per step along the chain, not once per array index. That difference matters as soon as $k \ge 2$.

### Why it works

> [!why] Two directions, two different arguments
> "Only if" comes from the move changing nothing. "If" comes from a recipe that fixes one cell at a time and can only be left with one bad cell, which the invariant then forces to be good.

**Only if.** A move adds $d$ to two neighbours of one chain. Their signs are opposite, so $A_r$ changes by $d - d = 0$. Every other chain is untouched. By induction on the number of moves, $A_r$ keeps its starting value.

**If.** Suppose every $A_r$ agrees. Walk $i$ from left to right over all positions with $i + k < n$. Add $d = b_i - a_i$ at $i$ and $i+k$. Cell $i$ now equals its target. Later moves start further right, so they never touch cell $i$ again. When the walk ends, every cell is right except the last cell of each chain. In chain $r$, every other term of $A_r(a) - A_r(b)$ is now zero. The invariant says the whole expression is zero, so the last term is zero too. That finishes the proof.

{{code: MTH-04/trade.hpp region=moves}}

The second function is the proof turned into a program. It prints at most $n - k$ moves. A constructive problem that asks for the operations wants exactly this.

**Check on the tiny example.** The start has $3 - 8 + 1 - 6 + 2 = -8$, which is 2 modulo 10. The target has $5 - 2 + 9 - 1 + 3 = 14$, which is 4. They differ, so the answer is NO, and the last cell in the trace came out as 1 instead of 3. The gap is the same 2.

> [!pause] Recap
> Solve for weights, then show a greedy recipe leaves only as many free cells as there are invariants. Why does that count matter?
>
> <details class="answer">
> <summary>Each invariant pins one leftover cell</summary>
>
> Here each chain had one leftover cell and one invariant. If leftovers outnumber invariants, either an invariant is missing or the answer is sometimes NO for another reason.
>
> </details>

### What it costs

The test visits each cell once, so it is $O(n)$ time and $O(1)$ extra memory. With $m$ up to $10^9$ and values below $m$, the running debt stays below $2 \cdot 10^9$ before the remainder, which needs `long long`. The move list takes $O(n)$ memory.

### Example problem E1: one cell per chain

> Accounts `0 0 0 0`, target `1 1 0 0`, gap `k = 2`, modulus 10. Reachable?

With $k = 2$ the chains are positions $\{0, 2\}$ and $\{1, 3\}$. Chain 0 needs $1 - 0 = 1$ to vanish, and it does not. The answer is NO. With $k = 1$ the single chain gives $1 - 1 + 0 - 0 = 0$, and the answer is YES. The same two arrays, a different gap, a different answer.

### Example problem E2: the sliding tiles

> The numbers 1 to $n$ stand in a row. One move swaps two neighbours, and you must use **exactly** an even number of moves. Which orders can you finish on?

An **inversion** is a pair standing in the wrong order. A neighbour swap changes the order of one pair only, so the number of inversions changes by exactly 1. The parity of (moves made + inversions) never changes. After an even number of moves the inversion count is even. That is the necessary part.

For the other direction, an order with an even number of inversions can be sorted by that many neighbour swaps. Run them backwards from the sorted row. So the reachable orders are exactly the even ones. The same parity rules the sliding-square puzzle, where the empty square's position joins the count.

### Worked example: mod 3 weights

> Lamps have three colours, `0 1 2`. A move adds 1 (mod 3) to three neighbouring lamps. Which quantities survive?

The equation is $w_i + w_{i+1} + w_{i+2} \equiv 0 \pmod 3$. Choose $w_0 = x$ and $w_1 = y$. Then $w_2 = -x - y$, then $w_3 = x$ again. So the weights repeat with period 3, and two numbers were free. That gives two invariants:

- weights $1, 0, 2, 1, 0, 2, \ldots$
- weights $0, 1, 2, 0, 1, 2, \ldots$

A row of $n$ lamps has $n - 2$ moves, and $n - 2$ leftmost cells can be forced. Two cells remain, matching two invariants. The counts agree, so the test is also sufficient.

### Where the picture breaks

The pricing picture finds **linear** invariants: weighted sums. Some invariants are not sums at all. The greatest common divisor survives subtraction moves. The inversion parity above is not a weighted sum of the values. If solving for weights gives nothing, try a product, a gcd, a multiset, or the relative order of certain items.

A second limit: an invariant says nothing when moves are **restricted**, for instance "only while both cells stay non-negative". Then the greedy recipe may break a rule half way, and sufficiency must be argued again.

### Mistakes and misconceptions

> [!watch] Using the total
> The move adds $2d$ to the total, so the total is not an invariant. A test on the total's parity accepts `0 0 → 1 9` modulo 10, whose real answer is NO.

> [!watch] One alternating sum for the whole array
> With $k = 2$, `0 0 0 0 → 1 1 0 0` passes the single alternating sum and fails both chains.

> [!watch] Stopping after "the invariant fits"
> On a circle, the sum fits, and you answer YES. But the invariant only says which targets are excluded. Perhaps a second quantity forbids it as well. For a YES you need a way to get there, step by step.

> [!watch] Negative remainders
> Two debts of -3 and 7 are the same modulo 10. In C++ `(-3) % 10` is -3, so the comparison says "different" and you print NO for a reachable target. Bring every value into the range 0 to `m - 1` first: `((x % m) + m) % m`.

> [!watch] Being content with the first invariant
> You find one quantity that agrees at start and target, and answer YES. In the three-cell problem modulo 3 there is a second one, and it may differ. Invariants only say NO. For YES you must show the moves, or count reachable states on small cases and compare.

> [!watch] Ignoring that values must not become negative
> The recipe "repair from left to right" takes 3 away from a place that holds only 1. The sums agree, but the step is forbidden. Go through the recipe with the smallest values allowed, and change the order of the steps if needed.

> [!watch] Testing the invariant on examples
> The sum of the first and last number stayed equal in three tries, because you never touched the last place. Write down **one general** move with letters, and compute the change. It must be 0 for every place.

### Check yourself

**1. Compute.** Gap 1, modulus 7, start `0 0 0`, target `2 5 3`. Reachable?

<details class="answer">
<summary>One alternating sum</summary>

$2 - 5 + 3 = 0$, so yes.

</details>

**2. Solve.** Moves add $d$ to $a_i$ and subtract $d$ from $a_{i+2}$. What are the invariants?

<details class="answer">
<summary>Equal weights two apart</summary>

$w_{i+2} = w_i$, so the sum of the even positions and the sum of the odd positions, separately.

</details>

**3. True or false.** If there are no restrictions and every move can be undone, "reachable" is symmetric.

<details class="answer">
<summary>Play the moves backwards</summary>

True. The inverse moves in reverse order return you to the start.

</details>

**4. Predict.** $n = 3$, $k = 5$. When is the answer YES?

<details class="answer">
<summary>No move exists</summary>

Only when the arrays are equal. Each chain has one cell, and its alternating sum is the value itself.

</details>

**5. Find the bug.** A solution flips `sign` for every index `i`, inside a loop over one chain with step `k = 2`, using `i % 2 ? -1 : 1`.

<details class="answer">
<summary>All indices in a chain share parity</summary>

With step 2 the sign never changes, so it computes a plain sum.

</details>

**6. Explain.** Why does a neighbour swap change the inversion count by exactly 1?

<details class="answer">
<summary>Only one pair changes order</summary>

Every other pair keeps its left and right members.

</details>

**7. Count.** For moves on three neighbours mod 3 and $n = 6$, how many states can be reached from all zeros?

<details class="answer">
<summary>Free choices</summary>

There are $6 - 2 = 4$ independent moves, so $3^4 = 81$ states out of $3^6 = 729$.

</details>

### Change one thing

Let the modulus vanish and allow any integers, but only **non-negative** amounts $d$. Now a move cannot be undone. The greedy walk still forces each amount, but it must also check that every forced $d$ is at least zero. The invariant test becomes "each forced amount is non-negative, and the last cell of each chain lands exactly".

For the same idea at beginner pace, reread [[MTH-02.07]]. The book treatment with many olympiad variants is [[book:ENG:15|ENG ch.1, from p. 1]]. Next you will pick an object that nothing can beat, in [[MTH-04.02]].
