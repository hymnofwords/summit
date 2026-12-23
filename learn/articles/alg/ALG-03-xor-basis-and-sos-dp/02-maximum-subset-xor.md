---
id: ALG-03.02
title: "Maximum subset XOR"
level: L6
hard: true
prereqs: [ALG-03.01]
cues: ["maximum XOR of a subset", "choose some numbers to maximise XOR", "largest XOR starting from a value", "subset XOR in a range"]
---

> [!story] The strongest combination
> A perfume maker has 50 oils. Each oil toggles some of 60 scent notes, and mixing two oils cancels the notes they share. A mix scores the number whose bits are its notes, with the top note worth most. Which subset scores highest?
>
> There are 2^50, about 10^15, subsets. At a billion per second that is over eleven days.

The first idea is greedy over the oils: add an oil if it raises the score. Try it on the two oils 1 and 3, in that order. Adding 1 raises the score from 0 to 1. Adding 3 then gives 1 XOR 3 = 2, which is higher, so you take it. You end at 2. But taking 3 alone scores 3.

Greedy over the raw numbers fails because an early choice can block a better later one. **What if the numbers were arranged so that each choice controls one bit and no other choice can undo it?**

### The picture: gold before silver

[[BITS-02.04]] ranked medals: one gold beats any pile of silver. The bits are medals, and the drawers from [[ALG-03.01]] are the switches.

> [!picture] One switch per medal
> After tidying, each drawer holds a switch whose most valuable medal is its own. Walk from gold downwards. At each switch ask one question: does pressing it improve my medal haul? A switch cannot change any medal above its own.
>
> | At the podium | In the program |
> |---|---|
> | gold, silver, bronze | bit 59, 58, 57, … |
> | a switch in drawer `b` | `pivot[b]` |
> | pressing it | `best XOR pivot[b]` |
> | "does my table improve?" | is the new value larger? |
> | medals above the switch | untouched, already decided |
>
> **Where the picture breaks:** a medal table counts medals. Here each place is only on or off, never "two golds".

> [!picture] A second view: a row of dimmers locked from the left
> Picture a control panel where dimmer `b` moves light `b` and possibly lights to its right, never to its left. Set the panel from left to right and each light's state is fixed once you pass it.
>
> | On the panel | In the basis |
> |---|---|
> | dimmer `b` | the drawer for bit `b` |
> | light `b` | bit `b` of the answer |
> | "never to its left" | highest bit of `pivot[b]` is `b` |
> | passing a light | a bit becoming final |
>
> **Where the picture breaks:** a real dimmer has many positions. Each drawer is pressed once or not at all.

### The idea in plain words

Build the basis first. Start with your value, usually 0. Walk the drawers from the highest bit down. XOR the drawer's number in whenever that makes the value bigger. Because a drawer never changes bits above its own, an early decision is never spoiled.

> [!pause] Predict before the trace
> With kept numbers 22, 9 and 2 and start value 0, which drawers do you use?
>
> <details class="answer">
> <summary>Watch bit 1</summary>
>
> Use 22, then 9. The last one, 2, would turn 31 into 29, so you skip it.
>
> </details>

### Trace example: greedy from the top

{{trace: ALG-03/02.trace.md}}

![Starting at 5, the greedy takes 10110 to reach 19, then 01001 to reach 26, and refuses 00010.](img/02.svg)

The kept numbers are those of [[ALG-03.01]]. From 0 the answer is 31. From the start value 5 it is 26. The second run shows that the start value is part of the state, not something to add at the end.

### The precise method

1. Insert all numbers into a basis.
2. Set `best ← start`.
3. For `b` from 63 down to 0: if `best XOR pivot[b] > best`, set `best ← best XOR pivot[b]`.

The empty drawers hold 0, so they never change anything. The test `best XOR pivot[b] > best` is true exactly when bit `b` of `best` is 0 and the drawer is full. Both forms are correct.

### Why it works

> [!why] One bit at a time, from the top
> The top differing bit decides which number is larger. Drawer `b` is the only unprocessed switch that can still change bit `b`.

**What is being proved.** The loop returns the largest value of `start XOR s` over all `s` in the span.

**Invariant.** Before drawer `b` is examined, some optimal answer agrees with `best` on every bit above `b`.

**Base case.** Before the first drawer, there are no bits above 63, so the claim is empty.

**Step.** Every value still in play is `best XOR t`, where `t` uses drawers `b` and below. Drawers below `b` cannot touch bit `b`. So bit `b` of the final value is fixed by one choice: use `pivot[b]` or not. If the drawer is empty, bit `b` cannot change and the invariant holds. If it is full, pick the choice that sets bit `b` to 1. An optimum with bit `b` equal to 1 beats any with 0 that agrees above, since 2^b exceeds the sum of all lower bits. So some optimum agrees with our choice.

**End.** After the last drawer, all bits are settled, so `best` is optimal.

**Check.** With start 5 the greedy produced 26. The eight values of 5 XOR span are 5, 7, 12, 14, 17, 19, 24 and 26. The largest is 26.

> [!pause] One quick question
> Why would the greedy fail if two drawers had the same highest bit?
>
> <details class="answer">
> <summary>Two switches for one light</summary>
>
> Then bit `b` could be set in two ways, and the two choices would differ below `b`. The single question per bit would not be enough. The basis removes that case.
>
> </details>

### What it costs

Building the basis is O(nB). The maximum is one more pass of B steps. For many start values, build once and answer each in O(B).

### The code

{{code: ALG-03/max.hpp region=solve}}

The class it uses is the one from the previous lesson:

{{code: ALG-03/basis.hpp region=solve}}

`std::max` of the two candidates is the whole greedy. The loop reads every slot, and empty slots are harmless.

### Example problem E1: minimum too

> A starting number `s` and `n` numbers are given. You may XOR any of them into `s`. Print the largest and the smallest result.

The largest is the greedy above. For the smallest, reduce `s` with the basis. That walks from the top and XORs a drawer whenever its bit is set, which is exactly the greedy for "smaller".

For the kept numbers 22, 9, 2 and `s = 5`: the largest is 26 and the smallest is 5. The value 5 has no bit in a drawer position, so it is already minimal.

**The non-empty twist.** "Smallest XOR of a non-empty subset" differs from "smallest value". If the rank is below `n`, some non-empty subset gives 0. Otherwise the smallest non-zero value of the span is the smallest kept number. For `6, 5`, the smallest non-empty XOR is 3.

### Why the raw greedy fails: a smaller lab

Three wrong programs look plausible. Each dies on a tiny input.

- Always XOR every kept number, without checking. On `3, 1` it prints 2. The answer is 3.
- Greedy over the input numbers instead of the basis. On `1, 3` it prints 2. The answer is 3.
- Walk the drawers from low bits to high. On `3, 1` it prints 2. The answer is 3.

The pattern is the same each time: a decision made before its bit was protected.

### Variant: only the newest numbers

Suppose you have an array and questions "largest subset XOR using positions `l..r`". A basis of the whole prefix `1..r` also uses positions before `l`. On `8, 1` with the question `l = r = 2`, the prefix answers 9. The true answer is 1.

The fix is to prefer **newer** numbers in the drawers. Each drawer remembers the position its number came from. When a new number wants a full drawer and is younger than the resident, they swap. The older one is carried down to lower bits. For a query `[l, r]`, take the basis after position `r` and use only drawers whose position is at least `l`.

{{code: ALG-03/window.hpp region=window}}

The reason it works: for every `l`, the drawers with position at least `l` form a basis of the numbers from `l` onwards. Swapping keeps the newest possible owner in the highest drawers. Each prefix basis costs 64 words plus 64 positions. For 10^5 positions that is about 80 MB, so answer offline by increasing `r` if memory is tight.

On `8, 1, 2, 4` with `l = 2, r = 4`, the answer is 7. The plain prefix basis would say 15.

### Where the picture breaks

The dimmer panel suggests you can fix each light independently. You cannot. Lower lights depend on which higher switches you pressed. The greedy works because you accept that dependence: you never care about a low bit until every higher bit is settled. A question like "as many 1 bits as possible" has no highest-first order, and this greedy does not answer it.

### Mistakes and misconceptions

> [!watch] Greedy over the input order
> Without a basis, the choice on bit `b` can be blocked by earlier choices. The pair `1, 3` gives 2 instead of 3.

> [!watch] Pressing every drawer
> XORing all kept numbers is one particular subset, not the best one. On `3, 1` it returns 2.

> [!watch] Going from the lowest bit upwards
> With the basis 6 (110) and 1 (001) and the start 0, all is well. With 7 (111) and 1 it is not: bit 0 first takes the 1, then the 7 gives 6. From the top you get 7. A higher bit is worth more than all lower ones together, so decide it first.

> [!watch] XORing the start value afterwards
> `start XOR max_xor(basis)` is a different question. With the single number 5 and start 4, it gives 1. The answer is 4.

> [!watch] Signed types for 63-bit values
> Use `std::uint64_t`. Bit 63 in a signed type makes `>` compare the wrong way.

> [!watch] One basis for the prefix as an answer for a range
> The array is `8 1 2`, the question asks for places 2 to 3. The prefix basis contains the 8 and answers 11 instead of 3. Store the position with each vector, keep the newest one, and use only those with a position of at least `l`.

> [!watch] Reading "maximum XOR" as "maximum pair XOR"
> "Choose two numbers" is a trie or bit-greedy problem, as in [[BITS-02.04]]. A basis answers "choose any subset".

### Check yourself

**1. Compute.** Largest subset XOR of `8, 4, 2, 1`.

<details class="answer">
<summary>Independent bits</summary>

15. Each drawer holds one bit and each one helps.

</details>

**2. Compute.** Largest of `5 XOR` subset of `6, 3`.

<details class="answer">
<summary>Two drawers</summary>

6 goes to slot 2 and 3 to slot 1. From 5 = 101: XOR 6 gives 3, which is smaller, so skip. XOR 3 gives 6. The answer is 6.

</details>

**3. Predict.** Does the answer depend on the order of insertion?

<details class="answer">
<summary>Span only</summary>

No. The greedy returns the maximum over the span, and every insertion order spans the same values. The kept numbers may differ.

</details>

**4. Find the bug.** `if (best ^ p) > best` written as `if (best ^ p > best)`.

<details class="answer">
<summary>Precedence</summary>

`>` binds tighter than `^`, so it computes `best ^ (p > best)`. Parenthesise the XOR.

</details>

**5. What changes if** you need the second largest distinct value?

<details class="answer">
<summary>Use the k-th lesson</summary>

Use [[ALG-03.04]]: number all buildable values in order and take the second from the top.

</details>

**6. Which technique?** "Pick some edges of a cycle to toggle colours, maximise the binary number."

<details class="answer">
<summary>Basis greedy</summary>

The cycles are vectors, so build a basis and run the greedy from the current colouring.

</details>

**7. Explain it back.** Why does gold-first work here but not for money in a knapsack?

<details class="answer">
<summary>One bit dominates</summary>

A higher bit outweighs all lower bits together, and each drawer controls its bit alone. A knapsack item's value is not dominated that way.

</details>

### Change one thing

Ask for the largest value of `(start XOR s) AND 24`, that is, only bits 4 and 3 count. Predict: do you still need the whole basis? Yes, the greedy still works from the top, but lower drawers no longer matter for the score. Start from 5 with drawers 22 and 9 and you reach 26, whose score is 24.

### Book shelf for this lesson

[[book:SHP:383|Shoup §13.4 (from p. 365 printed)]] covers independence and bases, which make the "one switch per bit" picture precise. The greedy itself is a standard contest argument and does not appear there.
