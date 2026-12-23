---
id: ALG-03.06
title: "Superset sums"
level: L6
hard: true
prereqs: [ALG-03.05]
cues: ["for every mask, count items containing it", "superset sum", "items that have all required features", "count pairs with AND equal to zero"]
---

> [!story] Who has the skills?
> A festival has 100,000 volunteers. Each lists up to 20 skills as a mask. Each of 100,000 jobs lists the skills it needs. For every job, how many volunteers can do it?
>
> A volunteer fits when their mask **contains** every bit the job needs. That is 10^10 checks if you compare every pair.

The sum over subsets from [[ALG-03.05]] counts items that fit **inside** a mask. Here the question points the other way: count items that **cover** a mask. You could flip every mask and reuse the old code. It is worth learning the direct form, because you will meet both.

### The picture: ticking more boxes

> [!picture] The order form, read upwards
> Each form now wants the total of all forms that tick at least its boxes. Settle one box at a time. A form **without** box `i` adds the number from its twin **with** box `i`.
>
> | On the forms | In the program |
> |---|---|
> | my ticked boxes | the required mask |
> | forms ticking at least those | the supersets |
> | round for box `i` | the outer loop |
> | copying from the more-ticked twin | `f[mask] += f[mask \| bit]` |
> | the form with every box ticked | counts only itself |
>
> **Where the picture breaks:** the form never knows which extra ticks the others have. It only learns the total.

> [!picture] A second view: a mirror
> Flip every box in every form, ticked to unticked. "Contains" becomes "is contained".
>
> | Before the mirror | After the mirror |
> |---|---|
> | mask `x` | complement of `x` |
> | superset of `m` | subset of complement of `m` |
> | superset sum | subset sum |
> | the full mask | the empty mask |
>
> **Where the picture breaks:** a mirror changes only your view. In code, flipping the array means remembering to flip the indices back.

### The idea in plain words

Run the same rounds as the subset sum, with the direction reversed. For each bit, every mask **without** the bit adds the value of the mask **with** it. Afterwards a mask holds the total over all masks that contain it.

> [!pause] Predict
> Which entry never changes during the superset rounds?
>
> <details class="answer">
> <summary>Nothing above it</summary>
>
> The full mask. No mask has more bits, so it only ever keeps its own value.
>
> </details>

### Trace example: five items

{{trace: ALG-03/06.trace.md}}

![For mask 010, submasks are 010 and 000, and supermasks are 010, 011, 110 and 111.](img/06.svg)

The items are 101, 011, 111, 010 and 101. After the rounds, 000 holds 5, because every item covers the empty set. Mask 001 holds 4: items 101, 011, 111 and 101 have bit 0.

### The precise version

$$G[m] = \sum_{s \supseteq m} f[s].$$

In words: `G[m]` adds `f` over every mask that has all the bits of `m`, and possibly more.

```pseudo
G ← f
for i from 0 to n − 1:
    for mask from 0 to 2^n − 1:
        if bit i of mask is not set:
            G[mask] ← G[mask] + G[mask with bit i]
```

Here is what each round achieves. After the round for bit `i`, `G[m]` holds the sum over all masks that contain `m`, where the extra bits may only sit at positions 0 to `i`. After the last round, every position is allowed.

Compare it with the loop for subset sums. Only the test is turned round: here the mask **without** the bit collects from its partner **with** the bit.

### Why it works

> [!why] Same proof, mirrored
> After rounds `0..i`, `G[m]` holds the masks that contain `m` and agree with `m` above bit `i`.

**What is being proved.** After round `i`, `G[m]` is the sum of `f[s]` over `s ⊇ m` that agree with `m` on the bits above `i`.

**Base.** Before any round, only `s = m` fits.

**Step.** If `m` has bit `i`, every superset has it, and nothing changes. If not, the supersets split into those without bit `i`, already counted, and those with it, which are supersets of `m | bit`. That entry has the bit, so this round never writes it.

**Check.** Mask 010 ends at 3: the items 011, 111 and 010 contain bit 1.

> [!pause] One quick question
> Is there a mask whose superset sum is always the number of items?
>
> <details class="answer">
> <summary>The empty mask</summary>
>
> Mask 0. Every item contains it.
>
> </details>

### What it costs

Same as the subset version: n·2^n steps and 2^n memory. After the table is built, each job is one read.

### The code

{{code: ALG-03/super.hpp region=solve}}

For volunteers, count exact masks first and then run the transform:

{{code: ALG-03/super.hpp region=count}}

### Example problem E1: the festival

> `n ≤ 20` skills, `m` volunteers, `q` jobs. For each job, print the number of volunteers whose skills include all of the job's skills.

1. Count how many volunteers have each exact mask.
2. Run `superset_sums`.
3. For each job mask `j`, print `count[j]`.

With `m = q = 10^5` and `n = 20`, that is about 2.1 × 10^7 steps plus 2 × 10^5 reads and writes. The naive method needs 10^10.

### Example problem E2: jobs with exactly one candidate

The count answers "how many", not "who". To name the only candidate, keep the sum of candidate IDs alongside the count. Run the transform on both tables. When the count is 1, the ID sum is the candidate. Any associative combination works the same way.

### Variant: count items disjoint from a mask

An item is disjoint from `x` when it is a **subset** of the complement of `x`. So use subset sums and read at `full ^ x`. In code `full` is `(1 << n) - 1`. Using `~x` gives a huge negative index.

For the five items above, only one is disjoint from 001: the item 010. The superset sum at 001 answers a different question, namely "contains bit 0", and says 4.

### Variant: items that contain any of the bits

"Contains at least one of `want`" is not a superset question. Count the items disjoint from `want` and subtract from the total. For `want = 011`, 5 items meet at least one bit, while only 2 contain both.

### Both directions at once

A problem may need "contains `need` and avoids `ban`". If `need` and `ban` share a bit, the answer is 0. Otherwise the wanted masks are supersets of `need` and subsets of the complement of `ban`. That is a sum over an interval of masks. Inclusion–exclusion on the bits of `ban` gives it: add superset sums of `need | t` with sign by the size of `t`, over every `t` inside `ban`. It costs 2 to the size of `ban` per query.

### Example problem E3: how many items share nothing with each other item

> For each of `m ≤ 200,000` masks of `n ≤ 20` bits, print how many of the masks have no bit in common with it.

Build the exact counts. Run the **subset** sum once. For each item `x`, print `total[full ^ x]`. An item counts itself only when `x = 0`, since a non-zero mask always shares bits with itself.

The same answer comes from the superset table with inclusion–exclusion: items with no bit of `x` are all items, minus those with some bit. It is longer and no faster. Choose the direct version.

A related question asks for one partner instead of a count. Store, for each exact mask, any item with that mask. Spread it with "keep whichever is present" instead of adding. Then `partner[full ^ x]` names a disjoint item, or nothing. The spreading rule is associative, so the same rounds serve.

### Worked example: groups with nothing in common

Given are masks. How many non-empty groups have the AND 0, so that no bit is common to all? Take 01, 10 and 11.

Counting the groups directly is hard. But for a mask `m` it is easy to say in how many groups **everyone** contains `m`: if `G[m]` items contain `m`, there are `2^G[m] − 1` groups. The superset sums are `G[00] = 3`, `G[01] = 2`, `G[10] = 2`, `G[11] = 1`.

Now start with all groups and remove those with a common bit, by inclusion and exclusion:

`(2³ − 1) − (2² − 1) − (2² − 1) + (2¹ − 1) = 7 − 3 − 3 + 1 = 2`.

The two groups are {01, 10} and {01, 10, 11}. ✓

The sign is minus for an odd number of bits in `m`. The cost is one transform plus one pass over all masks. The number of items plays no part any more, so a million items are no problem.

### Worked example: items that keep arriving

If items are added **between** the questions, a new transform for each would take 2^n · n steps. Adding an item to all its submasks costs up to 2^n. And adding it in one place makes the question cost 2^n. Meet in the middle:

Split the bits into an upper and a lower half. Keep a table `cell[top][low]`.

- **Add an item:** for every submask `t` of its upper half, add 1 to `cell[t][its lower half]`.
- **Question for a mask:** take the row `top = its upper half`, and add up the cells for all supersets of its lower half.

With 4 bits, add the item 1011. Its upper half 10 has the submasks 10 and 00, so `cell[10][11]` and `cell[00][11]` rise. Now ask how many items contain 1001. Read row 10, columns 01 and 11: `0 + 1 = 1`. ✓

Each side has done half of the work in advance. For 20 bits both operations cost at most 2^10 = 1024 steps in place of a million. So 200,000 mixed operations need about 200 million simple steps.

### Which direction did I need?

Read the statement for the item, not for the query. "The item has **at least** these bits": superset sums. "The item uses **only** these bits": subset sums. Then test your choice on the empty mask. With superset sums it must see all items, with subset sums only the empty ones.

### Where the picture breaks

The mirror argument says the two sums are the same thing. They are, but the **questions** are not. A subset sum answers "who fits inside my pantry". A superset sum answers "who covers my requirement". Choosing the wrong one gives plausible numbers that are wrong.

### Mistakes and misconceptions

> [!watch] Reusing the subset loop for "covers"
> `if (mask & bit) f[mask] += f[mask ^ bit]` counts items that fit inside `m`. For the five items at mask 001 it says 0, while 4 items cover it.

> [!watch] Using `~x` as an index
> `~5` is -6 for an `int`: all 32 bits are turned round, not only your `n`. `f[-6]` lies outside the array. The complement within `n` bits is `full ^ x` with `full = (1 << n) - 1`.

> [!watch] Counting pairs twice
> Summing `disjoint[a]` over all `a` counts ordered pairs. For items `0, 1, 2` that gives 7, which includes `(0, 0)`. The unordered pairs of different items number 3.

> [!watch] Mixing up "all" and "any"
> "Has all skills in 011" is a superset sum. "Has at least one of them" counts 001 as well. For this, take the total and subtract those who have **none**: the subset sum at the complement 100.

> [!watch] Masks with bits above `n`
> The table has `2^3 = 8` entries, and an item has the mask 9. `f[9]` lies outside the array, and the program may overwrite another variable. Check while reading that each mask is below `2^n`, or choose `n` from the largest mask.

> [!watch] Setting to 1 instead of counting
> If the item `101` occurs twice, `count[x] = 1` keeps one of them, and every sum above it is too small. Write `count[x] += 1`. Test with two equal items.

> [!watch] Running the transform twice
> For the exact values 1, 1 (one bit) the first run gives 2, 1, the second one 3, 1. If a function builds the table at each question, the answers grow from call to call. Build it once, and afterwards only read.

### Check yourself

**1. Compute.** Items 1, 3, 3 with `n = 2`. Find `G`.

<details class="answer">
<summary>Exact then up</summary>

Exact counts 0, 1, 0, 2. `G` is 3, 3, 2, 2: every item has bit 0, and the two 3s have bit 1.

</details>

**2. Predict.** `n = 3`, one item 111. What is `G`?

<details class="answer">
<summary>Covers everything</summary>

All eight entries are 1: `111` contains every mask.

</details>

**3. True or false.** Superset sums of `f` equal subset sums of the reversed array.

<details class="answer">
<summary>Complement indices</summary>

True, once you also reverse the result. Reversing replaces each index `m` by its complement `full ^ m`, and a superset of `m` becomes a subset of the complement.

</details>

**4. Find the bug.** `f[mask | bit] += f[mask]` inside `if (!(mask & bit))`.

<details class="answer">
<summary>Which end receives</summary>

It pushes values upwards, which is the subset sum. The receiver must be the mask without the bit.

</details>

**5. Which technique?** "For each query mask, how many stored masks have AND equal to 0 with it?"

<details class="answer">
<summary>Disjoint via complement</summary>

Subset sums, read at the complement of the query. AND equal to 0 means that the stored mask uses only bits that the query does **not** have.

</details>

**6. What changes if** you want the maximum value over supersets?

<details class="answer">
<summary>Swap plus for max</summary>

The loop is the same with `max` in place of `+`, because repeated values do no harm to a maximum. Masks that do not occur must begin with minus infinity, or a 0 would beat negative values.

</details>

**7. Explain it back.** Why does the full mask never change?

<details class="answer">
<summary>No bit to add</summary>

It already has every bit, so the test `!(mask & bit)` always fails for it.

</details>

### Change one thing

Add another item 000. Which entries change? Only `G[0]`, from 5 to 6. No other mask is covered by the empty item.

### Book shelf for this lesson

[[book:ARN:497|Arndt's reversed arithmetic transform (p. 485 printed)]] is the superset direction, called B⁺.
