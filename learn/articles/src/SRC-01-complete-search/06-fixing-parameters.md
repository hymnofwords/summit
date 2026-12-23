---
id: SRC-01.06
title: "Fixing parameters"
level: L2
hard: false
prereqs: [SRC-01.05]
cues: ["fixing parameters", "fix one value then the rest is easy", "try every value of a parameter", "best position", "best price", "which value to choose", "candidates are the numbers that appear", "fix both ends of a block", "prefix sums", "reduce the search space", "two stage search", "slider"]
---

### Choose one number, and the rest follows

Sometimes the thing to search is not a subset or an order but **one number**: where to put a depot, which price to charge, how long the first block should be. The trick is the same each time. Pick a value for that one number, and the rest of the problem becomes easy. Then try every sensible value, and keep the best.

We call this **fixing a parameter**. It is the quietest form of complete search, and it often turns a problem that looks hard into a single loop with an easy sum inside. It also gives the standard way to make a big search small: find the one choice that settles everything else, and loop over that choice only.

> [!picture]
> **Everyday picture: sliding the depot along the road.** A road has five houses on it. A delivery firm wants one depot, and every morning each house sends someone to walk to it. You cannot see at a glance where the depot should go. But if someone *fixes* a place, say position 3, you can add up the five walking distances in a minute. So you try position 0, then 1, then 2, and write each total on a card. When you have laid out all the cards, the smallest total is the winner.
>
> | On the road | In the search |
> |---|---|
> | the position of the depot | the **parameter** to fix |
> | the five houses | the input |
> | adding up the walks for one position | the easy **test**, once the parameter is fixed |
> | the cards laid in a row | the **table** of costs, one for each parameter value |
> | the shortest total | the best score |
> | positions that are not worth trying | values outside the useful range |

![Five houses on a road at positions 1, 2, 6, 9 and 10. Under the road a row of bars shows the total walking distance for a depot at each position from 0 to 12. The bar at position 6 is the lowest, with total 16.](img/slider.svg)

### The idea in plain words

A search over parameters has three steps.

1. **Find the parameter.** Ask: *what single number, if I knew it, would make the rest of the problem easy?* The depot position, the price, the length of a block, the number of coins of one kind.
2. **List its candidates.** Which values could it take? A range of integers, or a short list of values taken from the input.
3. **For each candidate, solve the easy remainder**, and keep the best.

The cost is the **number of candidate values** times the cost of the easy part. Often the easy part is a plain sum or a single pass, so the total is `n × n`, or `range × n`.

It helps to compare with what we have already done. In [[SRC-01.04]] the candidate was a whole subset: `2ⁿ` of them. Here the candidate is one number, and the number of candidates is the size of its range. That is why parameter searches reach inputs of thousands, where subset searches stop at twenty.

### The precise version

The depot problem. Houses are at whole-number positions on a road of a known length. Each house walks to the depot, and the cost is the total distance:

{{code: SRC-01/params.cpp region=best-depot}}

The outer loop is the parameter. The inner loop is the easy part: with the depot fixed, the cost is a sum of `|h − depot|`. The code keeps the cheapest cost *and* the position where it happens.

Here is what the program prints for the houses at `1, 2, 6, 9, 10`:

{{trace: SRC-01/params.trace.md}}

The table is the row of cards from the picture. The totals fall from 28 at position 0 down to 16 at position 6, and rise again. The best depot is at 6, with total walk 16. The final line of the trace is a lesson of its own. The program also tried only the positions where houses stand, and on 2,000 random roads it found the **same minimum**. That is a general move for parameter searches: if you can argue that the best value is always one of the numbers in the input, then you need to try only those, and a range of a million values shrinks to `n`.

### Example 1 · Fixing both ends of a block

A list of non-negative numbers is given, and the question is the **longest block of consecutive numbers whose sum is at most a limit**. The parameters are the two ends of the block: start and end. With both fixed, the sum is a single subtraction of prefix sums.

{{code: SRC-01/params.cpp region=longest-window}}

The array `prefix` holds running totals, so the block `a[start..end]` sums to `prefix[end + 1] − prefix[start]`. The two loops try every block, about `n²/2` candidates, each with one subtraction. For `n = 5000` that is about 12 million steps, which is quick.

For the numbers `3 1 4 1 5 9 2 6`, the trace shows how the answer grows with the limit:

| limit | longest block |
|---:|---:|
| 0 | 0 |
| 1 | 1 |
| 5 | 2 |
| 9 | 4 |
| 12 | 4 |
| 20 | 5 |
| 100 | 8 |

With limit 9 the best block is `3 1 4 1`, summing to 9. With limit 100 the whole array of 8 numbers fits. With limit 0 no block fits, and the answer is 0, because every number here is at least 1. The empty block is the correct answer to *no valid block*, and writing `best = 0` as the start value is safe here because zero really is the answer for the empty case ([[SRC-01.01]]).

The prefix-sum trick makes the *test* cost one step. That is [[SRC-01.02]]'s advice to make the test cheap, applied to a parameter search.

### Example 2 · The price that earns the most

Customers each have a most-they-will-pay value. You set one price `p`, and every customer whose value is at least `p` buys one item. What price earns the most money, and if several prices tie, which is the smallest?

The parameter is `p`. With `p` fixed, the revenue is `p` times the number of customers whose value is at least `p`. But the range of `p` can be a billion, and trying them all is too slow.

Here is the argument that shrinks the candidates. Suppose a price `p` is not equal to any customer's value. Raise it, a little at a time, until it hits the next value above. The set of customers who buy does not change, because nobody drops out until the price passes their value, but each sale now earns more. So the revenue went up. That means **the best price is always one of the customers' values**. Try each value as the price and no other.

There is a second small point. When several customers share a value, trying that value more than once is wasted work, though harmless. With the values sorted, the number who buy at the price `v[i]` is `n − i` if `i` is the first position holding that value. The practice problem at the end of this article asks for exactly this, so we leave the code for you to write.

The pattern to take away is the **two-stage argument**. First, argue that the best parameter belongs to a small set (here, the input values). Then loop over that set. Without the first step the search has a billion candidates, and with it only `n`.

### Example 3 · Parameters as a way of cutting a big search

Parameters can also appear *inside* another search. Imagine a problem where you must pick a subset of 30 items, which is too many for `2³⁰` subsets. But suppose that once you know **how many items of the first kind you take**, the remaining choice is easy. Then the real parameter is that count, and the search is a loop over a few values and not a search over a billion subsets.

The questions to ask are always the same:

- *If I knew this one number, what would be left?*
- *Is what is left easy, such as a sum, a sort, or a single pass?*
- *How many values can the number take, and can I shrink that set by an argument?*

If the answers are yes, yes and small, you have a parameter search. If you cannot find such a number, the next articles' tools apply: backtracking with pruning, dynamic programming, and greedy methods. This article's version is the simplest and the one to try first.

> [!why]
> **Why fixing one number can make a hard problem easy.** A problem is hard when many choices interact: change one, and the best value of another changes too. Fixing a parameter cuts one of the links. After you fix the depot, the walking distances of the houses are independent of each other: each house contributes its own `|h − depot|`, and you add them. The interaction hid in the depot, and by looping over it you moved the interaction into the outer loop, where it costs only a loop. The price of this trick is the loop over the parameter, which is the number of candidate values. That is why the range of the parameter, and the argument that shrinks it, are the heart of the method.

### What it costs

The cost is **the number of parameter values times the cost of the easy part**:

| Search | Candidates | Easy part | Total |
|---|---:|---:|---:|
| depot over a road of length `L` with `n` houses | `L` | `n` | `L × n` |
| depot, trying only house positions | `n` | `n` | `n²` |
| both ends of a block, prefix sums | `n²/2` | `1` | `n²/2` |
| price from the input values | `n` | `n` (or `1` after sorting) | `n²` or `n` |

For `L = 10⁶` and `n = 10³`, the first row is `10⁹`: too slow. The second row, for the same input, is `10⁶`: instant. The saving comes from the argument that houses are the only positions worth trying, so make that argument whenever the parameter's range is big.

The memory is tiny: the prefix array is the only extra storage.

### Where the picture breaks

The sliding depot is a good picture of the method. It differs from real parameter searches in four ways:

- **A road is one-dimensional.** A parameter may be a pair or a triple of numbers, and then the candidates multiply.
- **The totals fall and rise smoothly.** Not every parameter gives a nice shape. Some costs jump around, and then there is no shortcut but to try all of them (some shapes allow a binary search, which is a later topic).
- **You can see the road.** In a program the range of the parameter is an assumption that you must check from the statement. A depot may be allowed only at some positions.
- **Houses are at whole numbers.** If positions are real numbers, the parameter has no list of values to try, and the method needs a different argument.

### Common mistakes

> [!watch]
> **A range that misses the best value.** Symptom: the answer is slightly too large, or wrong for tiny inputs. Cause: the loop starts at 1 when position 0 is legal, or stops one before the end. Fix: write the first and last legal parameter on paper and make sure the loop reaches them.

> [!watch]
> **Skipping the argument for the candidate set.** Symptom: a loop over `10⁹` values and a time limit. Cause: not asking whether only values from the input matter. Fix: before looping over a big range, ask whether the best parameter must be one of the given numbers.

> [!watch]
> **Trusting the argument without testing it.** Symptom: wrong answers on rare inputs. Cause: an exchange argument with a gap, such as a missing tie case. Fix: compare the small-candidate version with the full-range loop on small random inputs, as the depot program does ([[SRC-01.07]]).

> [!watch]
> `int` **for a cost or revenue.** Symptom: negative or small totals. Cause: a price up to `10⁹` times up to `2·10⁵` customers does not fit 32 bits. Fix: `long long` for every total ([[LNG-04.03]]).

> [!watch]
> **Ties broken the wrong way.** Symptom: the maximum is right and the printed parameter is not. Cause: `>=` replaces an earlier equal candidate when the problem wants the smallest. Fix: loop in increasing order and use a strict `>` when you want the first best.

> [!watch]
> **Recomputing the easy part from scratch.** Symptom: a loop that is `n` times slower than it should be. Cause: summing `a[start..end]` again for each block. Fix: prefix sums, or carry the sum as the parameter moves by one step.

> [!watch]
> **Looping over a value that is already fixed.** Symptom: three loops for `a + b + c = 1000`, a billion steps. Cause: when `a` and `b` are chosen, `c` can only be `1000 − a − b`. Fix: compute it and test whether it is allowed. That leaves about 500,000 pairs.

### Check yourself

1. **Q1:** What is the parameter in the depot problem, and what becomes easy once it is fixed?

<details class="answer">
<summary>Show answer</summary>

The depot position. With it fixed, the cost is the sum of each house's distance to it, which is a plain loop.

</details>

2. **Q2:** For the houses at `1, 2, 6, 9, 10`, what are the best depot position and the total walk?

<details class="answer">
<summary>Show answer</summary>

Place the depot at 6 for a total of `5 + 4 + 0 + 3 + 4 = 16`. The houses at 1 and 10 contribute at least 9 between them, and those at 2 and 9 contribute at least 7. Position 6 reaches both lower bounds and gives the middle house zero distance, so no other position can improve the total.

</details>

3. **Q3:** Why can the best price be restricted to the customers' values?

<details class="answer">
<summary>Show answer</summary>

Between two neighbouring values the set of buyers does not change, so raising the price to the next value earns more from the same buyers. The best price is then at a value, never strictly between.

</details>

4. **Q4:** How many candidates does the two-end block search try for `n = 1000`, and what does each cost?

<details class="answer">
<summary>Show answer</summary>

About `n²/2 = 500,000` blocks, each costing one subtraction of prefix sums.

</details>

5. **Q5:** When the best parameter is one of the input numbers, what does the search cost fall to?

<details class="answer">
<summary>Show answer</summary>

From `range × easy part` to `n × easy part`, because only the `n` input values need to be tried.

</details>

6. **Q6:** How many pairs `(a, b)` do you try for `a + b + c = 100` with numbers from 0 on?

<details class="answer">
<summary>Answer</summary>

5151. For `a = 0` there are 101 values of `b`, for `a = 1` there are 100, and so on: `101 · 102 / 2`.

</details>

### Variants and extensions

- **Two parameters.** Fix both and the candidates multiply. Keep the argument handy for shrinking each range.
- **Binary search on the parameter.** If the cost only goes down and then up (or the answer is a yes/no that flips once), you can find the best value in `log` steps (a later topic).
- **Median.** For the depot on a line, the best position is a middle house (the median), a fact you can discover by looking at the table and then prove.
- **Parameter and a greedy rest.** Fix a number, then let a greedy rule finish the job. This often turns a hard problem into an easy one.
- **Circular roads.** Fix where the cut goes and treat the circle as a line.
- **Meet in the middle.** Fix half of the choices, tabulate them, and combine (a later topic).

### What to practise next

- **Drill 1:** compute the depot table by hand for three houses and check against the program.
- **Drill 2:** write the price search for a list of customer values, and test it against a loop over every integer price on small inputs.
- **Drill 3:** find a second problem in your notes where the best parameter must be one of the input values, and write the argument in two sentences.

### Quick recap

- Fix one number that makes the rest easy, try every value, keep the best.
- The cost is the number of parameter values times the cost of the easy part.
- Shrink the candidate set with an argument: often the best value is one of the input numbers.
- Make the easy part cheap with prefix sums or a carried total.
- Check the range ends, the tie rule and the integer sizes.
- Compare the shrunk search with the full one on small random inputs.
