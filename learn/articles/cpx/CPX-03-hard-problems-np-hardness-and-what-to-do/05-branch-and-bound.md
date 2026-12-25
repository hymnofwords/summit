---
id: CPX-03.05
title: "Branch and bound"
level: L5
hard: false
prereqs: [CPX-03.04]
cues: ["branch and bound", "prune the search tree", "upper bound", "backtracking with pruning", "knapsack with large weights", "cut hopeless branches"]
---

> [!story] The house hunter
> A buyer is looking for the best house within budget and has already found a good one. An agent offers to show another street, where even the best possible house would score lower. The buyer says no.
>
> Whole streets are skipped without a single visit, because a quick optimistic estimate already proves they cannot win.

**Branch and bound** is backtracking with that refusal built in.

### The picture: a tree with a gatekeeper

> [!picture] An optimist at every fork
> The search splits into "take this item" and "leave it". At each fork an optimist states the most that could still be reached from here. If even the optimist cannot beat the best answer found so far, the whole subtree is cut.
>
> | In the search | Name |
> |---|---|
> | the two choices at a fork | branching |
> | the optimist's figure | an upper bound |
> | the best complete answer so far | the incumbent |
> | cutting a subtree | pruning |
> | trying promising choices first | move ordering |

![A branch whose optimistic bound 16 cannot beat 17 is cut.](img/bound.svg)

### The idea in plain words

**The knapsack with huge weights.** Choose items of weight and value within a capacity. A table over weights is impossible when weights reach `10^9`.

**The optimist's figure** pretends items can be cut: fill the room with the best value per unit of weight first, taking a fraction of the next item. No real packing can beat that.

**Order matters.** Sorting by value per weight finds a good answer early, and a good answer early cuts more.

### A tiny example by hand

Capacity 10. Items: A `(5, 10)`, B `(4, 7)`, C `(6, 9)`, D `(3, 4)`, as (weight, value).

> [!pause] Before the table: predict
> What can the optimist promise at the start?

{{trace: CPX-03/bnb.trace.md}}

Taking A and B leaves room 1, and one sixth of C adds `1.5`: the optimist promises `18.5`. The real answer found is `17` with A and B. The branch that skips A has an optimist figure of `16`, which cannot beat 17, so none of it is explored.

### The precise version

Search item by item in sorted order. At each node record the value, then stop if no items remain or the bound does not exceed the best. Otherwise try **take** (if it fits) and then **skip**.

{{code: CPX-03/bnb.teach.cpp region=solve}}

Points to note.

1. **The bound must never be too low.** A bound that underestimates cuts real answers.
2. **A tight bound** cuts more but costs more to compute.
3. **Compare ratios without division:** `a.v * b.w > b.v * a.w`.
4. **The worst case is still exponential.** Pruning helps on typical inputs; it promises nothing.

### Why it works

**In one breath.** A subtree is skipped only when an upper bound on everything inside it is no better than an answer we already hold.

**Proof that the fraction bound is an upper bound.** Fix the items still undecided and the room left. The best **fractional** packing, where any part of an item may be taken, is at least as good as the best whole packing, because whole packings are special fractional ones. The greedy by ratio is optimal for the fractional version: if an optimal fractional packing used less of a better ratio item while using some of a worse one, moving weight from the worse to the better would not lower the value. So the greedy figure is at least the true best of the subtree.

**Correctness.** The search explores every subset except those in subtrees whose bound is at most the incumbent. Each of those subsets has value at most the incumbent, so none could improve the answer.

**Check on the tiny example.** `10 + 7 + 9 * 1/6 = 18.5`. ✓

### What it costs

Worst case `O(2^n n)`. In practice, often only a tiny part of the tree is visited.

| situation | pruning |
|:---|:---|
| values proportional to weights | very weak; many near ties |
| varied ratios | strong |
| good first answer | strong |
| loose bound | weak |

A classic bad case is items whose value equals weight: the optimist promises the full capacity everywhere and cuts little. Know your inputs before relying on it.

### Example problem E1: the heavy crates

> **Problem.** Given `n` crates with weight and value, and a capacity, print the greatest total value that fits.
>
> Limits: `n ≤ 40`, weights and capacity up to `10^9`.
>
> Example: the four items above give `17`.

**Testing.** The program was compared with checking every subset, on random items including zero values and zero capacity.

**Contest version.**

{{code: CPX-03/bnb.contest.cpp region=snippet}}

### Worked example: the order of branches

Suppose the search tried **skip** before **take**. It would reach leaves with little value first, the incumbent would stay low, and the optimist would be beaten rarely. Trying take first, in ratio order, reaches 17 after three nodes in the example. The same tree, visited in a better order, costs far less.

### The same tool elsewhere

**Minimisation** uses a **lower** bound: stop when the bound is at least the incumbent.

**Travelling salesman:** cost so far plus, for every city still to leave, its cheapest outgoing edge.

**Scheduling:** work so far plus the remaining work divided by the number of machines.

**Iterative deepening** for puzzles: a distance estimate that never overstates lets the search stop early, which is the idea behind A*.

### A small salesman bound

Four cities with cheapest outgoing edges `2, 1, 7, 3`. A partial tour has cost 8 and still has to leave cities 2 and 3 and the current city 1: the bound is `8 + 1 + 7 + 3 = 19`. If the incumbent is 18, cut.

### Worked example: a bound for assigning jobs

Three workers and three jobs, with costs A `9, 2, 7`, B `6, 4, 3`, C `5, 8, 1`. The optimist lets every worker take the cheapest job, even if two want the same: `2 + 3 + 1 = 6`. No real plan can be cheaper.

Branch on A's job. For the others, take the cheapest job that is still free:

- A takes job 1: `2 + 3 + 1 = 6`.
- A takes job 0: `9 + 3 + 1 = 13`.
- A takes job 2: `7 + 4 + 5 = 16`.

Follow the most hopeful one. It leads to the plan A 1, B 0, C 2 with cost `2 + 6 + 1 = 9`. Now both other branches fall at once, because 13 and 16 are above 9. Of six plans, only two were ever completed.

### Where the picture breaks

> [!picture] Where the optimist misleads
> The gatekeeper is only as good as the estimate.
>
> | The picture says | What to remember |
> |---|---|
> | hopeless branches vanish | tied inputs leave almost nothing to cut |
> | estimate at every fork | an expensive bound can cost more than it saves |
> | floating bounds are fine | rounding near ties can cut a valid branch |
> | it is fast enough | no guarantee; test the worst shaped input |

### Mistakes and misconceptions

> [!watch] A promise that is too low
> The bound says "at most 16", but 17 is possible. The branch with the best solution is cut off, and the answer is too small. On many inputs it is still right, so the error stays hidden. The bound must never be **below** the truth. Compare with brute force on small cases.

> [!watch] `<=` or `<` when cutting
> The bound is 17, and the best so far is 17. For "the best value" you may cut, since nothing better can come. For "how many best solutions" you must go on, because another one with 17 may lie there. Decide by the question.

> [!watch] Sorting by value alone
> C has the value 9 and weighs 6; B has 7 and weighs 4. By value C comes first. But per unit of weight B is better, 1.75 against 1.5. The bound with cut items is a true upper bound only if the items are filled in by value **per weight**.

> [!watch] Overflow in the comparison of ratios
> `v1 * w2 > v2 * w1` with values up to 10^9 gives products of 10^18. In `int` they overflow, the order is wrong, and with it the bound. Use `long long`, and do not divide: `7 / 4` is 1 in whole numbers.

> [!watch] Not restoring the state
> You take A, the room falls from 10 to 5, and you return from the call without adding the 5 again. The branch "without A" then begins with half the room, and its solutions are lost. Undo each change after the call, or pass the room as a parameter.

> [!watch] Recording only at the end of a branch
> A and B together have the value 17, and nothing else fits. If the value is recorded only after the last item, a cut may end the branch before that, and 17 is never noted. Each partial packing is allowed: compare it with the best one at the beginning of every call.

> [!watch] Expecting the same speed for every input
> With 40 different ratios the search ends after some thousand calls. With 40 items that all have the same ratio and even weights, but an odd capacity, the bound always promises a little more than any packing reaches, and hardly anything is cut. Test such an input before you rely on the method.

### Check yourself

**1. Predict.** Bound when all items fit.

<details class="answer">
<summary>Sum all</summary>

The total of all values: nothing must be left out, so the promise is even exact.

</details>

**2. True or false.** Branch and bound is polynomial.

<details class="answer">
<summary>Worst case</summary>

False. In the worst case nothing can be cut, and all `2^n` choices are visited.

</details>

**3. Find the bug.** `if (bound(i, room, value) < best) return;` with `best` set to the true optimum at the start.

<details class="answer">
<summary>Ties</summary>

It is no error for the value. But choices whose bound **equals** the best are still searched, although they cannot be better. With `<=` they are cut.

</details>

**4. What changes if...** you minimise?

<details class="answer">
<summary>Lower bound</summary>

Turn everything round: the bound must promise too **little**, and you cut when it is not smaller than the best result so far.

</details>

**5. Compute by hand.** Fraction bound for capacity 7 with A and B only.

<details class="answer">
<summary>A then half B</summary>

`10 + 7 · 2/4 = 13.5`: A fits completely, and of B two of its four units.

</details>

**6. Explain it back.** Why try take first?

<details class="answer">
<summary>Good incumbent early</summary>

Taking first soon leads to a good packing. With a high value to compare with, more of the later branches can be cut.

</details>

### Keeping the bound cheap

The greedy bound walks over the remaining items at every node. With `n = 40` that is short. For larger `n`, prefix sums of weights and values in the sorted order let you find the first item that does not fit by binary search, so each bound costs `O(log n)`.

A bound that is weaker but instant can also win: "current value plus all remaining values" costs one lookup in a suffix sum array. It cuts less. Measure both on your inputs rather than guessing.

### Dominance

Two rules remove work without any bound. If item A weighs no more than item B and is worth at least as much, then there is never a reason to take B and skip A. So once A has been skipped, skip B as well. With many identical items this rule alone turns an exponential tree into a small one: among equal items only the count matters, not which copies.

### A second example by hand

Capacity 7, items A `(5,10)`, B `(4,7)`, D `(3,4)`. The start bound is `10 + 7 * 2/4 = 13.5`. Take A: room 2, nothing else fits, value 10, incumbent 10. Skip A: the bound for B and D with room 7 is `7 + 4 = 11`, which exceeds 10, so explore. Take B then D: weight 7, value 11, incumbent 11. Every other branch has a bound of at most 11 and is cut. The optimum is 11, and taking the best ratio item would have been a mistake, which the search discovered by itself.

### Anytime behaviour

A useful property: stop the search whenever you like, and the incumbent is a valid answer. The largest bound among unexplored nodes says how far from optimal it could be. In engineering work this is often enough: an answer within one per cent in a second is worth more than the exact answer next week. In contests with exact checkers it is not enough, so there you must be sure the search finishes.

### Checking a bound

A bound can be tested on its own. On small random inputs, compute at several nodes both the bound and the true best completion by brute force, and assert that the bound is never smaller. This catches the errors that only appear as a slightly wrong final answer on rare inputs: an integer division that rounds the fraction down, a sort order that does not match the greedy, or a bound that forgets an item still undecided.

Rounding deserves a note. With values near `10^9` a `double` holds the sum of forty of them exactly, but the fractional term is rounded. Cutting when `bound <= best` could, in principle, lose an answer that differs from the incumbent by less than the rounding error. With integer values a real improvement is at least 1, so this is safe here. With fractional values, keep a small margin on the side of exploring.

### Change one thing

Make every item's value equal to its weight. Predict the pruning. The optimist promises the capacity whenever enough weight remains, so little is cut until an exact fill is found. Meet in the middle is the safer method here.

### Variants and extensions

- **Best first search** with a priority queue of nodes.
- **Dominance rules** that discard states worse in every way.
- **A good first answer.** Run a quick greedy or local search several times from random starts. The better the first bound, the more branches are cut ([[RARE-13.01]]).
- **Time limits** that return the incumbent as an approximate answer.

### What to practise next

- Trace the tree for capacity 12.
- Count visited nodes with and without the bound.
- Continue with pseudo-polynomial DP.

### Quick recap

- Backtrack with an optimistic bound.
- Cut when the bound cannot beat the incumbent.
- Order choices to find good answers early.
- Still exponential in the worst case.
