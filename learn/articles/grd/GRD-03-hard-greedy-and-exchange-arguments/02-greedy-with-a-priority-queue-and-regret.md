---
id: GRD-03.02
title: "Greedy with a priority queue and \"regret\""
level: L8
hard: false
prereqs: [GRD-03.01]
cues: ["greedy with regret", "priority queue greedy", "stock trading", "undo a choice", "min heap"]
---

> [!story] The fruit trader
> A trader may buy or sell one crate of fruit per day, and can store as many as they like. The prices for the next days are known: 1, 2, 10. On day 2 the trader could sell the crate from day 1 with a profit of 1. But waiting for day 3 brings 9.
>
> Deciding early is a risk, waiting forever is a DP over all possible stocks. There is a third way. The trader sells on day 2 and writes a slip: "This sale may be moved to another day, against a payment of 2." If a better price comes, the slip is used. The decision was made early, but it can be corrected.

### The picture: a slip that takes back a sale

> [!picture] Every sale leaves a slip behind
> Using the slip has the same effect as if the crate had been kept.
>
> | In the market | In the program |
> |---|---|
> | a crate in the store, bought for `c` | the number `c` in a min-heap |
> | selling it for `p` | take `c` out, add `p − c` to the profit |
> | the slip | the number `p`, put into the heap |
> | moving the sale to a day with price `q` | take `p` out, add `q − p` |
> | the two profits together | `(p − c) + (q − p) = q − c` |

![Two small profits add up to the profit of one better sale](img/regret.svg)

### The idea in plain words

A **regret greedy** always makes the choice that is best now. With it, it stores the exact price of changing its mind. Later choices are made from two kinds of offers: new ones, and offers to undo an old one. The heap does not even need to know which kind it returns.

### A tiny example by hand

The prices are 1, 2, 10.

{{trace: GRD-03/regret.trace.md}}

| day | heap before | action | heap after | profit |
|:---:|:---|:---|:---|:---:|
| price 1 | empty | store 1 | 1 | 0 |
| price 2 | 1 | sell: +1; slip 2; store 2 | 2, 2 | 1 |
| price 10 | 2, 2 | take a 2: +8; slip 10; store 10 | 2, 10, 10 | 9 |

> [!pause] Predict first
> After day 2 the heap holds the number 2 twice. What do the two copies stand for?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One is the slip: "the sale of day 2 may be taken back". The other is the offer of day 2: "buy a crate for 2". Both let you gain `q − 2` when the price is `q`.
>
> </details>

The total is 9: buy at 1, sell at 10, do nothing on day 2. The program never went back; it only added `1 + 8`.

### The precise version

For each price `p`, in the order of the days:

1. If the smallest number `c` in the heap is below `p`: remove it, add `p − c` to the profit, and insert `p` as a slip.
2. Insert `p` as an offer to buy.

{{code: GRD-03/regret.teach.cpp region=solve}}

**What the slip means for day `p`.** A day can have one of three roles: buy, sell or nothing. Suppose day `p` was a sale. Removing the first copy of `p` from the heap turns it into "nothing". Removing the second one as well turns it into "buy". Each step is worth the same amount `p`. That is why two equal numbers are enough and no labels are needed.

### Why it works

**In one breath.** The heap always contains the cheapest way to get one more crate, whether by buying it or by not selling it.

**In more detail.** Look at the days so far and let `F(s)` be the largest profit if exactly `s` crates are in store at the end. Giving up one more unit of profit for one more crate costs `F(s) − F(s + 1)`. The claim is: the numbers in the heap, from small to large, are exactly these costs, and the profit variable is `F(0)`.

It holds before the first day: `F(0) = 0`, and no crate can be had.

Now a day with price `p` comes. For a final store of `s` there are three possibilities: do nothing, `F(s)`; buy, `F(s − 1) − p`; sell, `F(s + 1) + p`. The first and second possibility together add one new way to get a crate, at cost `p`. The third allows us to reach store `s` from store `s + 1`: it lowers the level by one and pays `p`. In terms of the costs, `p` is inserted **twice** into the sorted list and then the smallest number is removed, with the profit going up by `p` minus that number.

The program does the same. If the smallest `c` is below `p`, it removes `c`, inserts `p` twice and earns `p − c`. If not, then `p` itself would be the smallest: inserting it twice and removing it once is the same as inserting it once, with profit 0. ✓

The costs stay sorted from small to large, so `F` keeps its bowl shape. This **convexity** is the real reason why a greedy choice is safe here.

**Check on the tiny example.** After day 2, the profit is 1 and the costs are 2, 2. So one crate in store means a profit of `1 − 2 = −1`: buy at 1, do nothing on day 2. ✓

### What it costs

Each day needs at most three heap operations: `O(n log n)` in total, with at most `2n` numbers in the heap. The DP over all stocks would need `O(n²)`. For `n = 3·10^5` this is the difference between a tenth of a second and a quarter of an hour.

The profit can reach `n/2` times the largest price, so use 64 bits.

### Example problem E1: the fruit trader

> **Problem.** For each of `n` days a price is known. Per day you may buy one crate, sell one from the store, or do nothing. Print the largest profit with an empty store at the end.
>
> Limits in the local tests: `n ≤ 12`.
>
> Example: `1 2 10` gives `9`, and `10 5 4 7 9 12 6 2 10 9` gives `23`.

**From first reading to a plan.** "One per day" couples the days: a day used for selling cannot be used for buying. A simple greedy pairing of low and high days gets stuck exactly there. That is the sign for regret.

**Testing.** The comparison is the DP over days and stock. Falling prices must give 0. Equal prices must give 0 as well.

{{code: GRD-03/regret.contest.cpp region=snippet}}

### A second pattern: choose k elements, no two neighbours

Given a row of numbers, choose exactly `k` that are not next to each other, with the largest sum. Take `5 6 5 1` with `k = 2`.

The largest number is 6. Taking it blocks both fives. The best plan is `5 + 5 = 10`. How can the choice of 6 be corrected?

After taking 6, replace it and both neighbours by **one** new element with the value `5 + 5 − 6 = 4`. Choosing the new element means: give the 6 back and take both neighbours. The row is now `4 1`. The second choice is 4, and the total is `6 + 4 = 10`. ✓

The count is right too: each choice, new or old, adds exactly one element to the plan. A doubly linked list gives the neighbours, a heap the largest value, and marks show which elements are gone. The cost is `O(n log n)`.

> [!pause] Quick check
> Same row, `k = 1`. Does the correction do any harm?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. The answer after the first choice is 6. The replacement element is only an offer that is never used.
>
> </details>

### How to find the right slip

1. Write down what the greedy step gains now: `gain`.
2. Ask what a later, better plan would look like. Which decision does it reverse?
3. Compute the gain of that later plan compared with the start.
4. The slip's value is the difference: (gain of the better plan) − `gain`.
5. Check that using the slip leaves a situation that the program can handle, with new slips if needed.
6. Compare with brute force. A forgotten kind of correction appears on small random inputs.

The deeper reason is a flow network: each greedy step is an augmenting path in [[GR-13.01]], and the slip is its reverse arc. If the slip becomes complicated, build the network for small cases and compare.

### Relation to the slope trick

The heap here stores the slopes of the function `F`, and each day changes the function by a simple rule. "Make a sequence non-decreasing with the smallest total change" uses the same picture with a max-heap: [[DP-10]] treats it in detail.

### Where the picture breaks

> [!picture] Where the trader's slips stop working
> The slip is exact only because one correction is enough at each step.
>
> | The picture suggests | What is true |
> |---|---|
> | any decision can be bought back | only if the correction has a price that does not depend on later decisions |
> | a fee for each sale is a small change | with a fee `f` per sale, the slip must refund it: insert `p − f` for the slip and `p` for the offer |
> | at most `k` sales is the same problem | the heap has no counter; use DP or the Lagrangian trick |
> | the slips tell you the days | they give the profit; to list the days, store the day with each number |

### Mistakes and misconceptions

> [!watch] Inserting the price only once after a sale
> For `1, 2, 10, 11` the best profit is 18: buy at 1 and 2, sell at 10 and 11. With one copy of 2, the heap after day 3 is only `10`. On day 4 the gain is 1, and the total is 10.

> [!watch] Selling only when it is the last chance
> "Wait for the maximum" works for one crate. With several crates, the days after the maximum matter too, and you do not know which crate should wait. The slips avoid the question.

> [!watch] Using a max-heap
> The best gain at price `p` comes from the **smallest** stored number. With a max-heap on `1, 2, 10`, day 3 may still work, but on `5, 1, 7` the program sells the crate that cost 5 and earns 2 instead of 6.

> [!watch] Pushing a slip without a sale
> On a day without a sale only the offer is inserted. With two copies, the heap allows the same day to be used twice: `1, 3, 3` would then earn 4 instead of 2.

> [!watch] Counting a slip as a second transaction
> Selling through a slip is still one sale: the earlier one never happened. If the task asks for the fewest trades with the largest profit, prefer slips over offers when the numbers are equal, and count only real sales.

> [!watch] Trusting an invented slip without a proof
> "Take the best and store the difference to the second best" often misses corrections that involve three elements. Test with brute force up to `n = 10`.

> [!watch] Forgetting borders in the second pattern
> If the largest element is at the edge of the row, there is only one neighbour. Then the element and its neighbour must be removed without a replacement, or the missing neighbour gets the value minus infinity.

### Check yourself

**1. Compute by hand.** What is the profit for the prices `3, 1, 4`?

<details class="answer">
<summary>Answer</summary>

3. Day 1 stores 3. Day 2 finds no gain and stores 1. Day 3 takes the 1 and gains 3.

</details>

**2. Compute by hand.** Trace `1, 2, 10, 11`.

<details class="answer">
<summary>Answer</summary>

Profit 0, then 1, then `1 + 8 = 9` with the heap `2, 10, 10`. On day 4: take the 2, gain 9, total 18. ✓

</details>

**3. True or false.** A slip and an offer with the same number may be exchanged.

<details class="answer">
<summary>Answer</summary>

True. Taking the first copy turns a sale into nothing, taking the second turns nothing into a purchase. The profit changes by the same amount.

</details>

**4. Find the bug.** The program writes `if (bought.top() <= p)`.

<details class="answer">
<summary>Answer</summary>

With equality the gain is 0, so the profit is right. But it adds useless work and fake trades. If trades are counted, the result is wrong.

</details>

**5. What changes if.** you start with 2 crates in store that cost nothing?

<details class="answer">
<summary>Answer</summary>

Put two zeros into the heap at the start. They are the cheapest offers and will be sold on the best days.

</details>

**6. Explain it back.** Why does `(p − c) + (q − p)` equal the profit of a sale that never happened on day `p`?

<details class="answer">
<summary>Answer</summary>

The `p` cancels. What is left, `q − c`, is the profit of buying for `c` and selling for `q`. Day `p` no longer appears in it.

</details>

### Change one thing

You must do exactly one job per hour, each job has a last hour, and a job that is not done costs a fine. Predict how regret helps.

Accept each job when its last hour comes. If there are more accepted jobs than hours, take back the one with the smallest fine. The slip's price is the fine itself. This is the method of [[GRD-03.06]].

### Quick recap

- Decide now, and store the exact price of undoing the decision.
- For the trader: after a sale at `p`, insert `p` twice.
- The heap holds the costs of one more crate; the proof uses convexity.
- For "`k` elements, no neighbours": replace three elements by `left + right − middle`.
- Test every invented slip against brute force.
