---
id: ALG-03.01
title: "Linear basis over GF(2): insert and test"
level: L6
hard: true
prereqs: [BITS-02.05]
cues: ["can some subset XOR to x", "XOR of any chosen elements", "switches that toggle sets of lamps", "linear basis", "XOR span"]
---

> [!story] Forty thousand switches
> A lighting desk has 40,000 buttons and 30 lamps. Each button flips a fixed set of lamps. Pressing it twice undoes it. A director names a pattern and asks: can we make it, starting from darkness?
>
> A subset of 40,000 buttons is one of 2^40000 choices. No computer will ever try them all.

The first idea is to collect every reachable pattern instead. Start with the dark desk. For each button, add to your collection every pattern you already have with that button pressed. With 30 lamps there are at most 2^30, about a billion, patterns. That is 40,000 × 10^9 steps. It is still hopeless.

Look at what that loop really learns. Most buttons add nothing. Once a pattern is reachable, a button that only repeats a combination of earlier ones leaves the collection unchanged. Only a handful of buttons ever matter. **Can we keep just those, in a tidy form, and throw the rest away?**

We can. With 30 lamps you never need to keep more than 30 numbers.

### The picture: a shelf of lamp switches

[[BITS-02.05]] photographed a shelf of toggle lamps. Here the shelf has one filing drawer for every lamp.

> [!picture] One drawer for each leftmost lamp
> Each drawer is labelled with a lamp number. It may hold one button whose **leftmost** lamp is that number. When a new button arrives, you look at its leftmost lamp. If that drawer is empty, file the button there. If it is full, press the filed button too, which cancels that lamp, and look at the leftmost lamp that remains. If nothing remains, the new button was a copy of work you already have.
>
> | On the desk | In the program |
> |---|---|
> | a lamp | one bit position |
> | a button | one number |
> | pressing two buttons | XOR of the two numbers |
> | the drawer for lamp 4 | `pivot[4]` |
> | all lamps cancelled | the number is already buildable |
> | number of full drawers | the rank |
>
> **Where the picture breaks:** a real desk would let you see the whole set of patterns at a glance. The drawers only promise you can rebuild them. They never list them.

> [!picture] A second view: a recipe cupboard
> A baker writes each flavour as a list of ingredients, where using an ingredient twice cancels it. A new recipe is worth a card only if no mix of old cards gives the same list.
>
> | In the kitchen | In the basis |
> |---|---|
> | a recipe card | a kept number |
> | mixing two cards | XOR |
> | a recipe you can already mix | a rejected number |
> | the smallest set of useful cards | a basis |
>
> **Where the picture breaks:** ingredients in a kitchen do not vanish when doubled. Here they must, because 1 XOR 1 is 0.

### The idea in plain words

Keep a small set of numbers such that XORing some of them can produce exactly what XORing some of the originals could. Give every kept number a different highest bit. To test a number, cancel its bits one at a time with the kept numbers. If it vanishes, it was buildable.

Some words. The **span** of a set of numbers is every value you can get by XORing a subset of them. The empty subset counts, so 0 is always in the span. A set is **independent** when none of its members is in the span of the others. A **basis** of a span is an independent set with that same span. **GF(2)** is the number system with only 0 and 1, where 1 + 1 = 0. A number with its bits is a vector over it, and XOR is vector addition.

### A tiny example by hand

The numbers 22, 9, 31, 20 and 11 arrive in that order. In five bits they are 10110, 01001, 11111, 10100 and 01011.

> [!pause] Predict before you read on
> 22 and 9 go into drawers 4 and 3. What happens to 31?
>
> <details class="answer">
> <summary>Cancel from the top</summary>
>
> Bit 4 is on, so press 22: 11111 XOR 10110 = 01001. Bit 3 is on, so press 9: the result is 00000. So 31 = 22 XOR 9, and it is thrown away.
>
> </details>

### Trace example: five numbers into the drawers

{{trace: ALG-03/01.trace.md}}

![Five drawers for bits 4 to 0. Drawer 4 holds 10110, drawer 3 holds 01001 and drawer 1 holds 00010. Drawers 2 and 0 are empty, so the rank is 3.](img/01.svg)

Three numbers were kept and two were rejected. The span has 8 values: 0, 2, 9, 11, 20, 22, 29 and 31. Every one of the five originals is in that list.

Notice the third kept number. It is 2, not 20. The drawer holds what is **left over** after cancelling, and that left-over need not be one of your inputs.

### The precise method

Keep an array `pivot` of 64 slots, all 0. Slot `b` holds 0 or a number whose highest set bit is `b`.

To **reduce** a number `x`, walk `b` from 63 down to 0. Whenever bit `b` of the current `x` is set, replace `x` with `x XOR pivot[b]`. An empty slot holds 0, so it changes nothing.

To **insert** `x`, reduce it. If the result is 0, do nothing. Otherwise store it in the slot of its highest bit.

To **test** `x`, reduce it and compare with 0.

```pseudo
reduce(x):
    for b from 63 down to 0:
        if bit b of x is set:
            x ← x XOR pivot[b]
    return x
insert(x):
    x ← reduce(x)
    if x ≠ 0: pivot[highest bit of x] ← x
```

### Why it works

> [!why] Cancelling never changes what is reachable
> Each XOR uses a number that is already kept. So the leftover differs from `x` by something in the span. The leftover is 0 exactly when `x` itself is in the span.

**What is being proved.** After inserting a list of numbers, the span of the kept numbers equals the span of the list, and `reduce(x) = 0` exactly when `x` is in that span.

**Step 1: the slot is free.** In `reduce`, we move from high bits to low. XORing with `pivot[b]` only touches bits `b` and below, because `b` is its highest bit. So a bit we have passed never comes back. Suppose the leftover is not 0 and its highest bit is `h`. Then `pivot[h]` was 0 when we passed it. Otherwise we would have cancelled that bit. So storing never overwrites anything.

**Step 2: the span stays right.** Say the leftover is `r = x XOR (some kept numbers)`. Then `x = r XOR (those numbers)`. So keeping `r` lets us build `x`, and `r` was itself built from `x` and old numbers. The span gains exactly what `x` adds. If `r = 0`, then `x` was already in the span and nothing changes. By induction over the list, the span stays equal.

**Step 3: the test is exact.** If `reduce(x) = 0`, then `x` equals the XOR of the numbers used. Now suppose `x` is in the span, so it is the XOR of some kept numbers. Take the largest highest bit among them. Only one kept number has that bit, so `x` has it too. `reduce` cancels it with that same number. What remains is the XOR of the others, and we repeat. It ends at 0.

**Check on the example.** 29 is in the list above. Bit 4: 29 XOR 22 = 11. Bit 3: 11 XOR 9 = 2. Bit 1: 2 XOR 2 = 0. So 29 reduces to 0. Now 13 is not in the list. It reduces to 4 and stays there, because drawer 2 is empty.

Step 3 also shows that the kept numbers are independent. No kept number's highest bit can be produced by the others, since each highest bit is used once.

> [!pause] One quick question
> Can the drawers ever hold two numbers with the same highest bit?
>
> <details class="answer">
> <summary>One slot, one number</summary>
>
> No. There is one slot per bit, and step 1 shows the slot is empty before we write it.
>
> </details>

### What it costs

One insertion visits at most 64 slots, so it is O(B) for B-bit numbers. Inserting `n` numbers costs O(nB). For n = 200,000 and B = 60, that is 1.2 × 10^7 simple steps. The memory is B numbers, whatever `n` is.

That memory figure is the surprising part. A million inputs compress into at most 60 numbers, with no loss for any XOR question.

### The code

{{code: ALG-03/basis.hpp region=solve}}

`std::countl_zero` counts the zeros at the top of a 64-bit word, so `63 - std::countl_zero(x)` is the highest bit. It is only used when `x` is not 0. The type is `std::uint64_t` so that bit 63 is safe to shift and compare.

A compact contest form does the reduction and the insertion in one loop:

{{code: ALG-03/compact.hpp region=compact}}

It stops at the first free slot instead of reducing all the way. The kept number may then still contain lower pivot bits. That is fine for insert and test, and for the rank.

### Example problem E1: can the desk make this pattern?

> A desk has `n` buttons, each a mask of at most 60 lamps. Answer `q` questions of the form: can the pattern `t` be made?

**First try.** Collect the reachable patterns in a set. It grows as 2^rank, which can be 2^60.

**Key observation.** "Can some subset XOR to `t`" is the membership test. So insert every button and reduce every target.

**Cost.** O((n + q) × 60). Read with `uint64_t` or `long long`. The values stay below 2^60.

**A twist: start from a lit pattern.** If the desk starts showing `s` and you want `t`, you need a subset that flips exactly the lamps where they differ. So test `s XOR t`. Nothing else changes.

### Variant: which positions were used?

Sometimes you must name the buttons, not only answer yes. Store next to each kept number a second mask that records which originals went into it. XOR the records together whenever you XOR the numbers. With `n ≤ 64` originals one `uint64_t` record is enough; with more, use `std::bitset`. The rank is at most `B`, so you can also remember only the up to `B` originals that entered a drawer, and record subsets of those.

### Where the picture breaks

The drawers look like a sorted shelf of your buttons. They are not your buttons. The kept number can be a mix, as 2 was in the trace. Also, the drawers depend on arrival order: with the reverse order, the kept numbers are 2, 11 and 20 instead of 2, 9 and 22. The **span** and the **count** of kept numbers do not change. Section [[ALG-03.09]] proves the count part.

### Mistakes and misconceptions

> [!watch] Shifting a plain `int`
> `x & (1 << b)` with `b = 40` is undefined, because `1` is a 32-bit `int`. Write `(x >> b) & 1`, or `1ULL << b`.

> [!watch] Filing by the lowest bit while scanning from the top
> The scan direction and the slot rule must agree. A version that stores by lowest bit but cancels from high to low kept only 2 numbers for `3, 5, 7`. The true rank is 3.

> [!watch] Writing the raw number into its slot
> Storing `x` at its highest bit without reducing lets a later number overwrite it. For `5` then `6` both want slot 2. The result keeps only 6, and reports that 5 cannot be built.

> [!watch] Testing with OR
> "All bits of `t` appear somewhere" is not membership. With the single button 3, the pattern 1 passes `(t | 3) == 3` and still cannot be made.

> [!watch] Taking the basis for a part of the input
> From 6 and 5 the basis keeps 6 and `5 ^ 6 = 3`. The 3 does not occur in the input. If the task asks for the **positions** of the chosen numbers, carry a mask along that says which inputs were mixed.

> [!watch] Forgetting that 0 is always buildable
> The empty subset gives 0. If the problem says "at least one button", then 0 needs a dependent button: there is one when the rank is smaller than `n`.

> [!watch] Using the basis after removals
> A basis supports insertion only. Removing a button can shrink the span in ways the drawers cannot see. Offline methods handle deletions, as in [[DS-14]].

### Check yourself

**1. Compute.** Insert `4, 6, 2` in that order. What is the rank?

<details class="answer">
<summary>Cancel the third one</summary>

2. 4 goes to slot 2. 6 reduces to 2 and goes to slot 1. The last number, 2, reduces to 0.

</details>

**2. Predict.** With the kept numbers 22, 9 and 2, is 15 buildable?

<details class="answer">
<summary>Walk the drawers</summary>

No. 15 is 01111. Bit 3 gives 15 XOR 9 = 6. Bit 2 has an empty drawer, so bit 2 survives and the result is not 0.

</details>

**3. True or false.** `n` numbers of 30 bits can have rank 31.

<details class="answer">
<summary>Count the drawers</summary>

False. There are only 30 highest bits, so at most 30 drawers.

</details>

**4. Find the bug.** `for (int b = 0; b < 64; ++b) if (x >> b & 1) x ^= pivot[b];` with pivots stored by highest bit.

<details class="answer">
<summary>Direction</summary>

XORing with `pivot[b]` changes bits below `b`, which were already passed. The loop must run from high to low.

</details>

**5. Which technique?** "Is there a set of edges whose endpoint parities are all even except two?"

<details class="answer">
<summary>Vectors over two values</summary>

Each edge is a vector with two bits set. Membership in the span answers it. For graphs a DSU is faster, but the linear view is the same.

</details>

**6. What changes if** the numbers have 1,000 bits each?

<details class="answer">
<summary>Same loop, wider words</summary>

Use `std::bitset<1000>` and 1,000 slots. Each insertion costs about 1,000 × 1000/64 word operations.

</details>

**7. Explain it back.** Why does `reduce(x) != 0` prove that `x` is not buildable?

<details class="answer">
<summary>Use step 3</summary>

Every buildable value has a highest bit that some kept number owns. So `reduce` can always cancel the next one. A leftover whose top bit has no owner cannot be buildable.

</details>

### Change one thing

Add the number 1 to the five in the trace. Predict the rank and the number of reachable patterns. The answer: drawer 0 is empty, so 1 moves in. The rank becomes 4 and there are 16 patterns.

### Book shelf for this lesson

[[book:SHP:385|Shoup §13.4–13.5 (from p. 367 printed)]] defines independence, spanning and dimension, and [[book:SHP:388|shows that every spanning family contains a basis]]. The Walsh chapter of Arndt, [[book:ARN:493|(p. 481 printed)]], is about the transforms used later in this article, not about bases.
