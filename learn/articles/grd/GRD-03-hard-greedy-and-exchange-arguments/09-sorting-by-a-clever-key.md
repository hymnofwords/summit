---
id: GRD-03.09
title: "Sorting by a clever key"
level: L8
hard: false
prereqs: [GRD-03.08]
cues: ["custom comparator", "sort by ratio", "largest concatenation", "weighted completion time", "transitivity"]
---

> [!story] The banner cards
> A child has cards with the numbers 3, 30 and 34 and wants to lay them side by side, so that the banner shows the largest possible number. Sorting the cards as numbers gives `34 30 3`, so `34303`. Sorting them as words gives the same. But `34 3 30` gives `34330`, and that is larger.
>
> What is the right order? Instead of guessing a rule for all cards, look at only **two** of them. For two cards there are two possibilities, and you can try both. If the answers for pairs fit together, a sort does the rest.

### The picture: try both orders of two neighbours

> [!picture] Two cards, two ways
> Take two neighbouring cards. Swap them, and keep the better way. Everything to the left and right stays as it is.
>
> | With the cards | In the program |
> |---|---|
> | two neighbouring cards | two adjacent items `x` and `y` |
> | reading both ways | `x + y` and `y + x` as strings |
> | keeping the better one | the comparator |
> | no swap helps any more | the sorted order |
> | "3 before 30, 34 before 3, so 34 before 30" | transitivity |

![The comparison of pairs must fit together to one order](img/clever.svg)

### The idea in plain words

Many "best order" problems have a cost in which swapping two **neighbours** changes only the part that belongs to these two. Compute both orders of a pair, compare, and bring the inequality into a form in which each side speaks about one item only. That expression is the **key** to sort by.

### A tiny example by hand

{{trace: GRD-03/clever.trace.md}}

`330 > 303`, so 3 comes before 30.

> [!pause] Predict first
> How do 3 and 34 compare?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `334` against `343`. The second is larger, so 34 comes before 3. Together with the first result, the order is 34, 3, 30.
>
> </details>

The banner is `34330`. Trying all six orders confirms it.

### The precise version

**Cards.** Put `x` before `y` if `xy > yx`, where `xy` means written one after the other.

{{code: GRD-03/clever.teach.cpp region=solve}}

The strings `x + y` and `y + x` have the same length, so comparing them as strings is the same as comparing them as numbers.

**The recipe for your own problems:**

1. Write the total cost of an order.
2. Take two neighbours `x`, `y`, with everything before and after fixed. Write the cost of "x then y" and "y then x".
3. Cancel all equal terms.
4. Rearrange so that one side contains only values of `x`, the other only values of `y`.
5. If step 4 works, sort by that key. If not, check whether the comparison is **transitive** before you use it.

### Why it works

**In one breath.** Any order that is not sorted by the comparison has two neighbours in the wrong order, and swapping them does not hurt.

**In more detail.** Take an optimal order. If two neighbours `x`, `y` stand in the wrong order, swap them. By the comparison the result is at least as good. Each swap removes one wrong pair, so after a limited number of swaps no neighbours are in the wrong order. If the comparison is transitive, then **all** pairs are in the right order, and the list is the sorted one. It is optimal, because no swap made it worse.

**Why transitivity is needed.** If `x` comes before `y`, `y` before `z` and `z` before `x`, then "sorted" has no meaning. A list may have all neighbours in the right order and still not be the best. `std::sort` may even read outside the array with such a comparator.

**For the cards it holds.** Regard `x` as a number with `a` digits and `y` with `b` digits. Then `xy > yx` means `x·10^b + y > y·10^a + x`, which is `x·(10^b − 1) > y·(10^a − 1)`. Divide by both brackets: `x/(10^a − 1) > y/(10^b − 1)`. Each side depends on one card only. So it is a sort by a key, and transitivity is automatic. The key of `x` is the decimal fraction `0.xxxx…`: 3 becomes `0.333…`, 30 becomes `0.3030…`, 34 becomes `0.3434…`.

**Check on the tiny example.** `0.3434… > 0.3333… > 0.3030…` ✓

### What it costs

`O(n log n)` comparisons. Each builds two strings of length up to `2L`, so `O(n log n · L)` in total. For 10^5 numbers with up to 9 digits that is a fraction of a second. If the strings are long, compare letter by letter without building new strings.

### Example problem E1: the banner

> **Problem.** Given non-negative numbers, arrange them so that the number written on the banner is the largest possible.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: `3 30 34` gives `34330`.

**From first reading to a plan.** All cards are used, only the order is free, and there are `n!` orders. Ask what happens when two neighbours are swapped.

**Testing.** All permutations are compared. Equal numbers must be in the tests, because comparators often fail there.

{{code: GRD-03/clever.contest.cpp region=snippet}}

### Four famous keys

**Waiting customers.** Job `i` takes `t_i` minutes, and each minute of waiting until it is done costs `w_i`. For two neighbours that start at time 0:

- `x` first: `w_x·t_x + w_y·(t_x + t_y)`
- `y` first: `w_y·t_y + w_x·(t_x + t_y)`

Cancel `w_x·t_x` and `w_y·t_y`. What is left is `w_y·t_x` against `w_x·t_y`. So `x` goes first if `t_x/w_x < t_y/w_y`: short and important jobs first. In code, compare `t_x·w_y < t_y·w_x` with 64-bit numbers and without division. The start time adds the same amount to both, so it cancels too.

**A tower of carriers.** Each person has a weight `w` and a strength `s`. The risk of a person is the weight above them minus their strength. Make the largest risk as small as possible. Swapping neighbours leads to the key `w + s`: the largest sum stands at the bottom.

**Fights with recovery.** A fight costs `a` health points and then gives `b` back. The health must never fall below 0. First do all fights with `b ≥ a`, in rising order of `a`. Then do those with `b < a`, in **falling** order of `b`. The second rule is the first one read backwards in time.

**Two machines.** Each piece needs `a` minutes on machine 1 and then `b` on machine 2. For the shortest total time, Johnson's rule says: `x` before `y` if `min(a_x, b_y) < min(b_x, a_y)`. This comparison is not transitive when values are equal. The safe version uses groups: first the pieces with `a < b`, in rising order of `a`; then the others, in falling order of `b`.

> [!pause] Quick check
> Waiting customers with (t, w) = (3, 1), (1, 1) and (2, 4). What order is best?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The quotients are 3, 1 and 0.5. So the third, the second, the first.
>
> </details>

### Often a DP follows

If you may also **choose** which items to take, the key gives the order in which the chosen ones appear. So sort all items by the key and run a knapsack over the sorted list. For the tower: sort by `w + s`, then `dp[j]` is the smallest total weight of a tower with `j` persons. Without the sort, the DP would depend on the order and give wrong results.

### Where the picture breaks

> [!picture] Where the cards differ
> Swapping two neighbours must not change the cost of the others.
>
> | The picture suggests | What is true |
> |---|---|
> | every ordering problem can be solved by pairs | if the cost depends on distant neighbours, as in the travelling salesman problem, no key exists |
> | the best order of two is also right with a third between them | only if the comparison is transitive |
> | all cards must be used | if you may choose, sort first and then use DP |
> | a comparator may use any rule | `std::sort` requires a strict weak ordering |

### Mistakes and misconceptions

> [!watch] Sorting the strings in falling order
> For 3 and 30, `"30" > "3"` as strings, so the program prints `303` instead of `330`.

> [!watch] Using `>=` in the comparator
> For two equal cards, `x + y >= y + x` is true both ways. A comparator must return false for equal elements. With `>=`, `std::sort` may run out of the array. In debug mode the library reports an invalid comparator.

> [!watch] Comparing fractions as `double`
> `t_x/w_x` and `t_y/w_y` may differ only in the 17th digit, or be equal and still compare as different. Multiply crosswise in integers. With values up to `10^9` the products fit into 64 bits.

> [!watch] Dividing by zero
> With `w = 0`, the quotient does not exist. The cross product handles it: `t_x·w_y < t_y·0` is false, so such a job goes to the end. Two jobs with `w = 0` compare as equal. A job with `t = 0` **and** `w = 0` is "equal" to everything, which breaks transitivity, so remove it first.

> [!watch] Printing `00` when all cards are zero
> The cards 0 and 0 give `00`. The largest number is `0`. Treat a banner that begins with 0 separately.

> [!watch] Testing the comparator only on pairs
> Johnson's direct comparison is right for pairs and can fail in a sort. Check all triples with small values: if `x < y` and `y < z`, then `x < z`. The same must hold for "equal".

> [!watch] Using the key of one problem for another
> The key `t/w` belongs to the **sum** of weighted waiting times. For the largest lateness the key is the deadline. Derive the key each time; it takes three lines.

### Check yourself

**1. Compute by hand.** The cards 9, 91, 90. What is the banner?

<details class="answer">
<summary>Answer</summary>

`99190`. Compare: `991 > 919`, `990 > 909`, `9190 > 9091`. So the order is 9, 91, 90.

</details>

**2. Compute by hand.** Customers (t, w): (2, 1) and (3, 2). Who goes first, and what are the two costs?

<details class="answer">
<summary>Answer</summary>

The second. With the first one first: `2·1 + 5·2 = 12`. With the second first: `3·2 + 5·1 = 11`. The keys are 2 and 1.5.

</details>

**3. True or false.** If no swap of neighbours improves an order, the order is optimal.

<details class="answer">
<summary>Answer</summary>

Only if the comparison is transitive. Otherwise the order can be a dead end from which only a larger change helps.

</details>

**4. Find the bug.** The comparator is `return stoll(x + y) > stoll(y + x);` for numbers of up to 18 digits.

<details class="answer">
<summary>Answer</summary>

The joined number can have 36 digits and does not fit into `long long`; `stoll` throws an exception. Compare the strings.

</details>

**5. What changes if.** you want the **smallest** number on the banner?

<details class="answer">
<summary>Answer</summary>

Turn the comparison round: `x + y < y + x`. Leading zeros may then appear. If the first card must not be 0, choose the best nonzero first card separately.

</details>

**6. Explain it back.** Why does step 4 of the recipe make transitivity automatic?

<details class="answer">
<summary>Answer</summary>

Then each item has its own number, and items are compared by these numbers. The order of numbers is transitive.

</details>

### Change one thing

Customers as before, but the shop pays only for the **last** minute at which anyone waits. Predict the best order.

Any order. The last customer always finishes after the sum of all `t`. When you swap two neighbours, nothing changes. If the two sides of the comparison are always equal, the order does not matter.

Now let the shop pay for the last minute only, but give each customer a deadline as well. The largest delay past a deadline should be small. Swapping neighbours gives the deadline as the key, as in [[GRD-03.01]]. The same three lines of work lead to a different key, because the cost is different.

### Quick recap

- Compare two neighbours in both orders and cancel the common terms.
- If each side ends up with one item, you have a sort key.
- Otherwise, prove transitivity or regroup.
- Compare in integers, strictly, and test with equal items.
- If you may also choose the items: sort by the key, then DP.
