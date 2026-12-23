---
id: SRC-04.04
title: "Generating permutations"
level: L2
hard: false
prereqs: [SRC-04.01]
cues: ["generating permutations", "all orderings", "used array", "next_permutation", "swap method", "dictionary order", "factorial growth", "n up to 10", "a rule on each position", "no fixed point", "total displacement", "repeated values", "skip equal neighbours", "choose k of n in order", "permutation as a list of choices"]
---

### Every ordering of a set

A **permutation** of `n` things is one particular order of them. The permutations of `1 2 3` are `123, 132, 213, 231, 312, 321`: six of them. In general there are `n! = n × (n−1) × … × 1`. The number grows very fast:

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| n! | 1 | 2 | 6 | 24 | 120 | 720 | 5,040 | 40,320 | 362,880 | 3,628,800 | 39,916,800 | 479,001,600 |

So generating all permutations is realistic up to about `n = 10` (a few million), possible with care at 11, and out of reach beyond 12. A problem statement with `n ≤ 8` or `n ≤ 10` and an ordering is a strong hint that the expected solution is to try them all ([[CPX-01]]).

There are two standard ways to do it. We build them with the tools of [[SRC-04.01]], and then add a rule that cuts the search when a partial order is already wrong. [[SRC-01.05]] introduced `next_permutation`; here we see how the recursion produces the same list, and why you sometimes need the recursion rather than the library call.

> [!picture]
> **Everyday picture: name cards on a table.** You have `n` name cards in a box and `n` empty slots in a row on a table. You fill the slots from the left. For each slot you pick any card **still in the box** and lay it down. When all slots are filled, you have one seating order. To find the next one, you pick up the last card, put it back in the box, and try another one that is still there. When no other card fits, you pick up the one before it, and so on.
>
> | On the table | In the search |
> |---|---|
> | the slots, left to right | the positions `0, 1, …, n−1` |
> | a card in the box | a value with `used[v] == false` |
> | laying a card down | `used[v] = true; current.push_back(v)` |
> | the box after you take a card | the `used` array with one flag set |
> | all slots filled | a complete permutation |
> | picking a card up | the undo: `used[v] = false; current.pop_back()` |
> | the order you try cards | the order of the loop: smallest first gives dictionary order |

![Three card slots with card 2 laid in the first slot and the box holding cards 1 and 3, with card 2 marked as used.](img/cards.svg)

### The idea in plain words

**Method 1: a** `used` **array.** The state is the partial permutation `current` and the flags `used`. The function loops over every value `v` that is not yet used, lays it down, recurses and picks it up again:

1. If `current` has `n` values, record it and return.
2. For each `v` from `1` to `n`: if `used[v]`, skip it; otherwise mark it, `push_back` it, recurse, `pop_back` it and unmark it.

This is the template of [[SRC-04.01]] with a loop over `n` options and one flag array. Because the loop goes `1, 2, 3, …`, the list comes out in **dictionary order**: `123, 132, 213, 231, 312, 321`.

**Method 2: swapping in place.** Keep the permutation in one array `p`, starting as `1 2 … n`. The function `go(i)` fixes position `i`: for each `j` from `i` to `n−1`, swap `p[i]` and `p[j]`, recurse on `i + 1`, swap back. At the point `i == n` the array `p` is one permutation. There is no `used` array and no `push_back`, and the memory is the array alone. The price: the order is not dictionary order. For `1 2 3` it gives `123, 132, 213, 231, 321, 312`: the last two are swapped compared with the dictionary order.

**Method 3:** `next_permutation`. Start with the sorted array and call `std::next_permutation` in a `do … while` loop. It produces dictionary order and needs no recursion. It is the shortest to write. Use it when you only need to visit all permutations and test each one.

**When the recursion is better.** The library function visits every permutation and nothing else. The recursion lets you **cut off** a branch as soon as the partial permutation breaks a rule, as in [[SRC-04.03]]. For example, counting permutations with no value in its own place (a **fixed point**):

- Position `pos` may not take the value `pos`. Test this **before** laying the card down: `if (v == pos) continue;`. A permutation that would put `v` in place `v` is never built, and neither is anything below it.
- A full scan with `next_permutation` would generate all `n!` permutations and test each at the end.

The counts for `n = 1 … 8` are in this table:

| n | n! | no fixed point | calls | displacement at most n | calls |
|---:|---:|---:|---:|---:|---:|
| 1 | 1 | 0 | 1 | 1 | 2 |
| 2 | 2 | 1 | 3 | 2 | 5 |
| 3 | 6 | 2 | 8 | 3 | 13 |
| 4 | 24 | 9 | 31 | 11 | 45 |
| 5 | 120 | 44 | 147 | 17 | 126 |
| 6 | 720 | 265 | 853 | 70 | 442 |
| 7 | 5,040 | 1,854 | 5,824 | 108 | 1,222 |
| 8 | 40,320 | 14,833 | 45,741 | 483 | 4,080 |

Look at the two right-hand columns. The second rule says the **total displacement** `|p₁ − 1| + |p₂ − 2| + … + |pₙ − n|` is at most `n`. The code keeps a running total and cuts as soon as it passes the limit. For `n = 8` it makes only 4,080 calls. The whole tree of partial permutations has 109,601 nodes, so the saving is about 27 times, and it grows with `n`. The first rule saves much less: it makes 45,741 calls, about 2.4 times fewer than the whole tree, because it forbids only one value at each position, and every node keeps almost all of its children. **A cut-off helps in proportion to how many branches it kills.**

**Repeated values.** If the values are not all different (say `a a b`), generating by position would produce the same string many times. Two standard fixes:

- Sort the values first. At each position, skip a value equal to the one **right before it in the sorted list**, unless that earlier copy is already used higher up. In code the extra test is `if (i > 0 && s[i] == s[i-1] && !used[i-1]) continue;`. For `a a b` this gives 3 permutations (`aab, aba, baa`) instead of 6.
- With `next_permutation`, nothing is needed: it skips repeats by itself, because it moves to the next *different* arrangement in dictionary order.

**Choosing** `k` **of** `n` **in order.** Stop at depth `k` instead of `n`. The count is `n × (n−1) × … × (n−k+1)`. For `n = 10`, `k = 3` that is 720, a small search.

### The precise version

Permutations with a `used` array:

{{code: SRC-04/perms.cpp region=used-array}}

Permutations by swapping in place:

{{code: SRC-04/perms.cpp region=swap-method}}

Two rules that cut the search (no fixed point, and a limit on total displacement):

{{code: SRC-04/perms.cpp region=with-a-rule}}

The library way, with the same dictionary order:

{{code: SRC-04/perms.cpp region=library-order}}

{{trace: SRC-04/perms.trace.md}}

The first table lists the six permutations of `1 2 3` from the used-array search next to the swap method: the two columns agree on the first four and differ in the last two. The second table has `n!` next to the two rule counts, with the calls each rule needs for `n = 1 … 8`. The last line says both rules matched a full scan of all permutations for every `n` from 1 to 8.

### Example 1 · The used-array search for n = 3

Trace the first few steps. The state is `current` with the flags in brackets.

| step | current | action |
|---:|---|---|
| 1 | `` | try 1: lay it down |
| 2 | `1` | try 1 (used), then 2: lay it down |
| 3 | `1 2` | try 1, 2 (used), then 3: lay it down |
| 4 | `1 2 3` | complete: record `123`. Pick up 3 |
| 5 | `1 2` | no more cards: pick up 2 |
| 6 | `1` | try 3: lay it down |
| 7 | `1 3` | try 1 (used), 2: lay it down |
| 8 | `1 3 2` | complete: record `132`. Pick up 2, then 3, then 1 |
| 9 | `` | try 2: lay it down, and so on |

The order of the records is `123, 132, 213, 231, 312, 321`. After each record the search picks up cards until it reaches a slot that still has another unused card to try.

### Example 2 · Why the swap method visits every permutation once

Take `p = 1 2 3` and `i = 0`. The loop over `j = 0, 1, 2` swaps position 0 with each position to its right, so the first position gets 1, then 2, then 3. After each such swap the remaining positions hold the other two values, in some order, and the call for `i = 1` permutes those two values. Then the swap is undone, so `p` is back to `1 2 3` for the next `j`. So each of the three choices for the first value is combined with both orders of the remaining pair: `3 × 2 = 6` permutations, each exactly once. The order of the output differs from dictionary order because the swap leaves the remaining values in a changed order. For example after the swap `j = 1` the array is `2 1 3`, and the next level swaps position 1 with positions 1 and 2, giving `2 1 3` then `2 3 1`; after `j = 2` the array is `3 2 1`, giving `3 2 1` then `3 1 2`. So the last two are `321, 312`.

### Example 3 · A rule that prunes well

Count permutations of `1 … 4` whose total displacement is at most 4. The five levels of the search go like this: position 1 may take any of 1 to 4, but taking 4 costs `|4 − 1| = 3`, leaving a budget of 1. Then position 2 can only afford values within distance 1 of 2 (that is, 1, 2 or 3, minus those used), and so on. Whole branches die as soon as the budget is spent. The search finds 11 permutations and makes 45 calls, where `4! = 24` permutations plus the 24 + 12 + 4 + 1 internal nodes of the full tree would have meant 65 calls. For `n = 8` the same rule needs 4,080 calls in place of 109,601 for the whole tree, and the saving gets larger as `n` grows.

> [!why]
> **Why the** `used` **array search finds each permutation exactly once.** A permutation is the list of the values at positions `1 … n`. The search decides position 1 first, and for each choice it explores every way to arrange the values that are left. Two different lists differ at some first position, and the search goes down a different edge there, so they are produced in different branches. Every list is reached because at each position the loop tries every value that has not been used, which is exactly the set of values that may appear there. So each permutation appears once and only once. The same argument shows that the number of leaves is `n × (n−1) × … × 1`, because the number of choices at depth `d` is `n − d`.

### What it costs

| Part | Cost |
|---|---|
| leaves | `n!` |
| calls | about `e · n!` (the internal nodes of the tree add a constant factor of about 2.7) |
| per call | `O(n)` for the loop over values |
| memory | `O(n)` |
| `n = 8` | about 100,000 calls: instant |
| `n = 10` | about 10^7 calls: about a second if the work per permutation is small |
| `n = 11` | about 10^8: only with a strong cut-off |
| output | printing all `n!` lists is often the real limit |

If each permutation needs an `O(n)` check at the end, multiply: for `n = 10` that is 3.6 × 10^7 steps, which is fine, but for `n = 12` it is already about 5 × 10^9, too slow. The cut-off during the search is the way to push the limit one or two steps further.

### Where the picture breaks

- **Cards are different objects.** If two cards carry the same name, laying either down gives the same arrangement. Without the duplicate rule the search makes the same permutation several times.
- **A card cannot be in two slots, but a value can repeat in a list.** If the problem allows repeats (every position chooses freely), you are generating strings, not permutations, and there is no `used` array: `n^n` leaves instead of `n!`.
- **The table has all the cards in view.** The search looks only at the box of unused values. A rule that depends on the whole list (not only on the last card laid) needs the running total or some other summary kept in the state.
- **Dictionary order is not free.** The swap method is faster by a small constant but gives another order. If the problem wants the smallest or the `k`-th permutation in order, use the `used` array or `next_permutation`.

### Common mistakes

> [!watch]
> **Not unmarking** `used`. Symptom: only the first permutation appears. Cause: the line `used[v] = false` is missing after the recursive call. Fix: write the set and the clear lines as a pair.

> [!watch] Marking before testing
> `used[v] = true;` stands before `if (used[v]) continue;`. Now every value counts as used, and no permutation is found at all. First test, then mark, then call, then unmark.

> [!watch]
> **Forgetting to swap back.** Symptom: in the swap method the output contains repeats and misses some permutations. Cause: the second `swap(p[i], p[j])` is missing. Fix: the swap before the call and the swap after the call come as a pair.

> [!watch]
> **Using** `next_permutation` **on an unsorted start.** Symptom: fewer permutations than `n!`. Cause: the function continues from the current order and stops at the last permutation. Fix: sort the array first.

> [!watch]
> **Repeated values.** Symptom: the same permutation printed several times. Cause: equal values are treated as different cards. Fix: sort, and add the skip test for equal neighbours; or use `next_permutation`, which handles it.

> [!watch]
> **A cut-off that is not checked before laying the card.** Symptom: correct but slow. Cause: the rule is tested on complete permutations only. Fix: test each value as you lay it, and keep the running total in the state.

> [!watch] **Expecting the swap method to give dictionary order.** Symptom: all permutations are there, but the output is judged wrong. Cause: swapping puts the later cards in a different order. For `1 2 3` the method ends with `3 2 1`, `3 1 2`. Fix: if the statement asks for dictionary order, use the version with `used` flags, or `next_permutation` from the sorted start.


### Check yourself

**Can equal choices be skipped everywhere?** Generate distinct permutations of AAB. Suppose you skip every A whose preceding sorted character is also A. Can the recursion finish a word?

<details class="answer">
<summary>Show the reasoning</summary>

No. It can never use the second A. Skip a duplicate only when the previous equal copy is still unused at this choice. Once the first A belongs to the prefix, the other must be available. Trace the leaves AAB, ABA and BAA. A rule that produces two or six leaves has lost or repeated a word.

</details>

1. **Q1:** How many permutations of `1 … 5` are there, and how many of them start with `3`?

<details class="answer">
<summary>Show answer</summary>

`5! = 120` in total, and `4! = 24` start with `3`, because the remaining four values can be arranged in any order.

</details>

2. **Q2:** What order do the permutations come out in from the used-array search that loops `v` from 1 up?

<details class="answer">
<summary>Show answer</summary>

Dictionary order (also called lexicographic order): `123, 132, 213, 231, 312, 321` for `n = 3`.

</details>

3. **Q3:** In the swap method, why must `swap(p[i], p[j])` be repeated after the recursive call?

<details class="answer">
<summary>Show answer</summary>

The call for the next position leaves the rest of the array in some order, and the next `j` assumes the array is as it was before the first swap. The second swap restores it, which is the undo step of this method.

</details>

4. **Q4:** The letters are `a a b`. How many distinct permutations are there, and what does `next_permutation` do about the repeats?

<details class="answer">
<summary>Show answer</summary>

Three: `aab, aba, baa`. `next_permutation` moves to the next different arrangement in dictionary order, so it never repeats a string when the values repeat.

</details>

5. **Q5:** Why did the rule "total displacement at most `n`" cut the search much more than the rule "no fixed point"?

<details class="answer">
<summary>Show answer</summary>

The first rule forbids a single value at each position, so every node keeps almost all of its children and the tree stays large. A displacement budget is used up quickly, so most partial permutations break it early, and the search drops whole subtrees.

</details>

### Variants and extensions

- **The** `k`**-th permutation.** Count how many permutations start with each value (`(n−1)!`) and skip blocks of that size.
- **Permutations with a forbidden pair.** Keep the last value in the state and test the pair before laying a card.
- **Circular arrangements.** Fix one value in place and permute the other `n − 1`.
- **Queens as permutations.** A queens placement is a permutation of columns with a diagonal rule ([[SRC-04.02]]).
- **Assignment problems.** Assigning `n` jobs to `n` workers is a permutation, and a running cost with a cut-off is branch and bound. For larger `n` it becomes dynamic programming over subsets ([[DP-01]]).
- **Next permutation by hand.** The method behind the library call is in [[SRC-01.05]].

### What to practise next

- **Drill 1:** by hand, list all permutations of `1 2 3 4` in dictionary order and find the 10th.
- **Drill 2:** write the swap method and the used-array method and sort the first one's output to compare with the second ([[SRC-01.05]]).
- **Drill 3:** add a rule of your own, for example "no value may sit next to its neighbour value", and count with and without the cut-off ([[CPX-01]]).

### Quick recap

- There are `n!` permutations, and `n ≈ 10` is the practical limit for listing them all.
- A `used` array search lays one unused value per position and gives dictionary order.
- The swap method works in place but gives another order.
- `next_permutation` is the shortest tool when every permutation is only tested at the end.
- Use the recursion when a rule can cut a branch early, and keep the state small enough to update in `O(1)`.
- For repeated values, sort and skip equal neighbours, or use `next_permutation`.
