---
id: DS-19.02
title: "Segment tree beats, and persistence"
level: L8
hard: true
prereqs: [DS-19.01]
cues: ["beats", "persistence", "range modulo with range sum", "potential function break condition", "versions and amortised bounds", "walk two versions by a budget"]
---

> [!story] The ration office
> A depot holds 100,000 crates of loose items. An order says "in crates `l` to `r`, pack everything into boxes of `m`". Each crate keeps only the leftover, `x % m`. A clerk may also refill one crate, and you must report range totals.
>
> No memo can do this. The leftovers of a whole shelf depend on every number on it.

[[DS-17.01]] gave you **segment tree beats**: tag a node when its new sum is exact, otherwise go down. [[DS-13]] and [[DS-17.06]] gave you **persistence**: keep old versions by copying only what changes. This lesson does two things. It builds a new beats rule and proves its cost. Then it shows where persistence helps, and where it breaks a beats proof.

### The first attempt

Try to tag the node. Its sum is 49 and its items are 30, 7 and 12. Under `% 10` they become 0, 7 and 2, total 9. A node with 29, 11 and 9 also sums to 49, but becomes 19. No small summary separates these cases.

So the update must visit items. The question is which items it can skip.

### The break rule

`x % m` changes `x` only when `x ≥ m`. So keep the **largest** value in each node. If the largest is below `m`, nothing below changes. Stop there.

This is a **break condition** with no tag condition at all. Every node that is not skipped is opened until a leaf.

{{code: DS-19/modtree.hpp region=mod}}

That looks like brute force with a guard. The guard is enough, and the reason is a halving.

### The picture: shrinking balloons

> [!picture] Every prick halves
> A room holds balloons. Each prick makes one balloon at most half its size. A balloon of size 1,000,000 can only be pricked about 20 times before nothing is left.
>
> | In the room | In the tree |
> |---|---|
> | a balloon | one array value |
> | a prick | a `% m` that really changes it |
> | "at most half" | `x % m < x / 2` when `m ≤ x` |
> | about 20 pricks | about log₂ of the value |
> | a refill | point assignment |

**Where the picture breaks.** A balloon cannot be refilled for free. A point assignment gives a value a new budget of pricks, and that cost must be charged to the assignment.

> [!why] The halving
> Take `1 ≤ m ≤ x`. If `m ≤ x/2`, the leftover is below `m`, so at most `x/2`. If `m > x/2`, then `m` fits once and the leftover is `x − m`, which is below `x/2`. Either way the value at least halves.

> [!pause] First sub-idea
> A leaf holds 100 and receives `% 7`, then `% 7` again. How many times does the program enter the leaf?
>
> <details class="answer">
> <summary>The second time the guard holds</summary>
>
> Once. After the first step the value is 2. Its largest value is below 7, so the second order stops above the leaf.
>
> </details>

### Counting the visits

Give each value `x > 0` a **budget** of `⌊log₂ x⌋ + 1` coins. A value of 30 holds 5 coins. A value of 0 holds none. Each changing `%` costs one coin.

**Claim.** Over `q` operations on values at most `V`, the total number of node visits is `O((n + q) · log n · log V)`.

**Proof.** Nodes that stick out of the range lie on the two border paths, `O(log n)` per operation. A node fully inside the range is entered only if its largest value is at least `m`. So some leaf under it changes. Charge the node to one changing leaf. A changing leaf has at most `log n` ancestors, so it is charged at most `O(log n)` times per coin it spends. Coins appear only at the start, at most `n·(log V + 1)` in total, and at each assignment, at most `log V + 1`. They never go below zero. So the whole sequence costs `O((n + q) log V log n)`.

This is an **amortised** bound. One order may visit every crate.

The word for the total number of coins is the **potential**. A beats proof is always this shape: pick a number that each expensive visit lowers, and count how much the other operations can raise it.

> [!pause] Second sub-idea
> A leaf holds 1,000,000. Every change by `% m` at least halves it. About how many changing orders can that leaf ever see?
>
> <details class="answer">
> <summary>Count the halvings</summary>
>
> About 20, since 2^20 is just over a million. After that the value is 0.
>
> </details>

### A second picture: a toll with a bank

> [!picture] A prepaid toll card
> Every crate is bought with a card holding some rides. A changing order spends one ride. Refilling a crate buys a new card. The office never pays more rides than were sold.
>
> | At the depot | In the analysis |
> |---|---|
> | rides on a card | coins of one value |
> | a changing order | one coin spent |
> | refilling | new coins, paid by the refill |
> | total rides sold | the bound on all work |

**Where the picture breaks.** Cards belong to one crate on one timeline. If the past can be replayed, the same ride gets spent again. That is exactly what persistence does.

### A worked example by hand

Start with 30 7 12 5. Apply `% 10`, then `% 10` again, then `% 6`.

{{trace: DS-19/02.trace.md}}

The second order enters no node at all, because the largest value, 7, is below 10. The third order enters only the paths to values that reach 6.

### Persistence breaks the bank

![A slow operation is free the second time on one history, and slow again on every branch.](img/02.svg)

Make the tree persistent with path copying ([[DS-13.01]]). The copies work. The proof does not. A version you kept still has its full budget of coins. Branch from it and apply the same slow order again, and you pay again.

I measured it on 131,072 values, all at least 131,072, with `% 131072`. The first order entered 262,143 nodes. Repeating it on the same history entered none. Applying it 100 times to the kept old version entered 26,214,300 nodes, the full cost every time.

The rule to remember: **an amortised bound belongs to one line of history**. The same warning covers splay trees ([[DS-18.01]]) and many beats rules. Under persistence you want a worst-case bound, as the lazy segment tree has.

> [!hard] Slow down here
> Nothing in the code tells you this. The persistent beats tree passes every small test and times out on the judge. Ask the question before you write: can a query start from any old version?

### Where persistence is the answer

Persistence is strong when every version is built once and read many times. The classic picture is one version per prefix ([[DS-13.02]]). Subtracting two versions gives the tree of any range.

Extend it. A shelf holds priced items. A customer has money `M` and asks: from shelf positions `l` to `r`, how many items can I buy, cheapest first?

Keep a count **and** a sum of prices in each node. Walk the two versions down together. If the cheap half of the range costs no more than your money, buy all of it and go right. Otherwise go left.

{{code: DS-19/budget.hpp region=ask}}

At a leaf, several items share one price. Buy as many as the money and the stock allow. The walk is `O(log V)`, where `V` is the number of distinct prices. Building costs `O(n log V)` time and nodes.

Building copies one path per item. The copy is taken **before** the node array grows, because growing can move the memory.

{{code: DS-19/budget.hpp region=insert}}

### Example problem E1: the stallholder's budget

**Statement.** A market stall lists 10^5 prices in shelf order. Each of 10^5 questions gives a stretch of shelves and an amount of money. Report the most items the money can buy from that stretch.

**First thought.** Sort the stretch and add prices one at a time. That is 10^10 steps.

**Key observation.** Buying the most items means buying the cheapest ones. The answer is a walk over values, sorted by price. A tree of counts and sums for the stretch answers it, and two prefix versions give that tree.

**Solution.** `Budget` sorts the distinct prices once. It makes one version per prefix. Each question walks versions `l` and `r+1`.

**Check on a tiny case.** Prices 2 2 9, money 6, whole shelf. The cheap half is the two 2s, total 4. Buy them. Then 2 money is left, and one 9 costs too much. The answer is 2.

### A second example: how much to the last coin

Ask instead for the total price of the items bought. Add the sums you take during the walk, and the price times the number bought at the leaf. No new field is needed.

### A third example: the other beats rules

- **Range square root** uses the same shape. A value above 1 falls fast, so break when the largest is at most 1.
- **Range division** by `d ≥ 2` breaks when the largest is 0. Each real division at least halves.
- **Divisor steps**, replacing `x` by its number of divisors, fall so fast that a few rounds reach 1 or 2.

In each case, write the break condition, then name the coin.

### Where the picture breaks

- **Balloons refill.** Assignment restores the budget. With range assignment, a whole block gets new coins. You then need equal-block tags, or the bound fails.
- **Halving needs a positive change.** A rule like `x → x − 1` removes one unit per visit. The potential becomes `V`, which can be 10^9.
- **The potential is per timeline.** Versions share nodes, not coins.

### Mistakes and misconceptions

> [!watch] Keeping the left maximum only
> Values 3 9, apply `% 5`, then sum. The answer is 7. With `top[k] = top[2*k]` the root believes the largest is 3 and prints 12.

> [!watch] Breaking when the largest equals m
> One value 5, apply `% 5`. The answer is 0. The test `top <= m` skips it and prints 5.

> [!watch] Applying the modulus to a node sum
> Values 5 5, apply `% 3`, sum. The answer is 4. Taking `% 3` of the sum 10 gives 1.

> [!watch] Forgetting to pull after assignment
> Values 1 1, set the first to 9. The sum is 10. Without pull it still reads 2.

> [!watch] Writing into the old version
> Prices 5 5 5, ask about the first item with 100 money. The answer is 1. Updating nodes in place lets later items leak back, and it prints 3.

> [!watch] Forgetting the items of the cheap half
> Prices 2 2 9, money 6. The answer is 2. Subtracting the money but not adding the count prints 0.

> [!watch] Ignoring stock at the leaf
> One item of price 4, money 20. The answer is 1. Dividing money by price alone prints 5.

### Check yourself

**1. Compute.** A value 45 receives `% 7`, then `% 3`. What are the values?

<details class="answer">
<summary>At least halving each time</summary>

3, then 0: `45 = 6·7 + 3`, and 3 is divisible by 3.

</details>

**2. True or false, with a reason.** Every `%` order costs `O(log n)`.

<details class="answer">
<summary>Amortised only</summary>

False. One order can visit every leaf. The sum over a sequence is bounded.

</details>

**3. What changes if** every operation also allows range assignment?

<details class="answer">
<summary>New coins for many values</summary>

Assignment to a block can restore budgets everywhere in it. Keep a tag saying the block is all equal, and apply `%` to it at once.

</details>

**4. Which technique?** Queries go to old versions and the update is a range add.

<details class="answer">
<summary>Worst case only</summary>

A persistent lazy tree with permanent tags ([[DS-17.06]]). Its bound is worst case per operation, so branching is safe.

</details>

**5. Find the bug.** A solver builds the persistent tree and, in `insert`, takes a reference to `t[old]`, then pushes a new node.

<details class="answer">
<summary>Memory can move</summary>

`push_back` may move the array, so the reference dangles. Copy the node first.

</details>

**6. Predict.** In the walk, `cheap` equals the money exactly. Does it matter whether the test is `<` or `<=`?

<details class="answer">
<summary>Same count</summary>

No. Both buy the same items, because the left half holds exactly what you can afford. Keep `<=` for a clear reading.

</details>

**7. Explain it back.** Why does persistence break an amortised bound?

<details class="answer">
<summary>Coins return</summary>

The bound pays expensive steps with work saved for later. Going back to an old version brings the unpaid state back.

</details>

### Change one thing

Replace `% m` with "divide by 2 and round up". The value 1 then stays 1. The break condition becomes "largest ≤ 1", and each real step still at least shrinks values above 1.

### Variants and extensions

- **Beats with add and cap.** The stronger rule of [[DS-17.01]] handles chmin with sums.
- **Historic values.** Keeping "the largest value this cell ever had" needs tags that remember their own maximum. It is rarer in contests.
- **Persistence with undo only.** If versions form a stack, rollback ([[DS-13.04]]) is cheaper than copies. It still breaks amortised bounds.

### Book shelf for this lesson

| Book | Where | What to read |
|---|---|---|
| CLRS | [[book:CLRS:633\|§17.1]] | Counting by subtree size, which the version walk copies |

No book in the shelf covers beats. The rules above are proved here and checked against a brute force.
