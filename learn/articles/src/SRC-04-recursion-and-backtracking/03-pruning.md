---
id: SRC-04.03
title: "Pruning"
level: L2
hard: false
prereqs: [SRC-04.02]
cues: ["pruning", "cut off a branch", "stop early when the partial answer is already wrong", "bound on what is still reachable", "suffix sums", "sort so that large items come first", "too big already", "cannot reach the target", "count subsets with a given sum", "search tree is too large", "cut-off condition", "first success stops the search", "order of choices", "prune before you recurse", "measure calls with a counter"]
---

### Why a backtracking search gets slow, and what to do about it

A backtracking search visits every node of its recursion tree. The tree can be huge: a choice between two options at each of 40 steps is `2^40` leaves, far too many. Yet we have seen that the search for queens needs only a few thousand calls where the tree of all column choices has millions of leaves. The difference is **pruning**: cutting off a branch the moment you can prove that nothing below it can be an answer.

A pruned branch is not examined, and neither is anything below it. If a cut happens near the top of the tree it removes a huge part of it. That is the whole idea, and it is behind almost every fast complete search.

There are three kinds of cut-off, and this section shows each:

1. **A rule is already broken.** The partial solution breaks a rule that adding more choices can never repair. (Two queens attack each other; a sum of positive numbers is already above the target.)
2. **The goal can no longer be reached.** The rule is fine so far, but even the most favourable choices cannot reach what is needed. (Taking every remaining number still falls short of the target.)
3. **We already have enough.** If only one answer is needed, stop at the first.

The safest way to prune is to **ask the question at the top of the function, before doing any work**, and to keep the check cheap, usually `O(1)`.

> [!picture]
> **Everyday picture: pruning a fruit tree.** A gardener walks round a tree with a pair of shears. When a branch is dead or will never bear fruit, one snip at its base removes the branch together with all twigs and leaves on it. The gardener does not examine every leaf. The earlier the cut (nearer the trunk), the more work is saved. A cut at the tip saves almost nothing.
>
> | In the garden | In the search |
> |---|---|
> | the trunk | the empty partial solution |
> | a branch | a partial solution and everything below it |
> | a dead branch | a partial solution that breaks a rule for good |
> | a branch that can never bear enough fruit | a partial solution that cannot reach the target |
> | cutting at the base | returning at the top of the call |
> | the number of leaves saved | the number of calls never made |
> | knowing which branches are dead | a cheap test in the function |

![A search tree for choosing from the numbers 5, 4, 3 with target 6. After taking 5 and then 4 the sum is 9, above the target, so the whole subtree is cut off and never visited.](img/garden.svg)

### The idea in plain words

**The running example.** Given a list `a` of positive numbers and a target `T`, count the subsets whose sum is exactly `T`. The plain search decides each item in turn: take it, or skip it. There are two branches at every step, so `n` items give `2^(n+1) − 1` calls, and nothing is checked until the end.

**Cut-off 1: too big already.** All numbers are positive, so the sum can only grow as we take more items. If the sum so far is above `T`, nothing below this node can be an answer. Return at once.

**Cut-off 2: cannot reach** `T`. Suppose we have decided items `0 … i−1` and have a sum `s`. The most we could still add is the sum of all remaining items, `rest[i] = a[i] + a[i+1] + … + a[n−1]`. If `s + rest[i] < T`, even taking everything left falls short. Return. The array `rest` is filled once at the start (a suffix sum), and the test costs one addition and one comparison.

**After both cut-offs.** When `i == n`, `rest[n] = 0`, so cut-off 2 has verified `s ≥ T` and cut-off 1 has verified `s ≤ T`. So `s == T` and the leaf is an answer. Nothing more needs checking at the leaf.

**Measure the effect.** For six numbers `{3, 34, 4, 12, 5, 2}` and `T = 9`, the plain search makes 127 calls and the pruned search makes 31. Both find the same two subsets, `{3, 4, 2}` and `{4, 5}`. For 20 random numbers between 1 and 50, with `T` half the total, the counts are:

| numbers | answer | plain calls | pruned calls |
|---|---:|---:|---:|
| random set 1, as given | 5714 | 2,097,151 | 590,267 |
| random set 1, large first | 5714 | 2,097,151 | 260,819 |
| random set 2, as given | 7473 | 2,097,151 | 768,041 |
| random set 2, large first | 7473 | 2,097,151 | 109,261 |
| random set 3, as given | 6398 | 2,097,151 | 397,123 |
| random set 3, large first | 6398 | 2,097,151 | 130,795 |

Three lessons come out of this table.

- **Measure the work saved.** Here the pruned search visits between 2.7 and 19 times fewer nodes. If the checks reject no branches, they still cost time. The order of the input can determine how early a check succeeds.
- **The order of the items matters.** Trying large numbers first makes the sum cross the target sooner, so cut-off 1 fires higher in the tree. Sorting from large to small cut the calls by a further factor of 2 to 7.
- **The answer does not change.** The count, 5714 for the first set, is the same in each row. A cut-off must only remove branches that contain **no** answer. That is the property to prove for every cut-off you write.

**Order of choices.** The best ordering has the same idea as in a game: try first the choices that **fail fast** or **succeed fast**. For a search for one answer, try the most promising choice first. For a count, order so that dead ends are discovered as high as possible. Sorting the input by size is the cheapest way to do this.

**Stop at the first answer.** If the problem asks *whether* some subset reaches `T`, return `true` the moment one is found, and propagate it upward. The function also reports which items were chosen, if you keep them in a vector while descending and undo only when the child returns `false`.

**How strong a cut-off should be.** A cut-off is *safe* if it never removes a branch that holds an answer. It is *strong* if it removes many branches that hold none. Both matter. A safe cut-off that never fires wastes time, and an unsafe one gives wrong answers. The test you add must also be cheap: a cut-off that costs `O(n)` per call can be slower than the search it saves.

### The precise version

The plain search first, which only checks at the leaves:

{{code: SRC-04/pruning.cpp region=plain-search}}

The same search with the two cut-offs and the suffix sums:

{{code: SRC-04/pruning.cpp region=pruned-search}}

A search for one subset, which stops at the first success:

{{code: SRC-04/pruning.cpp region=first-answer}}

And the check that tries every subset with a mask:

{{code: SRC-04/pruning.cpp region=brute-subsets}}

{{trace: SRC-04/pruning.trace.md}}

The first table shows 127 plain calls against 31 pruned calls for the small example, both counting 2 subsets. The first subset found in the order the search tries things is `3 4 2`. The table of 20-number inputs shows the plain search always making 2,097,151 calls, with the pruned search making far fewer, and fewer again after sorting from large to small. The last line says that plain, pruned and mask versions agreed on 3,000 random inputs and the pruned one never made more calls than the plain one.

### Example 1 · Reading the tree by hand

Numbers `5, 4, 3`, target `6`. Suffix sums: `rest = [12, 7, 3, 0]`.

| node | sum | decided | check | result |
|---|---:|---|---|---|
| start | 0 | none | 0 + 12 ≥ 6, 0 ≤ 6 | go on |
| take 5 | 5 | 5 | 5 + 7 ≥ 6 | go on |
| take 5, take 4 | 9 | 5, 4 | 9 > 6 | **cut** |
| take 5, skip 4 | 5 | 5 | 5 + 3 ≥ 6 | go on |
| take 5, skip 4, take 3 | 8 | 5, 3 | 8 > 6 | **cut** |
| take 5, skip 4, skip 3 | 5 | 5 | 5 + 0 < 6 | **cut** |
| skip 5 | 0 | none | 0 + 7 ≥ 6 | go on |
| skip 5, take 4 | 4 | 4 | 4 + 3 ≥ 6 | go on |
| skip 5, take 4, take 3 | 7 | 4, 3 | 7 > 6 | **cut** |
| skip 5, take 4, skip 3 | 4 | 4 | 4 + 0 < 6 | **cut** |
| skip 5, skip 4 | 0 | none | 0 + 3 < 6 | **cut** |

No leaf is reached, and the answer is **0**: no subset of `{5, 4, 3}` sums to 6. A plain search would have made 15 calls; this one made 11, and every dead end was found one step early.

### Example 2 · The effect of order

Take `{1, 1, 1, 1, 1, 1, 10}` and `T = 10`. There is exactly one subset that works: the `10` alone.

If the `10` comes **last**, the search first decides the six ones. Their sums never pass 10, and with the `10` still ahead, the "cannot reach" test never fires. The pruned search makes all **255** calls, as many as the plain one.

If the `10` comes **first**, the search takes it and reaches the target at once. Every `1` taken after that pushes the sum over 10, and cut-off 1 ends that branch. The branch that skips `10` has only six ones left, a total of 6, below 10, and cut-off 2 ends it on the spot. The whole search makes **15** calls.

The same numbers, the same cut-offs, the same answer, and a factor of 17 in the work, only from the order. Putting the large items first is a habit worth keeping for subset, partition and packing searches.

### Example 3 · A cut-off that is not safe

A common mistake is a cut-off that looks plausible and is wrong. Suppose the list can contain **negative** numbers. Then "the sum is above `T`" says nothing: a later negative number can bring it down again. The cut-off `sum > T → return` would throw away real answers. The correct test needs the new fact: it must use the largest possible decrease from the remaining numbers. When you write a cut-off, state the condition that makes it safe (all numbers positive) and check that the input meets it. If the statement allows zeros, a cut-off written as `sum >= T` would stop at `T` exactly and miss the answers that also take zeros. Use `sum > T`.

> [!why]
> **Why a safe cut-off keeps the count correct.** Every answer corresponds to a leaf. From a partial sum `s`, adding positive values can only increase the sum, so a branch with `s > T` cannot succeed. Even taking all remaining values gives at most `s + rest[i]`, so a branch with `s + rest[i] < T` cannot succeed either. Both checks preserve equality. The time saved depends on how many descendants each check avoids.

### What it costs

| Part | Cost |
|---|---|
| cost per call | `O(1)` for the two tests, plus the loop or two recursive calls |
| suffix sums | one pass, `O(n)`, before the search |
| worst case | still `O(2^n)`: pruning does not change the worst case, only typical inputs |
| best case | a cut near the root removes a huge part of the tree |
| sorting | `O(n log n)` once, and it often pays for itself many times |

These two cut-offs still permit exponential work with strictly positive inputs. Take `n − 1` ones followed by `n`, with target `n`. While the last item is undecided, the partial sum stays below the target and the remaining items can still reach it. The search explores every choice of the ones. For larger limits consider splitting the items into halves and matching their subset sums.

### Where the picture breaks

- **A gardener sees a dead branch.** A program has to prove it with a test. The test must be cheap and correct, and finding a good test is the creative part.
- **Cutting a branch is irreversible.** In a search the cut costs nothing and can be undone by returning to the parent, but a wrong cut can silently delete an answer. There is no way to see the lost fruit, so test with a brute force on small cases.
- **A garden has one kind of cut.** Here we have three: rule broken, goal unreachable, and enough found. A real problem may allow others, for example a bound on the best answer so far.
- **Pruning is not cheating.** It does not guess; it only skips what it has proved to be useless.

### Common mistakes

> [!watch]
> **An unsafe cut-off.** Symptom: the pruned count is lower than the brute-force count. Cause: the cut-off removes branches that contain answers (negative numbers, zeros, equal case). Fix: write down why every leaf below is not an answer, and test against brute force on small random inputs.

> [!watch]
> **Using** `>=` **instead of** `>`. Symptom: answers that use zeros are missing, or an exact target is never reached. Cause: the cut-off fires when the sum equals the target, before the remaining zeros are added. Fix: cut only when the sum is strictly above the target.

> [!watch]
> **A cut-off that costs too much.** Symptom: the pruned version is slower than the plain one. Cause: computing the remaining total in a loop at every call. Fix: precompute suffix sums once and use them.

> [!watch]
> **Pruning after the recursive call.** Symptom: no speed-up. Cause: the test is placed after the call, so the subtree was already visited. Fix: put the cut-off before the recursive call, or at the top of the function.

> [!watch]
> **Sorting after building the suffix sums.** Symptom: wrong answers. Cause: the suffix sums were computed on the unsorted array, but the search uses the sorted one. Fix: sort first, then build the suffix sums.

> [!watch]
> **Overflow in the bound.** Symptom: cut-offs fire wrongly on large values. Cause: `sum + rest[i]` overflows `int`. Fix: use `long long` for the sums and the bound.

> [!watch] **Measuring a cut-off on one input.** Symptom: "my pruning makes it 100 times faster", and the judge still says time limit. Cause: the test had a solution that was found early, and the bound became good at once. Inputs without a solution, or with many equal values, behave differently. Fix: count the calls for several kinds of input, the unfriendly ones too.


### Check yourself

1. **Q1:** With numbers `{2, 3, 7}` and target `5`, which node is cut first by cut-off 1?

<details class="answer">
<summary>Show answer</summary>

Taking 2 and 3 gives sum 5, which is not above 5, so no cut. Taking 2, skipping 3, taking 7 gives 9, which is above 5: that node is cut. Taking 3 and 7 without 2 gives 10: cut. The answer is 1, the subset `{2, 3}`.

</details>

2. **Q2:** Why must cut-off 2 use the sum of **all** remaining items rather than the best few?

<details class="answer">
<summary>Show answer</summary>

The cut-off must be safe: it says "even at best this cannot reach the target". The best case for reaching the target with positive numbers is to take everything left. If even that falls short, nothing can reach it.

</details>

3. **Q3:** Why did sorting from large to small reduce the calls?

<details class="answer">
<summary>Show answer</summary>

Large items push the sum over the target sooner, so cut-off 1 fires higher in the tree and removes bigger subtrees. The same branches are explored in a different order, and a different set of nodes is created.

</details>

4. **Q4:** Does pruning change the worst-case time of the search?

<details class="answer">
<summary>Show answer</summary>

For these two checks the worst case remains exponential. With six ones followed by 10 and target 10, neither check eliminates a branch before the final decision. The search still makes 255 calls. A different pruning rule needs its own worst-case argument.

</details>

5. **Q5:** The numbers can be zero or positive. Is the cut-off `sum > T` still safe?

<details class="answer">
<summary>Show answer</summary>

Yes. Adding zero or positive numbers never decreases the sum, so once the sum is above `T` it stays above. The cut-off `sum >= T` would not be safe, because a zero could still be added after reaching `T`.

</details>

6. **Q6:** You search for the cheapest tour, and the best one so far costs 80. The current part costs 65, and every remaining step costs at least 4. There are 4 steps left. Do you go on?

<details class="answer">
<summary>Answer</summary>

No. `65 + 4 · 4 = 81` is already more than 80, so nothing better can come. With 3 steps left (77) you would have to go on.

</details>

### Variants and extensions

- **A bound on the best so far.** For a "find the best" problem, cut a branch whose best possible value is no better than what you already have. This is called branch and bound.
- **Meet in the middle.** Split the items into two halves, list the sums of each half, and match them ([[SRC-09]]).
- **Checking rules incrementally.** Maintain counts (like the three flags for queens) so the rule check stays `O(1)` ([[SRC-04.02]]).
- **Stop at first success.** Return `true` all the way up the chain.
- **Order the options.** Try the option with the fewest alternatives first (the "most constrained" choice). It makes dead ends appear early.
- **Dynamic programming.** When many branches reach the same state with the same remaining items, remember the result instead of pruning ([[DP-01]]).

### What to practise next

- **Drill 1:** for `{6, 5, 4, 3, 2}` and `T = 10`, list the nodes visited by the pruned search and count them.
- **Drill 2:** write the plain and pruned versions, and print the calls for random inputs of size 18, with and without sorting ([[CPX-01]]).
- **Drill 3:** add a deliberate bug (`sum >= T`) to the cut-off and find it by comparing with the brute force ([[CON-03.07]]).

### Quick recap

- Before returning early, ask what the caller needs from this branch.
- Cut a branch if no remaining choice can repair a violation or reach the target.
- If one solution is enough, stop after finding it. If you need the best score, skip a branch only when it cannot improve that score. To count every optimum, keep branches that can tie.
- Suffix sums make the "unreachable" test `O(1)`.
- Sort so that large or most-constrained choices come first.
- Pruning does not change the worst case, but it makes typical inputs fast.
