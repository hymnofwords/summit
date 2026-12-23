---
id: GR-12.08
title: "Shortest paths over remainders"
level: L6
hard: false
prereqs: [GR-12.05, GR-04.01]
cues: ["which amounts can be paid", "unlimited coins, huge target", "largest amount that cannot be paid", "Frobenius", "smallest multiple made of given digits", "remainder as a state"]
---

> [!story] The country with odd coins
> A country has coins of 6, 9 and 20 crowns, and every shop has as many of each as it needs. A customer asks: can I pay exactly 43? Another asks for 1,000,000,000,007.
>
> A table with one entry per amount answers the first question ([[DP-01.03]]). For the second it would need a trillion entries. But the coins are small. A world made of steps of 6, 9 and 20 repeats itself, and the repeating part is tiny.

### The picture

> [!picture] A clock with six hours
> Take the smallest coin, 6, and wind the number line around a clock with six hours. All amounts with the same remainder sit on the same hour. Paying a coin moves the hand. Paying a 6 goes round once and ends on the same hour.
>
> | On the clock | In the program |
> |---|---|
> | an hour | a remainder modulo `coins[0]` |
> | paying a coin of value `c` | an edge from `r` to `(r + c) % m` with length `c` |
> | the cheapest amount that reaches an hour | `first[r]`, a shortest distance |
> | extra rounds with the smallest coin | every later amount with this remainder works too |

![Remainders modulo 6 as places on a clock, with the coins 9 and 20 as moves](img/residue.svg)

### The idea in plain words

If you can pay 26, you can also pay 32, 38, 44 and so on, by adding coins of 6. So for each remainder there is one number that matters: the **smallest** payable amount with that remainder. Everything below it fails, and everything above it, in steps of 6, works.

Finding six smallest amounts is a shortest path problem. The places are the remainders, the roads are the coins, and the length of a road is the value of the coin.

### A tiny example by hand

Coins 6, 9 and 20, clock modulo 6. Start at remainder 0 with the amount 0.

| remainder | smallest payable amount | how |
|:---:|:---:|---|
| 0 | 0 | nothing |
| 3 | 9 | 9 |
| 2 | 20 | 20 |
| 5 | 29 | 20 + 9 |
| 4 | 40 | 20 + 20 |
| 1 | 49 | 20 + 20 + 9 |

Can you pay 43? Its remainder is 1, and the first payable amount there is 49. So no. 44 has the remainder 2, and `44 ≥ 20`: yes, `20 + 4 · 6`. And 1,000,000,000,007 has the remainder 5, far above 29: yes.

> [!pause] What is the largest amount that cannot be paid?
>
> <details class="answer">
> <summary>Answer</summary>
>
> In each class the last failure is one round below the first success: `first[r] - 6`. The largest first success is 49, so the answer is 43.
>
> </details>

### The precise version

Let `m = coins[0]`. The graph has the vertices `0 … m-1`. For each vertex `r` and each coin `c`, there is an edge to `(r + c) mod m` with length `c`. Then `first[r]` is the shortest distance from 0 to `r`. An amount `x` is payable exactly when `first[x mod m] ≤ x`.

{{code: GR-12/residue.main.cpp region=residue}}

### Why it works

**Every walk is a payment.** A walk from 0 to `r` uses some coins. Its length is their sum, and the sum has the remainder `r`. So the length is a payable amount in the class of `r`.

**Every payment is a walk.** Pay the coins in any order. Each coin follows its edge, and the total length is the amount.

So the shortest distance is the smallest payable amount with that remainder. If `x` is payable, then `first[r] ≤ x`, since `first[r]` is the smallest. If `first[r] ≤ x`, then `x - first[r]` is a multiple of `m`, and that many coins of value `m` fill the gap.

**Why Dijkstra?** All lengths are positive ([[GR-04.01]]). An amount is a real number of crowns, so shorter walks are found first.

**In one breath.** One coin makes the problem periodic, and Dijkstra finds where each period starts.

### What it costs

The graph has `m` vertices and `m · k` edges for `k` coins. Dijkstra costs `O(m k log m)`. The size of the question does not matter, and each question takes one lookup. Choose the smallest coin as `m`, since any coin would be right. For a smallest coin of 50,000 and 5,000 coins this naive bound is 250 million edges, which is heavy. Then a version without a heap helps: process the coins one after the other, and for each coin walk around the circles that it forms on the clock, two rounds per circle. This costs `O(m k)`.

### Example problem E1: gaps in the price list

> **Problem.** Given coin values with greatest common divisor 1, print the largest amount that cannot be paid and how many amounts cannot be paid.
>
> Example: `5 7` gives 23 and 12.

**From first reading to a plan.** In the class of `r`, the failing amounts are `r, r + m, …` up to `first[r] - m`. That is `first[r] / m` numbers, rounded down. Add over all classes. The largest failure overall is the maximum of `first[r] - m`.

{{code: GR-12/residue.main.cpp region=gaps}}

**A check with a formula.** For exactly two coins `a` and `b` without a common divisor, the largest failure is `ab - a - b`, and the number of failures is `(a-1)(b-1)/2`. For 5 and 7: `35 - 12 = 23` and `4 · 6 / 2 = 12` ✓. This is the **Frobenius coin problem**. [[NT-04.02]] shows where the formula comes from. For three or more coins there is no such formula, and the clock is the standard method.

If the coins share a divisor `g > 1`, some hours are never reached. Then infinitely many amounts fail, and the function returns -1.

### Worked example: the smallest multiple with given digits

> **Problem.** Find the smallest positive multiple of `m` that uses only the digits from a given set.

For `m = 7` and the digits 0 and 1 the answer is 1001.

Here too the remainder is the state, but the step is different. Appending the digit `d` to a number with the remainder `r` gives the remainder `(10 r + d) mod m`. All steps have the same length, one digit. A number with fewer digits is smaller, so breadth-first search is right. Within the same length, the smaller first digit wins, and the queue keeps this order if you try the digits from small to large.

{{code: GR-12/residue.main.cpp region=digits}}

> [!pause] Why is it enough to keep the first number that reaches a remainder?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two numbers with the same remainder have the same future: the same digits appended to both lead to the same remainders. The first one is the smaller one and stays smaller after appending. So the second can be thrown away.
>
> </details>

The search has at most `m` states. So either there is an answer with at most `m` digits, or there is none. The number itself may have thousands of digits. That is why the program stores parents and never the number.

### A third example: from the book of olympiad tasks

*Looking for a Challenge?* contains the task **Sums**: a set of up to 5,000 numbers of at most 50,000 and 10,000 questions of up to a billion ([[book:LFC1:11|LFC1, printed p. 235]]). The authors remark that number theory is not needed: "find distances in a graph" is the whole idea. Many contestants know the coin table and stop there. The jump is to ask what repeats.

You will meet the same jump in other clothes:

- **Lifts and stairs.** From floor 1 you may go up by `a`, `b` or `c` floors. How many of `10^18` floors can be reached? For each class, count `(H - first[r]) / m + 1`.
- **Exactly the total `T` on roads.** You may walk to and fro on one road of length `w`. Then `2w` is the smallest coin, and the state is (town, time modulo `2w`).
- **The smallest digit sum of a multiple of `m`.** Two moves: add 1 costs 1, multiply by 10 costs 0. That is a 0-1 BFS over remainders ([[GR-03.02]]).

### How to recognise it

Three signs appear together. A target is far too large for a table. The steps may be used without limit. And one step, or a pair of steps, returns to the same class. Then choose the smallest modulus, and ask for the smallest value that reaches each class.

The method also has a counterpart for maximums. "The largest total of at most `T`, with unlimited items of one small weight" can be handled by a table of `w` classes. For each class store the best value, and pay a fee for each full round.

### Where the picture breaks

> [!picture] Where the clock misleads
>
> | The picture suggests | What is true |
> |---|---|
> | every hour is reached | only if the greatest common divisor of all coins is 1 |
> | a coin may be used as often as you like | with limited coins the clock no longer works, since "add another 6" may be impossible |
> | the hand's position tells the amount | it tells only the remainder; the distance tells the amount |

### Mistakes and misconceptions

> [!watch] Breadth-first search for coins
> The coins are 5, 6 and 17. For the remainder 2 modulo 5, BFS finds one coin first: 17. Two coins give less: `6 + 6 = 12`. BFS counts coins, but you want the smallest **amount**. Use Dijkstra with the coin values as weights. BFS is right only for the digit problem.

> [!watch] A clock from the largest coin
> With the coins 3 and 100, a clock of 100 hours has 100 vertices, and a clock of 3 hours has only 3. The answer is the same, so no test shows the difference except a slow one. Every coin works as the clock. Choose the smallest.

> [!watch] Subtracting from an infinite first amount
> For the coins 6 and 9, the remainder 1 can never be reached. Its first amount is a huge marker, and `first[1] - m` is a huge number too. "Largest amount that cannot be paid" is then nonsense: there are infinitely many. Test every class for the marker first.

> [!watch] Leading zeros
> In the digit problem a number may not start with 0. Start only with digits from 1 to 9, but allow 0 later.

> [!watch] The answer 0
> 0 is a multiple of everything. If the task asks for a **positive** multiple, remainder 0 must not count as reached at the start.

> [!watch] Storing the numbers themselves
> The smallest multiple may have as many digits as `m`. Neither `long long` nor strings in every state will do. Store the parent and the digit.

> [!watch] Overflow of the infinity value
> `first[r] + c` with `first[r] = LLONG_MAX` overflows. Use a quarter of the maximum, or skip unreached vertices.

### Check yourself

**1. Compute by hand.** Coins 3 and 5. What are the first payable amounts for the remainders 0, 1 and 2?

<details class="answer">
<summary>Answer</summary>

0, 10 and 5. The largest failure is `10 - 3 = 7`, and `3·5 - 3 - 5 = 7` ✓.

</details>

**2. Predict.** One of the coins is 1. What happens?

<details class="answer">
<summary>Answer</summary>

The clock has one hour, and `first[0] = 0`. Every amount is payable. The largest failure is reported as -1, which here means that there is none.

</details>

**3. Explain it back.** Why is one lookup enough for an amount of `10^18`?

<details class="answer">
<summary>Answer</summary>

In its class everything from `first[r]` on is payable. So a comparison with this one number decides.

</details>

**4. Find the bug.** For the coins 4 and 6 a program prints 2 as the largest failure.

<details class="answer">
<summary>Answer</summary>

All odd amounts fail, so there is no largest one. The remainders 1 and 3 are unreachable, and the program skipped them silently.

</details>

**5. True or false.** The smallest multiple of 12 with the digit 5 alone has at most 12 digits.

<details class="answer">
<summary>Answer</summary>

There is none at all: a number that ends in 5 is odd. If there were one, it would have at most 12 digits, so the search may stop after all remainders were seen.

</details>

**6. What changes if.** you want to know how many payable amounts are at most `H`?

<details class="answer">
<summary>Answer</summary>

For each class with `first[r] ≤ H` add `(H - first[r]) / m + 1`.

</details>

**7. Estimate.** The smallest coin is 10,000 and there are 100 coins. How large is the graph?

<details class="answer">
<summary>Answer</summary>

10,000 vertices, one for each remainder, and `10,000 · 100` edges, one million. Dijkstra needs a fraction of a second.

</details>

### Change one thing

The shop gives no change, but now you may use the coin of 6 at most five times. Predict what breaks.

The sentence "everything above the first success works too". With a limit, each class has a first and also a last amount for each combination of the other coins. For limited coins go back to a table with a deque ([[DS-12.05]]).

### Quick recap

- Unlimited coins and huge amounts: work modulo the smallest coin.
- `first[r]` is the smallest payable amount with the remainder `r`, found with Dijkstra.
- `x` is payable exactly when `first[x mod m] ≤ x`.
- Largest failure: `max(first[r]) - m`. Number of failures: the sum of `first[r] / m`.
- Smallest multiple with given digits: BFS over remainders with the step `10r + d`.
