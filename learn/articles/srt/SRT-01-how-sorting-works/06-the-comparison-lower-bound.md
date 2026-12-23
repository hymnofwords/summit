---
id: SRT-01.06
title: "The comparison lower bound"
level: L2
hard: false
prereqs: [SRT-01.05]
cues: ["comparison lower bound", "n log n is optimal", "decision tree", "information theory", "log of n factorial", "why sorting cannot be faster", "twenty questions", "n factorial orders", "minimum comparisons", "comparison sort", "adversary", "counting sort escape"]
---

### Why n log n is the best a comparison sort can do

Merge sort needs about `n log₂ n` comparisons. Is that a lucky accident of one algorithm, or is it the best that any algorithm can do? It would be wonderful to have a sort with `n` comparisons. Why does nobody have one?

The answer is a short and beautiful argument, and it needs no clever algorithm and no code. It says that **no sorting method that works by comparing two values can use fewer than about** `n log₂ n` **comparisons in the worst case**. The argument is simple to state: *sorting has to tell `n!` orders apart, and each comparison gives only one bit of information.*

Knowing this has practical value. It tells you when to stop looking for a faster sort (a comparison sort cannot be faster), and when to look elsewhere (counting sort escapes the limit because it does not compare). It also teaches a way of thinking that is used in many proofs: *count the possible outcomes, and see how many yes/no questions are needed to tell them apart.*

> [!picture]
> **Everyday picture: twenty questions.** You think of a number from 1 to 1,000,000 and a friend must guess it by asking yes-or-no questions. How many questions does the friend need? Each answer cuts the possibilities at best in half, so after `k` questions at most `2ᵏ` numbers can be told apart. Since `2²⁰` is a little over a million, twenty questions are enough, and nineteen are not. No clever friend can beat this count, because there are too many possible answers for fewer questions.
>
> | In the game | In sorting |
> |---|---|
> | the secret number | the unknown **order** of the input |
> | one million possible numbers | `n!` possible orders |
> | a yes-or-no question | a comparison `a[i] < a[j]` |
> | at most `2ᵏ` outcomes after `k` questions | at most `2ᵏ` orders told apart after `k` comparisons |
> | the friend must name the number | the sort must know the order |
> | twenty questions for a million | at least `log₂(n!)` comparisons |

![A decision tree for sorting three values a, b and c. The root asks whether a is less than b. Each question has a yes branch and a no branch. The tree has six leaves, one for each order: abc, acb, cab, bac, bca, cba. The longest path has three questions.](img/twenty.svg)

### The idea in plain words

Fix `n` and look at what a comparison sort does with an input of `n` different values.

1. The input could be in any of `n!` orders (the number of ways to arrange `n` different values). The sort does not know which.
2. The sort learns about the input *only* by comparisons. Each comparison is a question with two answers: yes or no.
3. When it stops, it must know the order exactly. Two different orders must lead to different outputs, so the sort must have told them apart.

Draw the whole run as a **tree**. The root is the first comparison. Its two branches are the two answers, leading to the second comparison (which may differ for each answer), and so on. Each path from the root to a leaf is one possible run of the algorithm, ending in an output. There must be **at least** `n!` **leaves**, one per possible order, since the orders must end at different leaves.

A binary tree with `L` leaves has height at least `log₂ L`. So the longest path, the worst case, has at least `log₂(n!)` comparisons. And `log₂(n!)` is about `n log₂ n`, because
`log₂(n!) = log₂ 1 + log₂ 2 + … + log₂ n`, and half of those terms are at least `log₂(n/2)`, so the sum is at least `(n/2) · log₂(n/2)`, which is of order `n log n`.

### The precise version

The floor for each `n` is the smallest `k` with `2ᵏ ≥ n!`:

{{code: SRT-01/lowerbound.cpp region=min-comparisons}}

Here is how real algorithms compare with that floor. The second program runs **merge sort on every possible order** of `n` values, for `n` from 1 to 9, and records the largest number of comparisons it ever needs:

{{code: SRT-01/lowerbound.cpp region=worst-case-search}}

{{trace: SRT-01/lowerbound.trace.md}}

The first table gives a **lower bound** on worst-case comparisons. For `n = 3`, two comparisons distinguish at most four orders. There are six, so we need at least three. For `n = 4, 5, 9` the bounds are 5, 7 and 19. Merge sort needs 5, 8 and 21 in the worst case for these sizes. Insertion sort can take `9 · 8 / 2 = 36` comparisons for nine items.

The second table rounds **up** because a comparison count is a whole number. For `n = 20`, `log₂(20!) ≈ 61.08`, so the lower bound is `⌈log₂(20!)⌉ = 62` comparisons. For comparison, `20 log₂ 20 ≈ 86.44`. Both expressions grow on the order of `n log n`.

### Example 1 · Three values, three questions

Look at the tree in the picture. To sort `a`, `b`, `c` there are `3! = 6` orders. A tree of depth 2 has at most `2² = 4` leaves, so two comparisons cannot be enough. Depth 3 allows `8` leaves, which is enough for 6, and the drawn tree achieves it: the root compares `a` and `b`, the next level compares `b` with `c`, and only two of the four branches need a third question.

Trace one path. Suppose `a < b` (yes), then `b < c` (no, so `c < b`). Now `a` and `c` are not yet compared, so one more question settles it: `a < c`. If yes, the order is `a c b`; if no, it is `c a b`. Three comparisons. On the path *yes, yes*, `a < b < c` is known after two comparisons, so that leaf is at depth 2. So the **worst case is 3** and some inputs take only 2. That matches the table: for `n = 3`, merge sort needs 3 in the worst case, and no algorithm can do better.

### Example 2 · What the bound does and does not say

Be careful about what has been proved.

- It is about the **worst case** (and also the average case). A particular input may be sorted much faster. Insertion sort needs only `n` steps on a sorted input.
- It applies only to **comparison sorts**: algorithms that learn about the values only by asking *is `x` less than `y`?* Counting sort and radix sort ([[SRT-01.05]]) do something else: they use the *value itself* as an address. That gives more than one bit of information per step, so the argument fails, and they can be linear.
- It is a bound on **comparisons**. The other work, such as moving values, is not counted, though it does not change the conclusion.
- It says `n log n` is needed to **sort**. A problem that *seems* to need sorting may need less. For example, finding the smallest value needs only `n − 1` comparisons, and finding the `k`-th smallest takes about `n` on average ([[SRT-01.04]]).

A useful consequence for problem solving: if a task *contains* sorting as a special case, with comparisons only, it cannot be solved faster than `n log n`. For instance, deciding whether `n` values are all different, using only comparisons, also needs about `n log n` (a hash table escapes the argument by using the value as an address, in the same way counting sort does).

### Example 3 · An estimate you can do in your head

You can use `log₂(n!) ≈ n log₂ n − 1.44 n` to estimate how many comparisons *any* comparison sort needs. For `n = 100,000`: `n log₂ n ≈ 1,660,964` and the correction is about `144,000`, so the floor is about 1.52 million comparisons. The merge sort in [[SRT-01.03]] used 1,536,211 on a random input of that size, so it is within two percent of the best possible.

Compare this with small sizes. For `n = 8` there are 40,320 orders and `2¹⁶ = 65,536`, so the floor is 16, while merge sort needs 17 in the worst case. A cleverer method called merge insertion does reach 16, and it reaches the floor for every `n` up to 11. From `n = 12` the best possible number is known to be 30, one more than the floor of 29. The point is that the question is a precise one, and the floor gives you a number to compare with for every size.

> [!why]
> **Why one comparison gives only one bit.** A comparison `a[i] < a[j]` has two possible answers. Before the question, the set of orders that are still possible has some size `S`. After the answer, the set is split in two: the orders where the answer is yes, and those where it is no. The larger part has at least `S/2` orders. An adversary who always chooses the answer that keeps the larger part alive makes sure that after `k` comparisons at least `n!/2ᵏ` orders remain. The algorithm cannot stop until only one order remains, which needs `2ᵏ ≥ n!`. That is the whole proof. It is also the reason it works for *every* algorithm, no matter how clever: it does not look at how the algorithm chooses its questions, only at how many answers each question can have.

### What it costs

This section costs nothing at run time. It is a statement about limits. You can use it in three ways:

| If you need to... | The bound says |
|---|---|
| sort with comparisons | plan for `n log n`, and use `std::sort` |
| beat `n log n` | change the model: counting or radix sort, or a hash |
| find only the `k`-th value | you need not sort: `nth_element` takes about `n` |

### Where the picture breaks

Twenty questions is a good picture of counting outcomes. It differs from sorting in four ways:

- **A friend can ask any question.** A comparison sort may ask only *is this value smaller than that one?*, which is a narrower kind of question than "is the number above 500,000?".
- **The friend learns one number.** The sort learns a whole order, and the tree has `n!` leaves, not a million.
- **Questions here are chosen with luck.** The bound holds against the worst input, so the picture shows the cost of the worst secret number.
- **Real programs have other costs.** Moving data, memory access and cache behaviour change the running time, but they cannot go below the comparison floor.

### Common mistakes

> [!watch]
> **Saying "sorting needs** `n log n`**" without the condition.** Symptom: believing counting sort must be wrong. Cause: forgetting that the bound is for comparison sorts. Fix: say "comparison-based sorting".

> [!watch]
> **Reading it as a statement about every input.** Symptom: thinking insertion sort can never take `n` steps. Cause: mixing worst case and best case. Fix: the bound is for the worst case; an easy input can be much cheaper.

> [!watch]
> **Mixing** `n!` **and** `2ⁿ`. Symptom: an estimate that is far too small. Cause: using `2ⁿ` as the number of orders. Fix: the number of orders of `n` values is `n!`, and `log₂(n!)` is about `n log₂ n`.

> [!watch]
> **Forgetting equal values.** Symptom: confusion about the leaf count. Cause: the argument counts orders of **different** values. Fix: with equal values there are fewer outcomes, but the bound for the worst case still holds for inputs with all different values.

> [!watch]
> **Applying the bound to a different problem.** Symptom: "finding the maximum needs `n log n`". Cause: stretching the argument beyond sorting. Fix: count the outcomes of *that* problem: the maximum has `n` possible answers, which needs only `log₂ n` bits but, in fact, `n − 1` comparisons by a different argument.

> [!watch]
> **Trying to beat the bound with a cleverer comparison sort.** Symptom: an hour spent looking for a faster algorithm. Cause: not knowing the limit. Fix: if the values are general, accept `n log n`; if they are small integers, count.

> [!watch]
> **Rounding down.** Symptom: "5 values need only 6 comparisons, because `log₂ 120` is 6.9". Cause: with 6 questions there are at most 64 different outcomes, but 120 orders. Fix: always round **up**. The height must be a whole number that is large enough, here 7.

### Check yourself

1. **Q1:** How many different orders can 5 different values be in?

<details class="answer">
<summary>Show answer</summary>

`5! = 120`: five choices for the first place, four for the second, and so on.

</details>

2. **Q2:** What is the least number of comparisons that can sort 5 values in the worst case?

<details class="answer">
<summary>Show answer</summary>

At least 7, because `2⁶ = 64 < 120 ≤ 128 = 2⁷`. With 6 questions, two orders would look the same.

</details>

3. **Q3:** Why does counting sort not break the lower bound?

<details class="answer">
<summary>Show answer</summary>

It does not compare values. It uses a value as an index, so one step can distinguish many cases, not two. The bound is for algorithms that learn only by comparisons.

</details>

4. **Q4:** Why must a decision tree for sorting `n` values have at least `n!` leaves?

<details class="answer">
<summary>Show answer</summary>

Different input orders need different outputs, so they must end at different leaves. There are `n!` orders, so there are at least `n!` leaves.

</details>

5. **Q5:** A binary tree has 120 leaves. What is the least possible height?

<details class="answer">
<summary>Show answer</summary>

Seven, since a tree of height 6 has at most `2⁶ = 64` leaves and a tree of height 7 has at most 128.

</details>

6. **Q6:** What does the bound say for 4 different values?

<details class="answer">
<summary>Answer</summary>

There are `4! = 24` orders, and `2⁴ = 16 < 24 ≤ 32 = 2⁵`. So at least 5 comparisons are needed in the worst case. Merge sort reaches this.

</details>

### Variants and extensions

- **Average-case bound.** Even the *average* number of comparisons over all orders is at least `log₂(n!)`.
- **Merge insertion.** An algorithm that reaches the floor for some small sizes, and is a classic in the theory of sorting.
- **Lower bounds for other problems.** Searching a sorted array needs `log₂ n` comparisons by the same kind of tree.
- **Non-comparison models.** Counting, radix and bucket sort work with extra knowledge about the values.
- **Information theory.** The same idea says that no lossless compression can shrink all inputs.
- **Adversary arguments.** A second style of proof, where an imagined opponent picks answers to hurt the algorithm.

### What to practise next

- **Drill 1:** compute `⌈log₂(n!)⌉` for `n = 1 … 10` by hand, and compare with the table.
- **Drill 2:** draw the decision tree for sorting 4 values, and count the leaves and the depth.
- **Drill 3:** explain in three sentences to a friend why twenty questions can find a number up to a million, and use the same words for sorting.

### Quick recap

- A comparison sort must tell `n!` orders apart, and each comparison has two answers.
- So its decision tree has at least `n!` leaves and height at least `log₂(n!)`, which is about `n log₂ n`.
- Merge sort is within a few comparisons of this floor. Insertion sort is far from it.
- The bound is for the worst case and for comparison sorts only. Counting and radix sort escape it.
- When a task asks for general sorting, plan for `n log n`. When the values are small integers, count.
- The method, counting outcomes and asking how many questions tell them apart, applies far beyond sorting.
