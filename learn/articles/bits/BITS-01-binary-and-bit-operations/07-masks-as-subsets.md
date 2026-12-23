---
id: BITS-01.07
title: "Masks as subsets"
level: L2
hard: false
prereqs: [BITS-01.06]
cues: ["masks as subsets", "bitmask", "subset as integer", "set as bitmask", "union intersection difference with bits", "all subsets of n items", "2^n subsets", "subset test a & ~b", "conflict mask", "skill mask", "cover all skills", "smallest team", "enumerate subsets", "mask of n ones", "popcount of mask", "dp over masks", "n up to 20"]
---

### A set of items in a single integer

Suppose you have `n` items, numbered `0` to `n − 1`, and you want to talk about **sets** of them: a team, a menu, a group of guests. A set is a choice for each item: "in" or "out". That is one yes-or-no answer per item, which is exactly what one bit stores.

So store a set as an integer, called a **mask**. Bit `i` of the mask is 1 when item `i` is in the set. The empty set is `0`. The set of all `n` items is `2^n − 1`, a row of `n` ones. Every set of items gets a different integer, from `0` up to `2^n − 1`, so the `2^n` possible sets correspond to the `2^n` integers in that range.

This representation is so compact that you can use it as an **array index**, a **map key** and a **loop counter**. It makes set operations single instructions: union, intersection, difference and "is this a subset" each take one step for 32 or 64 items at once. And it turns "try every subset" into a plain loop `for (mask = 0; mask < (1 << n); ++mask)`, which is the simplest way to search a space with `n ≤ 20` items.

From the work in the earlier articles, the whole of this section is a change of point of view. Nothing new is needed: `|`, `&` and `~` from [[BITS-01.03]] and the single-bit edits from [[BITS-01.04]] already are the set operations.

> [!picture]
> **Everyday picture: a paper order form with a tick box for each dish.** A café has eight dishes, numbered 0 to 7. An order form has eight tick boxes in a row. A filled-in form is a set of dishes, and two forms laid on top of each other answer questions: "what did either customer order?" (box ticked on at least one), "what did both order?" (ticked on both), "what did the first order that the second did not?" (ticked on the first only).
>
> | At the café | In the program |
> |---|---|
> | one tick box | one bit |
> | a filled-in form | a mask: the set of dishes |
> | a blank form | the empty set, `0` |
> | every box ticked | the full set, `(1 << n) - 1` |
> | either form ticked | union, `a \| b` |
> | both forms ticked | intersection, `a & b` |
> | first ticked, second not | difference, `a & ~b` |
> | every dish on form A is on form B | subset test, `(a & ~b) == 0` |

![Eight tick boxes for dishes 7 down to 0. Form A has dishes 0, 2, 3 and 6 ticked, which is 77. Form B has dishes 2, 3, 4 and 7 ticked, which is 156. Their union is 221, their intersection is 12, and A without B is 65.](img/forms.svg)

### The idea in plain words

**The dictionary between sets and bits.** Items are numbered from 0. For a mask `s`:

| Set idea | Mask code |
|---|---|
| empty set | `0` |
| all `n` items | `(1 << n) - 1` |
| add item `i` | `s \| (1 << i)` |
| remove item `i` | `s & ~(1 << i)` |
| is item `i` in `s` | `(s >> i) & 1` |
| union of `a` and `b` | `a \| b` |
| intersection | `a & b` |
| items in `a` but not `b` | `a & ~b` |
| everything not in `s` (complement) | `full ^ s` |
| is `a` a subset of `b` | `(a & ~b) == 0`, or `(a \| b) == b` |
| size of the set | `popcount(s)` |
| do `a` and `b` overlap | `(a & b) != 0` |

Each row is one instruction. Complement uses `full ^ s` rather than `~s` because `~s` would also flip the bits above item `n − 1`, which do not belong to the set.

**Enumerating every subset.** The integers `0, 1, 2, …, 2^n − 1` are exactly all the masks, each once. So `for (u32 mask = 0; mask < (1u << n); ++mask)` visits every subset when `0 ≤ n < 32` on this platform. The loop needs room for the exclusive upper bound as well as the masks. Inside the loop you can ask any question about the subset, by testing bits. The cost is `2^n` times the work per mask: for `n = 20`, about a million masks, so even `20` steps per mask is `2·10^7` operations, comfortable. For `n = 25` it is 33 million masks, still possible with a cheap check. For `n = 30` it is a billion, too slow in most settings.

**Conflicts as masks.** Suppose some pairs of items cannot be together (guests who dislike each other). For each item `i`, store `conflict[i]`, the mask of the items it clashes with. A set `mask` is valid if no member clashes with another member: for each `i` in `mask`, `(conflict[i] & mask) == 0`. One AND per member, instead of one comparison per pair.

**Covering with sets.** Suppose each item `i` has a mask `skill[i]` of the skills it brings, and you want to know whether a chosen group of items covers every skill. The skills of the group are the union (OR) of the members' masks, and the group covers everything when that union equals the full skill mask. To avoid re-computing the union for each group from scratch, compute it from a smaller group: the union for `mask` is the union for `mask` with its lowest item removed, OR the skills of that lowest item. In code: `have[mask] = have[mask & (mask - 1)] | skill[ctz(mask)]`. Here `mask & (mask − 1)` removes the lowest set bit (explained in [[BITS-02]]) and `ctz` counts trailing zeros, which gives the position of that lowest bit. Because `mask & (mask − 1) < mask`, it has already been computed when the loop reaches `mask`. This turns the check from `n` steps per mask into `O(1)`, at the price of an array of `2^n` words.

**Size limits.** A 32-bit mask holds up to 32 items, and `unsigned long long` holds up to 64. Beyond 64, use a `std::bitset<N>` or an array of words.

**When is this the right tool?** Reach for masks when `n` is small (up to about 20 to 25 for full enumeration, up to 64 for carrying a set around as a value) and the question involves *combinations* of items: which subsets are valid, what is the best valid subset, what is the union of a chosen group. When `n` is large, other tools are needed.

### The precise version

The set operations, one line each:

{{code: BITS-01/masks.cpp region=set-operations}}

Counting the valid guest lists when some pairs clash, by walking over every mask:

{{code: BITS-01/masks.cpp region=count-valid-lists}}

The smallest team that covers every skill, and in how many ways, building each union from a smaller mask:

{{code: BITS-01/masks.cpp region=smallest-cover}}

{{trace: BITS-01/masks.trace.md}}

The first table builds two order forms of eight dishes and applies union, intersection, difference and complement. The next line counts guest lists for five guests when three pairs clash: 15 of the 32 subsets are valid. The last block lists six people with skills drawn from five, and finds that the smallest team covering all skills has three people, in six different ways. All three routines were compared with `std::set` operations and plain loops on 2,000 random cases.

### Example 1 · Two order forms

Dishes 0 to 7. Form A has dishes 0, 2, 3 and 6 ticked: bits `01001101 = 77`. Form B has dishes 2, 3, 4 and 7: bits `10011100 = 156`.

| Question | Operation | Mask | Dishes |
|---|---|---|---|
| ordered by either | `A \| B` | `11011101 = 221` | 0, 2, 3, 4, 6, 7 |
| ordered by both | `A & B` | `00001100 = 12` | 2, 3 |
| A but not B | `A & ~B` | `01000001 = 65` | 0, 6 |
| not in A | `255 ^ A` | `10110010 = 178` | 1, 4, 5, 7 |

Is `A` a subset of `B`? `A & ~B = 65 ≠ 0`, so no: dishes 0 and 6 are in `A` but not `B`. Is `A & B` a subset of `A`? `(A & B) & ~A = 0`, so yes.

How many dishes did either customer order? `popcount(221) = 6`. How many did both order? `popcount(12) = 2`. Check: `4 + 4 − 2 = 6` ✓. That is the inclusion–exclusion rule `|A ∪ B| = |A| + |B| − |A ∩ B|`, and it appears here as the identity `a | b = a + b − (a & b)` on masks, applied to the counts.

### Example 2 · Valid guest lists

Five guests, 0 to 4. The pairs 0–1, 1–2 and 3–4 do not get on. How many guest lists (including the empty one) contain no clashing pair?

Build the conflict masks: `conflict[0] = {1} = 00010`, `conflict[1] = {0, 2} = 00101`, `conflict[2] = {1} = 00010`, `conflict[3] = {4} = 10000`, `conflict[4] = {3} = 01000`.

Walk over the masks 0 to 31. For each mask, check every member: `mask = 00101` (guests 0 and 2) has `conflict[0] & mask = 00010 & 00101 = 0` and `conflict[2] & mask = 00010 & 00101 = 0`, so it is valid. The mask `00011` (guests 0 and 1) has `conflict[0] & mask = 00010 ≠ 0`, so it is not.

Count by reasoning to double-check. Guests 0, 1, 2 form a path where 1 clashes with 0 and 2: valid choices of the three are `{}`, `{0}`, `{1}`, `{2}`, `{0, 2}`: 5 ways. Guests 3 and 4 clash: `{}`, `{3}`, `{4}`: 3 ways. The two groups are independent, so `5 · 3 = 15` ✓, matching the program.

Remember that with `n = 5` this is trivial, and with `n = 20` the loop does a million masks with up to 20 checks each: `2·10^7` steps. A smarter method may exist for special structures, but the brute-force loop is a correct first version and a good source of expected outputs to test any smarter one against.

### Example 3 · The smallest team that covers every skill

Six people, five skills (0 to 4). The skill masks are:

| person | skills |
|---:|---|
| 0 | {0, 1} |
| 1 | {1, 2} |
| 2 | {2, 3} |
| 3 | {3, 4} |
| 4 | {0, 4} |
| 5 | {2} |

What is the smallest team whose skills together cover all of `{0, 1, 2, 3, 4}`?

Five skills need at least three people (each person has at most two). Look for teams of three with a union of all five. Take persons 0, 2 and 4: `{0, 1} ∪ {2, 3} ∪ {0, 4} = {0, 1, 2, 3, 4}` ✓. Persons 0, 2, 3: `{0, 1} ∪ {2, 3} ∪ {3, 4}` ✓. Persons 1, 3, 4: `{1, 2} ∪ {3, 4} ∪ {0, 4} = {0, 1, 2, 3, 4}` ✓. The program counts six such teams of size 3 and none of size 2.

How does the loop get there? It goes over the 63 non-empty masks in increasing order. For each one it takes the union `have[mask]` from the smaller mask without its lowest person, plus that person's skills. It then checks `have[mask] == 11111`. Among masks that pass, it keeps the smallest `popcount` and counts how many reach it.

The same loop with `n = 20` people and 20 skills handles a million masks with one OR each: about `10^6` steps. That is the sort of task where full enumeration is the intended solution, and the constraint `n ≤ 20` is the hint.

> [!why]
> **Why integers and subsets match up one to one.** A mask is the number whose binary digits are the in-or-out choices. Two different subsets differ in at least one item, so their masks differ in at least one bit, so they are different integers. And every integer below `2^n` has some pattern of `n` bits, which names a subset. So the map is a bijection between subsets of `n` items and the integers `0 … 2^n − 1`. That is why the loop over integers is a complete and non-repeating tour of all subsets, and why `2^n` is the exact count. The set operations follow from the column-by-column rules: a column is 1 in `a | b` when the item is in `a` or in `b`, which is the definition of union.

### What it costs

| Task | Time | Memory |
|---|---|---|
| a set operation on masks | `O(1)` | none extra |
| visit all subsets of `n` items | `O(2^n)` | none extra |
| visit all subsets with an `O(n)` check each | `O(n·2^n)` | none extra |
| table of one value per mask | `O(2^n)` time | `O(2^n)` memory |
| union table by lowest bit | `O(2^n)` | `O(2^n)` words |

An `unsigned` table for `n = 20` has about a million entries and takes 4 megabytes. For `n = 25` it is 32 million entries, 128 megabytes, which may exceed the memory limit even when time is fine.

### Where the picture breaks

- **An order form has a short row.** A mask holds 32 or 64 items. A café with 100 dishes would need several words per form, or a `bitset`.
- **Forms are for sets, not for counts.** A tick box says "ordered" or "not". If a dish can be ordered three times, a bit is not enough, and you need a count per item.
- **Two forms say nothing about order.** A set has no order and no repeats. If order matters, you are looking at permutations, a different search ([[SRC-01.05]]).
- **The form has no hidden dishes.** The complement `~s` flips bits above `n − 1`, which the picture does not have. Use `full ^ s`.
- **Enumeration is only for small menus.** The table has `2^n` rows. The picture of "try every combination of ticks" runs out of steam past about 25 dishes.

### Common mistakes

> [!watch]
> **Using** `~s` **as the complement.** Symptom: extra set bits above item `n − 1`, a wrong popcount, or a wrong equality test. Cause: `~` flips the whole word. Fix: `full ^ s` with `full = (1 << n) - 1`.

> [!watch]
> **The last mask fits but the stopping value does not.** For 32 items the last mask is `2^32 − 1`. A 32-bit unsigned counter wraps to zero after it. Use a 64-bit counter and `1ULL << n` for `0 ≤ n < 64`. Shifting a 64-bit value by 64 is undefined.

> [!watch]
> **Testing subset with** `a & b == a`. Symptom: always false or always true. Cause: `==` binds tighter than `&`. Fix: `(a & b) == a`, or `(a & ~b) == 0`.

> [!watch]
> **Looping** `mask <= (1 << n)`. Symptom: one extra iteration, or an out-of-range index into a table of size `2^n`. Cause: the last mask is `2^n − 1`. Fix: `mask < (1 << n)`.

> [!watch]
> **Forgetting that mask 0 is a subset.** Symptom: counts that are off by one, or a "smallest team" of size 0. Cause: the empty set is always in the loop. Fix: decide whether the empty set is allowed, and start the loop at 1 or exclude it explicitly.

> [!watch]
> **Choosing masks when** `n` **is too big.** Symptom: time limit exceeded or memory limit exceeded. Cause: `2^n` grows fast. Fix: check the limit first, and for `n` around 40, split the items into two halves ([[SRC-09]]).

> [!watch] **Removing an item with xor without testing.** Symptom: an item appears in the set although it was to be removed. Cause: `s ^ (1 << i)` toggles. If item `i` was not in the set, it is now. Fix: `s & ~(1 << i)` for "remove in any case". Use xor only when you know that the item is inside.


### Check yourself

1. **Q1:** The set `{1, 3, 4}` of items numbered from 0. What is its mask?

<details class="answer">
<summary>Show answer</summary>

`2 + 8 + 16 = 26 = 11010`. Bits 1, 3 and 4 are on.

</details>

2. **Q2:** With `a = 10110` and `b = 00111`, find `a | b`, `a & b` and `a & ~b`.

<details class="answer">
<summary>Show answer</summary>

Union `10111`, intersection `00110`, difference `10000`. Items: `a = {1, 2, 4}`, `b = {0, 1, 2}`, so the union is `{0, 1, 2, 4}`, the common items are `{1, 2}`, and `a` without `b` is `{4}`.

</details>

3. **Q3:** How many subsets does a set of 12 items have, and how many have exactly 3 items?

<details class="answer">
<summary>Show answer</summary>

`2^12 = 4096` subsets. The number with exactly 3 items is `C(12, 3) = 220`, the number of masks with popcount 3 ([[CMB-01]]).

</details>

4. **Q4:** The mask `a = 0101` and the mask `b = 1101`. Is `a` a subset of `b`?

<details class="answer">
<summary>Show answer</summary>

`a & ~b = 0101 & 0010 = 0000`, so yes. Every item of `a` is in `b`.

</details>

5. **Q5:** For `n = 24` items, how many masks, and about how much memory for a table with a 4-byte entry per mask?

<details class="answer">
<summary>Show answer</summary>

There are `2^24 = 16,777,216` masks. Four bytes per mask gives `67,108,864` bytes, exactly 64 MiB. A 64 MiB limit leaves no room for other data. Time depends on the work per mask. Testing all 24 positions for each mask takes `402,653,184` tests.

</details>

6. **Q6:** For `s = 10110`, which mask is `s & (s - 1)`, and which item has left the set?

<details class="answer">
<summary>Answer</summary>

`10110 & 10101 = 10100`. The lowest item has left, here item 1. Repeating this until 0 is left visits each item once.

</details>

### Variants and extensions

- **Submasks of a mask.** Visiting only the subsets of a given set `m`, with the loop `for (s = m; s > 0; s = (s − 1) & m)`, costs `3^n` in total over all `m` ([[BITS-02.06]]).
- **DP over masks.** A table indexed by the set of items already used, with transitions that add one item: the "travelling salesman by bitmask" family, met much later in the ladder.
- **Meet in the middle.** For `n` up to about 40, enumerate the subsets of each half and combine ([[SRC-09]]).
- **Brute force over subsets.** The general technique of trying every subset, with and without recursion ([[SRC-01.04]]).
- **Bitset as a big mask.** `std::bitset<N>` offers the same operators for `N` beyond 64.
- **Graph neighbours as masks.** For a graph on at most 64 vertices, the neighbours of a vertex fit in one word, and a clique or independent-set check becomes a few ANDs.

### What to practise next

- **Drill 1:** by hand, list all 8 masks for three items, with the items each includes.
- **Drill 2:** write the six set operations, and test them against `std::set` and `set_union` on 1,000 random pairs ([[CON-03.07]]).
- **Drill 3:** write `smallestCover`, and test it against a version that tries every subset with a plain inner loop.

### Quick recap

- A set of up to 64 items is one integer: bit `i` is 1 when item `i` is in.
- `|` is union, `&` is intersection, `a & ~b` is difference, `full ^ s` is complement, `(a & ~b) == 0` is "subset".
- All subsets of `n` items are the integers `0 … 2^n − 1`, so a loop visits every one.
- Conflict masks check a group in one AND per member; a union table built from the mask without its lowest bit checks covers in `O(1)`.
- Full enumeration is practical up to `n` about 20 to 25, and memory for a table is `2^n` entries.
- Use `1ULL << n` for wide masks, and `full ^ s` rather than `~s` for complements.
