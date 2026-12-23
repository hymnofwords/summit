---
id: GRD-01.03
title: "Match smallest with smallest"
level: L2
hard: false
prereqs: [GRD-01.02]
cues: ["match smallest with smallest", "two sorted lists", "two pointers", "greedy matching", "one-sided limit", "at least as big", "assign each item to one slot", "maximum number of pairs", "smallest that fits", "skip what is too small", "multiset lower_bound", "do not waste big slots", "pairing two groups", "fits into"]
---

### Two groups, one rule: do not waste the big ones

Here is a common shape. You have two groups of things, and some pairs are allowed. Each thing can be used once. You want as many pairs as possible. In one version, a dog fits a kennel if the kennel is **at least as big** as the dog, and one kennel holds one dog.

Try every assignment ([[SRC-01]]) and the work explodes: with 20 dogs and 20 kennels there are far too many ways. A greedy rule is much cheaper, and it comes from one sentence: **give each dog the smallest kennel that fits it, and handle the smallest dogs first.** This keeps the big kennels free for the big dogs that need them.

The method is short. Sort both lists. Walk through the dogs from small to large with a pointer on the kennels that only moves forward. The whole thing is one pass.

> [!picture]
> **Everyday picture: dogs and kennels.** A kennel owner has dogs of different sizes and kennels of different sizes. A dog can go in any kennel that is at least as big. She wants to house as many dogs as she can. She lines the dogs up from smallest to largest, and the kennels the same way. She takes the smallest dog. Kennels too small for it are put aside for good: if a kennel is too small for the smallest dog, it is too small for every dog. She gives the dog the first kennel that fits. Then the next dog.
>
> | In the kennel yard | In the program |
> |---|---|
> | a dog's size | an entry of `dogs` |
> | a kennel's size | an entry of `kennels` |
> | "fits" | `kennel >= dog` |
> | both rows in size order | both vectors sorted |
> | skipping a kennel that is too small | `++k` in the `while` loop |
> | housing a dog and closing that kennel | `++housed; ++k;` |
> | no kennel left that fits | `break` |

![Five dogs of sizes 12, 18, 20, 30 and 45 in a row, and six kennels of sizes 10, 15, 20, 25, 35 and 50 in a row. Arrows run from each dog to the kennel one place to the right of it: 12 to 15, 18 to 20, 20 to 25, 30 to 35, 45 to 50. The kennel of size 10 is marked too small, skip.](img/kennels.svg)

### The idea in plain words

Sort both lists. Keep one pointer `k` into the kennels. For each dog in increasing order:

1. Move `k` forward while the kennel at `k` is smaller than the dog. Those kennels cannot take this dog, and they cannot take any later dog either, because later dogs are at least as big.
2. If `k` has run off the end, no kennel is left for this dog, and none for any bigger dog. Stop.
3. Otherwise the kennel at `k` is the smallest unused kennel that fits. Put the dog there, count it, and move `k` on so that the kennel is not used twice.

The pointer only moves forward, so each kennel is looked at once. Together with the two sorts, the time is `n log n + m log m` for `n` dogs and `m` kennels.

The key words are **smallest kennel that fits**. The rule does not give the dog the *best* kennel, or the *biggest*. It gives the one that is exactly enough. That is the choice that wastes the least, and it is the heart of the exchange argument below.

### The precise version

{{code: GRD-01/matching.cpp region=kennels}}

Read the loop in three beats. The `while` skips kennels that are smaller than the current dog. The `if` ends the loop when kennels run out. The last two lines house the dog and close the kennel. `housed` is the answer.

Notice what the loop does *not* do: it never looks back at a kennel it skipped, and it never reconsiders a dog that was housed. Greedy has no memory beyond the pointer.

Here is the run on dogs `12 18 20 30 45` and kennels `10 15 20 25 35 50`. The same trace file also contains the next section's pairing tables, which can be ignored for now.

{{trace: GRD-01/matching.trace.md}}

The first table has one row per dog. Dog 12 first meets kennel 10, which is too small, so it is skipped. Then kennel 15 fits and the dog is housed. Dog 18 meets kennel 20 and fits. Dog 20 meets 25. Dog 30 meets 35. Dog 45 meets 50. All five dogs are housed. The program also checked the rule against a search over every assignment on 400 random small cases, and they agreed on all of them.

If the kennels arrive in no order and each is used up, a `multiset` does the same job with a search by value:

{{code: GRD-01/snippets.cpp region=kennels-multiset}}

`lower_bound(dog)` finds the first kennel with size at least `dog`. If there is none, no later dog fits either, so the loop stops. The call `free.erase(it)` removes exactly one kennel. Writing `free.erase(*it)` would remove **every** kennel of that size, a classic slip ([[LNG-17.04]]).

### Example 1 · The kennel yard

Use the lists above. The dogs are `12 18 20 30 45` and the kennels `10 15 20 25 35 50`.

- Dog 12: kennel 10 is too small, skip. Kennel 15 fits. Housed. (1)
- Dog 18: next kennel is 20, and 20 ≥ 18. Housed. (2)
- Dog 20: next kennel is 25. Housed. (3)
- Dog 30: next kennel is 35. Housed. (4)
- Dog 45: next kennel is 50. Housed. (5)

All dogs are housed. Compare with a careless plan: give the biggest kennel to the first dog. Then kennel 50 is spent on dog 12, and dog 45 has no kennel left. The answer drops to four dogs.

### Example 2 · A rule that looks fine and fails

The tempting variant is: "give each dog the **largest** kennel." The dog gets the roomiest home. Try it on dogs `1 9` and kennels `5 9`.

- Smallest dog first, largest kennel: dog 1 takes kennel 9. Dog 9 now has only kennel 5, which does not fit. One dog housed.
- Smallest kennel that fits: dog 1 takes kennel 5. Dog 9 takes kennel 9. Two dogs housed.

The wasteful rule used up the only kennel that could take the big dog. This small case is the kind of counterexample [[GRD-01.07]] teaches you to hunt for. If you ever doubt a greedy matching rule, test it on lists with two or three items.

A second wrong idea is to start from the **large** dogs and give each the *smallest* kennel that fits. That one is also correct. It matches the pairs from the other end, and it gives the same count. What is not correct is mixing the directions: a small dog with a big kennel is the waste to avoid.

### Example 3 · Why the rule is safe

The argument is an **exchange**. Let `d` be the smallest dog and `k` the smallest kennel that fits it. Take any best plan, with the most dogs housed. We show a best plan exists that puts `d` in `k`.

- If `d` is housed in `k` already, we are done.
- If `d` is not housed and `k` is empty, put `d` in `k`. The count goes up, so this case cannot happen in a best plan.
- If `d` is not housed and some dog `e` sits in `k`, move `e` out and put `d` in. The count stays the same.
- If `d` sits in another kennel `k'` and `k` is empty, move `d` to `k`. The count is the same.
- If `d` sits in `k'` and another dog `e` sits in `k`, swap them: `d` goes into `k` and `e` goes into `k'`. Dog `d` fits `k` by the choice of `k`. For `e`, we know `e ≤ k` because `e` fits `k`. We also know `k ≤ k'`, because `k` is the smallest kennel that fits `d`, and `k'` fits `d` too. So `e ≤ k ≤ k'`, and `e` fits `k'`. The count is the same.

So there is a best plan with `d` in `k`. Remove both, and what remains is a smaller instance of the same problem. By repeating the argument, the greedy plan is as good as any plan. The proof is the template of [[GRD-01.06]].

> [!why]
> **Why skipping a kennel is safe.** If a kennel is smaller than the smallest remaining dog, it can never be used: every remaining dog is at least as large. So dropping it loses nothing. Sorting is what makes this true for *all* the remaining dogs at once, and it is why the pointer never has to go back.

### What it costs

| Step | Time | Memory |
|---|---|---|
| sort the dogs | `n log n` | in place |
| sort the kennels | `m log m` | in place |
| the one pass | `n + m` | `O(1)` |
| the multiset version | `(n + m) log m` | `m` |

Use `long long` for sizes up to `10⁹` or larger only if you add them. A plain comparison `kennel >= dog` does not overflow. A count of up to `2 · 10⁵` fits in an `int`.

If both lists are huge, the sorts dominate. If one list is tiny, the multiset version may be simpler to write. If many values are equal, the loop is still fine: equal sizes fit one after another.

### Where the picture breaks

- **Real kennels have no strict order.** Two kennels of the same size are interchangeable, but kennels in life differ by shape and location. The program only sees the size.
- **The picture uses one-sided limits.** "At least as big" is a **one-sided** limit. If a dog also needs a kennel that is not much bigger, the rule changes and needs a new proof. Do not copy the pointer logic without redoing the exchange argument.
- **The yard owner sees all pairs.** The program only needs the sizes, which is why a sort is enough. When the allowed pairs are given as a list, the problem is a different one (matching in a graph).
- **A dog is housed or not.** Some problems give each pair a score. Then a greedy rule by size is not enough.
- **The picture hides ties.** Equal dogs or equal kennels do not matter for the count, but they matter if the output must say *which* dog got which kennel.

### Common mistakes

> [!watch]
> **Not sorting one of the two lists.** Symptom: the answer is too small and changes with the input order. Cause: the pointer logic assumes both lists are in order. Fix: sort both.

> [!watch]
> **Resetting the kennel pointer for each dog.** Symptom: time limit exceeded, or one kennel used twice. Cause: `k` starts again from 0 for each dog. Fix: `k` is declared once, outside the dog loop, and advances after every use.

> [!watch]
> **Forgetting** `++k` **after housing a dog.** Symptom: the answer counts every dog that fits the same kennel. Cause: the kennel is not closed. Fix: advance `k` after each housed dog.

> [!watch]
> **Erasing by value from the multiset.** Symptom: several kennels vanish at once. Cause: `free.erase(size)` removes all copies. Fix: erase through the iterator, `free.erase(it)`.

> [!watch]
> **Using** `>` **instead of** `>=` **for "fits".** Symptom: a dog is refused a kennel of exactly its size. Cause: the rule says *at least as big*, and the test is strict. Fix: skip only while `kennels[k] < dog`.

> [!watch]
> **Giving each dog the biggest kennel.** Symptom: fewer dogs housed on tests with one large dog. Cause: the big kennels are used up by small dogs. Fix: smallest kennel that fits.

> [!watch]
> **Moving on to the next dog when a kennel is too small.** Symptom: dogs `3 5 8`, kennels `2 4 6 9`: nobody is housed. Cause: kennel 2 is too small for the first dog, and the program goes on to larger dogs, with the same kennel. Fix: a kennel that is too small for the smallest waiting dog is useless. Move the **kennel** pointer.

### Check yourself

1. **Q1:** Dogs `3 5 8`, kennels `4 6 9`. How many dogs does the rule house, and which kennel does each get?

<details class="answer">
<summary>Show answer</summary>

The matches are `3 → 4`, `5 → 6` and `8 → 9`. Taking the smallest kennel that fits the current dog leaves the largest kennel available for size 8. All three dogs are housed, so no matching can improve the count.

</details>

2. **Q2:** Dogs `4 4 4`, kennels `4 5`. How many are housed?

<details class="answer">
<summary>Show answer</summary>

Two. The first dog takes kennel 4, the second takes kennel 5, and the third finds no kennel left. Equal sizes fit, because the rule is "at least as big".

</details>

3. **Q3:** Why can the pointer skip a kennel that is too small for the current dog without checking it again?

<details class="answer">
<summary>Show answer</summary>

The dogs come in increasing order. Every later dog is at least as big as the current one, so a kennel too small for this dog is too small for all of them.

</details>

4. **Q4:** What goes wrong if only the dogs are sorted and the kennels stay in input order?

<details class="answer">
<summary>Show answer</summary>

The pointer assumes that once a kennel is skipped, all earlier kennels are too small, and that the next kennel is the smallest that fits. With unsorted kennels the loop can skip a small kennel that would have fit and may pass over a kennel that is the right one. The count can be too small.

</details>

5. **Q5:** In the multiset version, why does the loop `break` when `lower_bound` returns `end()`?

<details class="answer">
<summary>Show answer</summary>

No kennel is big enough for this dog. The dogs come in increasing order, so every later dog is at least as big and also finds nothing. Stopping early is safe.

</details>

6. **Q6:** Dogs `2 3 7`, kennels `3 5 6`. Who is housed?

<details class="answer">
<summary>Answer</summary>

Dog 2 gets kennel 3, and dog 3 gets kennel 5. Kennel 6 is too small for dog 7. So two dogs are housed.

</details>

### Variants and extensions

- **Counting only.** If you only need the number of pairs, the two-pointer loop is all you need.
- **Largest first.** Process dogs from largest, giving each the smallest kennel that fits, using a multiset. This gives the same count.
- **Minimum number of kennels to build.** Sort, then add a new kennel size for each dog that has none. It is the same pass with a counter.
- **Two-sided limits.** If a dog needs a kennel that is not too big as well as not too small, redo the exchange argument. The pointers may still work, but the details change.
- **Many dogs per kennel.** If a kennel holds several small dogs, the problem changes and needs different tools.
- **Matching in general.** When any pair may be allowed or not, you need graph matching, which is much more advanced.

### What to practise next

- **Drill 1:** by hand, dogs `2 7 7 10` and kennels `1 7 8 9 12`. Write the table with one row per dog, as in the trace.
- **Drill 2:** write both versions (pointers and multiset) and compare them on 1,000 random small inputs ([[CON-03.07]]).
- **Drill 3:** change the rule to "give each dog the largest kennel that is not above the dog's size plus 2". Find, by brute force on small inputs, whether the smallest-first idea still works. Write down what you learn.

### Quick recap

- To match two groups with a one-sided "at least as big" rule, sort both and walk with a forward-only pointer.
- Each dog gets the **smallest kennel that fits**. This keeps big kennels for big dogs.
- A kennel too small for the current dog is too small for every later dog, so it is skipped for good.
- The proof is an exchange: any best plan can be changed to use the greedy pair without losing a dog.
- Time is `n log n + m log m` for the sorts and `n + m` for the pass.
- The rule is tied to a one-sided limit. Change the limit and the argument must be redone.
