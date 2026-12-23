---
id: ADH-08.01
title: "Invariants and monovariants"
level: L5
hard: false
prereqs: [GR-03]
cues: ["sum of positions never changes", "can all counters be gathered", "repeat while something is negative", "why does the process stop"]
---

> [!story] Counters that only move in pairs
> Four counters stand on a numbered strip, at cells 1, 2, 6 and 7. One move takes two different counters. One of them steps right and the other steps left, both by one cell. Can you bring all four onto one cell, and how few moves does it take?
>
> You could search. With four counters on seven cells the search is small. With 200,000 counters spread over a billion cells it is hopeless.

This lesson has two tools. An **invariant** is a quantity that no move changes. A **monovariant** is a quantity that moves only one way. The first tells you where a process can end. The second tells you that it ends, and often how soon.

Earlier lessons used invariants mostly to answer NO, as with the lamps in [[ADH-04.02]]. Here the same observation also tells you **where** to build.

### The picture

> [!picture] A sealed room with an hourglass
> Friends sit in a sealed room with coins. They may pass a coin to each other, so the total in the room never changes. On the table stands an hourglass. Sand only falls, so sooner or later it stops.
>
> | In the room | In the process |
> |---|---|
> | total money | an invariant |
> | one friend paying another | one move |
> | everyone holding the same amount | the goal |
> | sand left in the top | a monovariant |
> | the glass running out | the process must stop |
>
> **Where the picture breaks:** friends can pass coins to anyone, but a counter moves only one cell. The total tells you which endings are not ruled out. It does not show that moves exist to reach them.

### The idea in plain words

Add up the cell numbers of all counters. One steps up and one steps down, so the sum never changes. If all `k` counters finish on cell `t`, the sum is `k × t`. So `t` can only be the average, and the average must be a whole number.

That settles **where**. For **how soon**, measure how far the counters are from `t` in total. One move moves two counters, so it can cut that distance by at most 2.

### A tiny example by hand

The counters stand at 1, 2, 6, 7. The sum is 16, so the only meeting cell is 4. The total distance to cell 4 is 3 + 2 + 2 + 3 = 10. At best five moves are needed.

**Predict.** Which two counters would you move first?

{{trace: ADH-08/01.trace.md}}

Every row keeps the sum at 16. Every row cuts the distance by exactly 2. So the five moves cannot be beaten.

![A number strip with counters at cells 1, 2, 6 and 7. Cell 4 is highlighted, and arrows show one counter stepping right and another stepping left.](img/01.svg)

*The two arrows cancel in the sum. That is the whole invariant.*

### The precise version

Let the counters stand at whole numbers $p_1, \dots, p_k$ and let $S = p_1 + \dots + p_k$.

1. If $k$ does not divide $S$, print `-1`.
2. Let $t = S / k$.
3. While some counter is below $t$, move it right and move a counter above $t$ left.

```pseudo
if sum mod k != 0: impossible
target = sum / k
while some counter x is below target:
    pick a counter y above target
    x = x + 1
    y = y - 1
```

The number of moves is the total distance of the counters above $t$ from $t$. In words: count only one side.

### Why it works

> [!why] Four claims, one at a time
> **No other target.** The sum is fixed, so a meeting cell must satisfy $k t = S$.
>
> **A partner always exists.** Distances below $t$ and above $t$ add to the same amount, because $S - kt = 0$. So if someone is below, someone is above.
>
> **It stops.** The total distance to $t$ is a whole number, never negative, and each move lowers it by 2. That is the monovariant.
>
> **It is shortest.** Any move lowers the total distance by at most 2. We lower it by exactly 2 every time.

Notice the shape: a necessary condition, then a method that meets it. You will see it in every lesson of this article.

### What it costs

The count needs one pass, $O(k)$. Printing the moves costs $O(k + M)$, where $M$ is the number of moves. $M$ can be huge when positions are large, so read the statement: if it asks only for the count, never simulate. The sum of 200,000 positions up to $10^9$ is $2 \times 10^{14}$, so use `long long`.

### The code

The first region builds the moves. It keeps one pointer to a counter below the target and one above. Neither pointer ever moves back, because a counter on the target never leaves it.

{{code: ADH-08/gather.hpp region=solve}}

When only the count is wanted, the loop disappears.

{{code: ADH-08/gather.hpp region=count}}

### Example problem E1: flip until nothing is negative

> **Problem.** A grid holds whole numbers, some negative. You may change the sign of every number in one row, or in one column. Find a list of such flips after which every row sum and every column sum is at least zero.

**Natural attempt.** Flip each bad row, then each bad column. A column flip changes numbers inside the rows, so it can spoil a row you already fixed. On the grid with rows `-3 2` and `-1 1`, one pass leaves rows `3 2` and `-1 -1`.

**Keep going.** Repeat while any line is negative. Now you must ask whether this can loop forever.

**The monovariant.** Look at the sum of the whole grid. Flipping a line with sum `s < 0` turns `s` into `-s`. The grid total rises by `-2s`, which is at least 2. The total can never exceed the sum of all absolute values. So the number of flips is bounded and the loop stops. When it stops, no line is negative, which is exactly the goal.

No clever order is needed. That is the gift of a good monovariant: any legal repair will do.

{{code: ADH-08/flip.hpp region=solve}}

One full pass costs $O(nm)$ to add up and at most $O(nm)$ to flip. So there are never more flips than the sum of absolute values. For small grids with small numbers that is comfortable.

This is the pattern of [[ADH-06.04]], where guests changed rooms. There the rising number was a count of edges. Here it is a sum.

### How to find the quantity

Write what one move does to each entry: `+1`, `-1`, a sign change. Then try, in order: the sum; the sum taken mod something; the sum weighted by position; the number of bad pairs; the sum of squares. For a monovariant, try the quantity the move was designed to improve, then a larger quantity that contains it.

### Finding the quantity: three kinds of token

Here is a second invariant, found from scratch. A bag holds red, white and blue tokens. One move removes two tokens of **different** colours and adds one of the third colour. The game ends with one token. Start with 4 red, 3 white and 2 blue. Which colour can survive?

**First attempt: the total.** It drops by 1 on every move. That counts the moves, which is eight, but says nothing about colour.

**Second attempt: one colour.** Red changes by +1 or −1, depending on the move. No good on its own.

**Look at all three together.** Every move changes **every** count by exactly one: two go down, one goes up. So every count flips between odd and even at the same time. Two colours that start with the same parity keep the same parity for ever.

At the end one count is 1 and the other two are 0. The survivor is the colour whose parity differs from the other two. Red and blue start even and white starts odd. So only **white** can survive, however you play.

Notice what happened. No single number was kept. A **relation between numbers** was kept. When one quantity will not stay still, try differences.

The same care works for sums. Six cups stand in a ring holding 3, 1, 4, 1, 5 and 2 beans. One move adds a bean to two neighbouring cups. Can all cups ever hold the same number? Add the cups with alternating signs: 3 − 1 + 4 − 1 + 5 − 2 = 8. A move adds one to a plus cup and one to a minus cup, so 8 never changes. Six equal cups give 0. The answer is never.

| Move changes | Quantity to try |
|---|---|
| +1 here, −1 there | the sum |
| +1 on two neighbours | the alternating sum |
| three counts by one each | parity of differences |
| a value by twice something | parity |
| a value by a multiple of k | the remainder mod k |

### When a quantity goes both ways

Sometimes the obvious measure rises on some moves and falls on others. Do not give up on the idea. Change the measure. Weigh items by how bad they are, or compare two quantities in order: first the number of bad rows, and if tied, something smaller. A pair that improves in dictionary order, with each part a bounded whole number, also has to stop.

### Where the picture breaks

The sealed room lets money flow anywhere. Real moves have rules. Suppose counters could not pass each other, or a cell held only one. The sum would still be fixed, but the meeting might be impossible. An invariant alone never proves YES.

### Mistakes and misconceptions

> [!watch] Aiming at the median
> For 0, 0, 3 the median is 0, but the sum is 3, so the only meeting cell is 1.

> [!watch] Forgetting divisibility
> For 0 and 1 the sum is odd. An unchecked loop visits 0 1, then 1 0, then 1 0 forever after sorting.

> [!watch] Counting both sides
> For 1, 2, 6, 7 the total distance is 10. The answer is 5, because one move serves two counters.

> [!watch] Testing the remainder with "greater than zero"
> In C++, -1 % 2 is -1. A test `sum % k > 0` accepts the counters -1 and 0. Use `!= 0`.

> [!watch] A 32-bit sum
> Two counters at 2,000,000,000 sum to 4,000,000,000. In a 32-bit int that reads -294967296.

> [!watch] Flipping lines whose sum is zero
> With `<= 0` the grid holding a single 0 is flipped forever. The rise must be strict.

> [!watch] Trusting one pass
> The rows `-3 2` and `-1 1` still have a negative row after one pass over rows and then columns.

### Check yourself

**1. Compute.** Counters stand at 0, 4 and 8. How many moves?

<details class="answer">
<summary>Find the only target first</summary>

The sum is 12, so the target is 4. Only the counter at 8 is above it, by 4. So four moves.

</details>

**2. What changes** if both chosen counters may step right?

<details class="answer">
<summary>Ask what the sum does now</summary>

The sum is no longer fixed. A move can change it by 0 or by 2 in either direction, so only its parity is kept.

</details>

**3. True or false:** a process with a monovariant always stops.

<details class="answer">
<summary>Think about halving</summary>

False. A quantity that halves each time falls forever. You need a floor and a smallest step, or finitely many states.

</details>

**4. Find the bug.** A solution flips every negative row once and stops.

<details class="answer">
<summary>Look at the columns</summary>

Columns are never checked, and a later column flip can make a row negative again. The loop must run until a whole pass changes nothing.

</details>

**5. Explain back:** why is the meeting cell forced?

<details class="answer">
<summary>Use one equation</summary>

The sum never changes. At the end it equals k times the meeting cell. So the cell is the starting sum divided by k.

</details>

**6. On a ring** of `n` cells, what is still invariant?

<details class="answer">
<summary>Crossing the join</summary>

The sum modulo n. A step from cell n − 1 to cell 0 lowers the sum by n − 1, which is the same as adding 1 mod n. So k × t must match the sum mod n, and there may be several such t, or none.

</details>

### Change one thing

Allow one counter to step right by 2 while another steps left by 1. The sum now changes by 1 per move, so it forbids nothing. Look again for what is kept, or for a proof that everything is reachable.

**Book shelf.** [[book:ENG:15|Engel, chapter 1 (p. 1)]] opens with invariants and has a long problem set, including counters on a circle. [[book:ZTZ:104|Zeitz, section 3.4 (p. 88)]] covers parity, modular invariants and monovariants. [[book:PAPS:289|Sannemo, sections 15.6 and 15.7 (p. 277)]] shows both as contest tools.

> [!pause] Before moving on
> You can now name a fixed quantity, use it to force the target, and use a second quantity to count moves. Next, instead of watching a process, you will **grow** an answer one size at a time.
