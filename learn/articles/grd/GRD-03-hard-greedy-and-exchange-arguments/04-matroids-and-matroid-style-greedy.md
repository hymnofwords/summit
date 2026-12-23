---
id: GRD-03.04
title: "Matroids and matroid-style greedy"
level: L8
hard: false
prereqs: [GRD-03.03]
cues: ["matroid", "XOR basis greedy", "independent sets", "Kruskal as greedy", "maximum weight independent"]
---

> [!story] The paint mixer
> A painter collects pigments. A new pigment is worth keeping only if it cannot be mixed from those already in the box. Each pigment has a value for the painter, and the box should be worth as much as possible.
>
> The painter sorts them by value and goes through the list once. New colour? Keep it. Can be mixed? Throw it away. Never look back. For most collecting problems, such a simple rule goes wrong: with a knapsack it does. Here it is always right.

What is the difference? This lesson answers that question. The answer has a name: **matroid**.

### The picture: keep what is new, best first

> [!picture] One pass, best first
> The rule needs a list sorted by value and a test: "does this add something new?"
>
> | In the studio | In the program |
> |---|---|
> | a pigment | an element |
> | "can be mixed from the box" | **dependent** |
> | "adds something new" | **independent** |
> | the value for the painter | the weight |
> | a box to which nothing can be added | a **basis** |

![Edge sets without a cycle and number sets without an XOR relation follow the same rules](img/matroid.svg)

### The idea in plain words

You know this algorithm in another form. Kruskal's method for spanning trees goes through the edges from light to heavy and keeps an edge if it closes no cycle ([[GR-05]]). The painter's box is the same with XOR combinations in place of cycles. A matroid is the common pattern: a family of "allowed" sets with just enough structure for "best first, never look back" to be right.

### A tiny example by hand

"Mixing" means XOR here. A number is dependent if it is the XOR of some numbers in the box.

{{trace: GRD-03/matroid.trace.md}}

The value 3 (`11`) has weight 9 and is kept. The value 2 (`10`) has weight 2 and is new. The value 1 (`01`) equals `3 XOR 2`, so it is thrown away. The total is 11.

> [!pause] Predict first
> Would another choice of two numbers be better, for example 3 and 1?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. Its weight is `9 + 1 = 10`. All bases have two elements here, and the greedy one contains the two heaviest that fit together.
>
> </details>

### The precise version

A **matroid** consists of a finite set `E` and a family of "independent" subsets with three rules:

1. The empty set is independent.
2. Every subset of an independent set is independent.
3. **Exchange:** if `A` and `B` are independent and `A` has fewer elements than `B`, then some element of `B` that is not in `A` can be added to `A`, and the result is still independent.

The greedy algorithm for the largest weight:

1. Sort the elements by weight, largest first. Leave out elements with negative weight, unless a full basis is required.
2. Start with the empty set.
3. Add each element if the set stays independent.

{{code: GRD-03/matroid.teach.cpp region=solve}}

The independence test here is an XOR basis from [[ALG-03]]. The array `basis` holds for each bit at most one number with this highest bit. A new number is reduced step by step. If something other than 0 is left, it is new and gets the free place. If it becomes 0, it could be mixed.

### Why it works

**In one breath.** The exchange rule means that an early choice never closes a door that a better plan needs.

**In more detail.** Let greedy choose `g1, g2, …, gr` with falling weights, and let another basis be `o1, o2, …, or`, also sorted by falling weight. (By the exchange rule, all bases have the same size `r`: a smaller one could be extended.)

Claim: `w(gi) ≥ w(oi)` for every `i`.

Suppose it fails first at position `i`, so `w(oi) > w(gi)`. Look at `A = {g1, …, g(i−1)}` and `B = {o1, …, oi}`. `A` has one element less than `B`. By the exchange rule, some `oj` from `B` can be added to `A`. Its weight is at least `w(oi)`, which is above `w(gi)`. So the greedy algorithm saw `oj` **before** `gi`. At that moment its set was a part of `A`, and by rule 2 the set with `oj` was independent too. Greedy would have added it. Contradiction.

So greedy is at least as heavy in each position, and also in total.

**The other direction is true as well.** If the family obeys rules 1 and 2 but not the exchange rule, there are weights for which greedy fails. Take `A` and `B` that violate it, with `|A| = a < |B|`. Give the elements of `A` the weight `1 + ε`, those of `B` outside `A` the weight 1, all others 0. Greedy takes all of `A` and then nothing useful from `B`. For small `ε`, `B` is heavier. So matroids are exactly the families on which this greedy algorithm is right for **all** weights.

**Check on the tiny example.** `{3}` has one element, `{2, 1}` has two. Either 2 or 1 can be added to `{3}`. ✓

### Which families are matroids?

| Name | Elements | Independent means | Test |
|---|---|---|---|
| graphic | edges of a graph | no cycle | union–find |
| linear | vectors, or numbers with XOR | none is a combination of the others | elimination |
| uniform | anything | at most `k` elements | a counter |
| partition | things in groups | at most `c_g` from group `g` | one counter per group |
| transversal | workers | all can be given different jobs | matching |
| scheduling | unit jobs | all can be done by their deadlines | counting per deadline |

The scheduling matroid is the reason for the method of [[GRD-03.06]].

**Not matroids:**

- **Knapsack sets.** Capacity 10, sizes 10, 5, 5. `{10}` is allowed, `{5, 5}` too. Nothing from the second set fits beside the 10. The exchange rule fails, and greedy by value fails with it.
- **Matchings.** On the path a–b–c–d, the set `{b–c}` has one edge and `{a–b, c–d}` two, but neither can be added to the first.
- **Independent sets of a graph.** In a star, `{centre}` cannot be extended, but the leaves form a much larger set.

> [!pause] Quick check
> You may choose at most 2 red and at most 3 blue balls, with the largest total value. Matroid or not?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes, a partition matroid. Sort by value and take each ball whose colour still has room.
>
> </details>

### A quick test for the exchange rule

Try to build a **maximal** set (nothing can be added) in two ways, once with bad luck. If the two sets can have different sizes, it is not a matroid. For the knapsack example the sizes are 1 and 2. For forests in a connected graph the size is always `n − 1`.

Equal sizes are necessary for the whole set `E` and for **every** subset of it. If that holds for all subsets, it is a matroid.

### What it costs

Sorting takes `O(n log n)`. To this add `n` independence tests. With an XOR basis one test takes up to `B` steps for `B`-bit numbers, so in total `O(n log n + n·B)`. For `10^5` numbers with 60 bits that is about `6·10^6` steps.

### Example problem E1: the paint mixer

> **Problem.** Each item has a weight and a number. Choose items so that no chosen number is the XOR of other chosen numbers, with the largest total weight.
>
> Limits in the local tests: `n ≤ 9`.
>
> Example: the weights 9, 2, 1 with the values 3, 2, 1 give `11`.

**From first reading to a plan.** "None is a combination of others" is linear independence, so a matroid. That settles that sorting by weight is right. The rest is the independence test.

**Testing.** The comparison goes through all subsets and tests independence directly. The value 0 is never allowed: it is the XOR of the empty set.

{{code: GRD-03/matroid.contest.cpp region=snippet}}

### More from the same pattern

- **The lightest basis.** Sort from light to heavy. The same proof works with the signs changed. Kruskal is this case.
- **The largest minimum.** The greedy basis is at least as good in **every** position. So it also has the largest possible smallest element, and the largest possible second smallest, and so on. A maximum spanning tree is a best tree for "the weakest edge should be as strong as possible".
- **Two rules at once.** Edges without a cycle **and** at most one per colour: that is the intersection of two matroids. Greedy fails. A polynomial algorithm with augmenting paths exists; [[RARE-04]] gives an overview. Bipartite matching is an example: at most one edge per left vertex and at most one per right vertex.

### Where the picture breaks

> [!picture] Where the painter differs
> The rule depends only on the order of the weights, not on their size.
>
> | The picture suggests | What is true |
> |---|---|
> | an expensive pigment should count for more | only the order matters; doubling all weights changes nothing |
> | the painter might regret a choice | in a matroid never; elsewhere use regret, [[GRD-03.02]] |
> | pigments that are rare fit the same rule | space or budget limits break the exchange rule |
> | any "keep if possible" rule is a matroid | matchings and knapsacks also have such a rule and fail |

### Mistakes and misconceptions

> [!watch] Assuming that greedy works because a test for "allowed" exists
> For the capacity 10 and items (size 10, value 11), (size 5, value 10), (size 5, value 10), greedy takes 11. The best is 20. Check the exchange rule first.

> [!watch] Sorting in the wrong direction
> You want the largest total weight and begin with the lightest elements. In the example you end with `1 + 2 = 3`. The method itself works, but it has found the **smallest** basis. For the largest one, go from heavy to light.

> [!watch] Keeping elements with negative weight
> If the set may be any independent set, an element with weight −5 only does harm. If a **basis** is required, you must continue with negative ones too. Read which of the two is asked for.

> [!watch] Comparing by weight and then using the wrong element
> The code sorts pairs of `{weight, value}`. If the pairs are read as `{value, weight}`, the program sorts by the number and prints a sum of numbers. On inputs with equal weight and value nothing looks wrong.

> [!watch] Accepting the value 0
> Zero reduces to 0 at once, so the loop ends without adding its weight. That is right. A version that adds the weight before the reduction counts it.

> [!watch] Believing the total weight is the only thing that is optimal
> The greedy basis is best in each position. Forgetting this leads to a needless binary search in "largest minimum" problems.

> [!watch] Treating "at most one per row and one per column" as one matroid
> Two partition rules together are an intersection. For the table `5 4 / 4 1`, greedy takes `5 + 1 = 6`. The best is `4 + 4 = 8`.

### Check yourself

**1. Compute by hand.** The numbers 5, 6, 3 have the weights 4, 3, 10. What is the heaviest independent set?

<details class="answer">
<summary>Answer</summary>

14. Take 3 (weight 10), then 5 (weight 4). Then `6 = 3 XOR 5` is dependent.

</details>

**2. Predict.** All weights are equal. What does greedy return?

<details class="answer">
<summary>Answer</summary>

Some basis. All bases have the same number of elements, so all have the same weight.

</details>

**3. True or false.** "At most `k` elements" together with "no cycle" is still a matroid.

<details class="answer">
<summary>Answer</summary>

True. Cutting off a matroid at size `k` keeps the exchange rule, since the sets involved are only smaller.

</details>

**4. Find the bug.** Someone "proves" that matchings are a matroid, because every part of a matching is a matching.

<details class="answer">
<summary>Answer</summary>

That is rule 2 only. The exchange rule fails for the path a–b–c–d.

</details>

**5. What changes if.** the weights change slightly, but their order stays the same?

<details class="answer">
<summary>Answer</summary>

Nothing in the choice. Greedy looks only at the order. The total changes.

</details>

**6. Explain it back.** Where does the proof use the exchange rule?

<details class="answer">
<summary>Answer</summary>

At the first position where the rival is heavier. The rule gives an element of the rival's set that fits greedy's earlier choices. Greedy would have taken it, because it is heavier than what greedy took.

</details>

### Change one thing

The elements arrive one after another, and you must always have the heaviest basis of what has arrived. Predict how to update it.

Add the new element. If the set becomes dependent, there is exactly one "circle" in it, the dependent part that contains the new element. Remove the lightest element of that circle. For edges: find the path between the two ends in the tree and drop its lightest edge if it is lighter than the new one.

### Quick recap

- A matroid: empty set, subsets, and the exchange rule.
- On matroids, "best first, keep if independent" is optimal for all weights.
- Forests, linear independence, group limits and unit jobs with deadlines are matroids.
- Knapsacks and matchings are not.
- Maximal sets of different sizes prove that it is no matroid.
