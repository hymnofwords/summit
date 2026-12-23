---
id: PRB-03.01
title: "Hashing sets and multisets (random values, XOR hashing)"
level: L6
hard: true
prereqs: [DS-09]
cues: ["compare two ranges ignoring order", "every value appears an even number of times", "same set of values", "random 64-bit weights", "XOR hashing", "sum hashing"]
---

> [!story] Two shelves, same stock
> A warehouse keeps 200,000 boxes in a long row. Each box holds one kind of item. You are asked 200,000 questions of the same shape: do the boxes from position 10 to 90 hold the same items, in the same numbers, as the boxes from 500 to 580? Order does not matter.
>
> Sorting both stretches answers one question. A stretch can hold 100,000 boxes, so the total work can pass $10^{11}$ steps. You need one question to cost the same as one subtraction.

In [[STR-02.01]] a piece of text got a fingerprint, and equal pieces got equal prints. There, order mattered: "abc" and "cab" got different prints. Here you want the opposite. Two stretches with the same items in any order must get the **same** print.

### The picture: a raffle ticket for every kind of item

> [!picture] Weigh the basket instead of listing it
> Give every kind of item its own huge random number, written on a raffle ticket. Keep one ticket per kind, and use it for every box of that kind. The print of a basket is the sum of the tickets of everything in it.
>
> | In the warehouse | In the program |
> |---|---|
> | a kind of item | a distinct value $v$ |
> | its raffle ticket | a random 64-bit number $r_v$ |
> | putting a box in the basket | adding $r_v$ |
> | the weight of the basket | the fingerprint of the multiset |
> | a till that only remembers the last 20 digits | unsigned arithmetic, which wraps modulo $2^{64}$ |

**Where the picture breaks.** A real scale can be fooled by two light items standing in for one heavy one. Ticket sums can be fooled too, but only if the random numbers happen to line up. With 64-bit tickets drawn after the input is fixed, that is a very rare accident, and we will measure how rare.

A **multiset** is a collection where repeats count. The stock `{tea, tea, salt}` differs from `{tea, salt}`. A **set** ignores repeats.

> [!picture] A row of light switches
> A second picture helps with the second tool of this lesson. Think of a row of light switches, one per bit of the ticket. Putting in an item flips the switches of its ticket. Putting in the same item again flips them back. That flipping is **XOR**, written `^` in C++. After any even number of copies, the item has left no trace at all.
>
> | On the switch board | In the program |
> |---|---|
> | flipping a switch | XOR with a 1 bit |
> | two flips cancel | $r \oplus r = 0$ |
> | the whole board | the XOR fingerprint |

**Where this picture breaks.** The board remembers only odd or even. Three copies and one copy look identical, so a board alone cannot compare multisets.

### The idea in plain words

Replace every value by a random number. Combine the random numbers with an operation that ignores order. Addition keeps the counts. XOR keeps only whether each count is odd or even. Then use prefix sums, so a stretch's print is one subtraction.

### Why the values themselves will not do

The first attempt is to add the values. It fails at once: `{1, 4}` and `{2, 3}` both add to 5. XOR of the raw values fails even harder, since $1 \oplus 2 \oplus 3 = 0$, the same as an empty basket. Real values have structure, and sums of structured numbers collide all the time. Random tickets remove the structure.

### A tiny example by hand

Take the array `5 3 5 8 3 5`. To follow the arithmetic by hand, the tickets here are two-digit numbers and sums are taken modulo 100.

> [!pause] Predict
> Positions 4 and 5 hold `3 5`. Positions 1 and 2 hold `3 5` too. What must their fingerprints be?
>
> <details class="answer">
> <summary>Equal</summary>
>
> They hold the same items, so they add the same tickets, in any order.
>
> </details>

{{trace: PRB-03/01.trace.md}}

The range `[l, r]` has print `sum[r + 1] - sum[l]`, where `sum[i]` adds the first `i` tickets. Check `[0, 2]`: the running sum after position 2 is 42 and it started at 0, so the print is 42. It equals $55 + 32 + 55 = 142$, which is 42 modulo 100.

![Running sums under a row of items: two ranges with the same items have the same difference.](img/01.svg)

### The precise version

Let the array be $a_0, \ldots, a_{n-1}$. Draw an independent uniform 64-bit number $r_v$ for each distinct value $v$. Define

$$S_0 = 0,\qquad S_{i+1} = (S_i + r_{a_i}) \bmod 2^{64}.$$

In words: each running sum adds the ticket of one more item. The fingerprint of $[l, r]$ is $(S_{r+1} - S_l) \bmod 2^{64}$. Two ranges hold the same multiset exactly when

1. they have the same length, and
2. every value appears the same number of times in both.

The program checks (1) exactly and (2) through equal fingerprints. So a "no" is always right. A "yes" is right except with tiny probability.

For the XOR version, set $X_{i+1} = X_i \oplus r_{a_i}$. The XOR of $[l, r]$ is $X_{r+1} \oplus X_l$. It is zero when every value in the range occurs an even number of times.

{{code: PRB-03/multiset.hpp region=tickets}}

{{code: PRB-03/multiset.hpp region=prefix}}

The map gives one ticket per **distinct value**. Calling the generator once per position would be a bug: the two copies of a value would get different numbers. `std::uint64_t` wraps on overflow by definition, so the sums need no `%`. Signed `long long` would overflow instead, which is undefined behaviour.

### Why it works

> [!why] One random ticket is enough to spoil a coincidence
> Suppose two baskets differ in the count of some kind. Fix every other ticket. Only a few choices of that one ticket can make the totals agree.

**What is being proved.** If two multisets differ, their sum fingerprints agree with probability at most $2^{t-64}$, where $2^t$ is the largest power of two that divides one non-zero count difference.

**Step 1.** Let $d_v$ be the count of $v$ in the first range minus its count in the second. Fingerprints agree exactly when $\sum_v d_v r_v \equiv 0 \pmod{2^{64}}$. Since the multisets differ, some $d_u$ is not zero.

**Step 2.** Draw all tickets except $r_u$. Call the rest of the sum $R$. We need $d_u r_u \equiv -R$.

**Step 3.** Write $d_u = 2^t \cdot \text{odd}$. The odd part has an inverse modulo $2^{64}$, so it can be divided out. What remains is $2^t r_u \equiv c$ for some fixed $c$. It has no solutions when $2^t$ does not divide $c$. Otherwise it has exactly $2^t$ solutions, one for each choice of the top $t$ bits of $r_u$.

**Step 4.** $r_u$ is uniform over $2^{64}$ values and at most $2^t$ of them work. So the chance is at most $2^{t-64}$.

Now count. With $n \le 200{,}000$, every $|d_v|$ is below $2^{18}$, so $t \le 17$. The chance of a false "yes" is at most $2^{-47}$ per question, even in the worst case. Over 200,000 questions, the chance that **any** of them is wrong is at most $200{,}000 \cdot 2^{-47}$, which is below $1.5 \cdot 10^{-9}$. That last step adds up the separate chances, and is called the **union bound**.

**XOR.** If some value occurs an odd number of times, the XOR of the tickets includes $r_u$ an odd number of times, so once after cancelling. Fix the others. Exactly one value of $r_u$ makes the XOR zero. The chance of a false "all even" is exactly $2^{-64}$.

The proof used one thing: the tickets were chosen independently of the input. A person who can see your tickets can build two ranges that collide.

**Check on the tiny example.** `[0, 1]` holds `5 3` and `[1, 2]` holds `3 5`. Their differences $d_v$ are all zero, so the sums must agree: both are 87.

### What it costs

Drawing tickets costs one map lookup per position. The prefix arrays take $n + 1$ words of 8 bytes, about 1.6 MB for $n = 200{,}000$. Each question costs two subtractions and one comparison.

> [!pause] Recap
> Random tickets remove structure, order-free operations remove order, and prefix sums make ranges cheap. Which of the three would you drop for a single comparison of two whole arrays?
>
> <details class="answer">
> <summary>The prefix sums</summary>
>
> One running total per array is enough. You still need random tickets and addition.
>
> </details>

### Example problem E1: the even socks

> A drawer line holds socks of colours $a_0, \ldots, a_{n-1}$. Count the stretches in which every colour appears an even number of times.

**First attempt.** For each start, walk to the right and keep the number of odd colours. That is $O(n^2)$, or $2 \cdot 10^{10}$ steps for $n = 200{,}000$.

**Observation.** The stretch `[l, r]` is good when $X_{r+1} \oplus X_l = 0$, which means $X_{r+1} = X_l$. So the question becomes: how many pairs of prefix positions share a mask? That is counting equal values, which a map does in one pass.

{{code: PRB-03/multiset.hpp region=even}}

The map starts with `{0, 1}` for the empty prefix. Without it, stretches that start at position 0 are lost. For `1 2 1 2` the program counts only the whole array, since it is the only stretch with every colour even.

### Example problem E2: sets, not counts

> Two shelves $A$ and $B$ each grow one item at a time. After each step, say whether the two shelves hold the same **set** of kinds, ignoring how many.

Counts are now irrelevant, so neither a plain sum nor XOR works: adding the same kind again changes a sum and flips an XOR off. Add a ticket **only the first time** a kind arrives on that shelf. Keep a set of kinds already seen per shelf. The print is then the sum over distinct kinds, and equal sets give equal prints. The same proof applies with every $d_v$ equal to 1 or -1, so $t = 0$ and the false-yes chance is $2^{-64}$.

### Worked example: a parity puzzle without a map

When values are small, say $1 \ldots 20$, you do not need random tickets for parity. A bit mask with bit $v$ holds the odd or even state exactly, with no chance of error. Random tickets earn their place when there are too many distinct values to give each its own bit. With $n = 200{,}000$ distinct values, a mask would need 25 kB per prefix. A 64-bit ticket needs 8 bytes.

### Where the picture breaks

The raffle picture suggests you can combine tickets in any way. You cannot use multiplication modulo $2^{64}$ without care: an even ticket repeatedly multiplied loses its low bits, and after 64 factors of two the product is stuck at zero. Stick to addition or XOR unless you work modulo a prime, where multiplying the terms $(x + r_v)$ is safe and is another standard multiset print.

A second limit: the print tells you **whether** two multisets agree, never **where** they differ.

### When a different tool is better

| Need | Use |
|---|---|
| Same contents, many range questions | sum of tickets with prefix sums |
| Odd or even counts only | XOR of tickets |
| Same sets, growing from the left | ticket on first arrival |
| Same **order** as well | polynomial hashing, [[STR-02.01]] |
| Certain answer, small inputs | sort and compare |
| Each value exactly three times | tickets modulo 3 in several coordinates, or a count vector |

### Mistakes and misconceptions

> [!watch] A new ticket for each place
> The value 5 stands at two places and gets two random numbers. Then `5 7` and `7 5` have different prints although they contain the same. The number belongs to the **value**: draw it once and store it in a map.

> [!watch] Using the values as tickets
> `{1, 4}` and `{2, 3}` both sum to 5. The structure of real data causes collisions.

> [!watch] Using XOR where counts matter
> `{7, 7}` and the empty basket both give XOR 0. Use addition when multiplicity is part of the question.

> [!watch] Small tickets
> With 8-bit tickets, two random two-item baskets with different items agreed 359 times in 100,000 trials on one test run. Use all 64 bits.

> [!watch] A fixed seed in a judged program
> A seed you can read in the source lets an opponent compute your tickets and build a collision. Seed from the clock, as [[PRB-03.06]] shows.

> [!watch] Forgetting the empty prefix
> For `4 4` the XOR of the whole array is 0: every value occurs an even number of times. This stretch is counted only if the mask 0 is in the map before the loop begins. Without it you get 0 instead of 1.

> [!watch] Comparing ranges of different length
> `1 2` and `1 2 7` cannot contain the same things, but two random sums may be equal by chance. The chance is tiny. Comparing the lengths costs one step and excludes this case completely.

### Check yourself

**1. Compute.** Tickets are `a = 6`, `b = 9`, and sums are not reduced. What is the print of `a b a`?

<details class="answer">
<summary>Add three tickets</summary>

$6 + 9 + 6 = 21$.

</details>

**2. True or false.** XOR hashing can tell `a a a` from `a`.

<details class="answer">
<summary>Look at the parity</summary>

False. Both have an odd count of `a`, so both give $r_a$.

</details>

**3. Find the bug.** A solution draws tickets with `std::map<int, int>` and `rng() % 1000`.

<details class="answer">
<summary>Count the possible sums</summary>

The tickets have only 1,000 values, so sums collide often. Use 64-bit tickets.

</details>

**4. Explain.** Why is the false-yes chance for an XOR test exactly $2^{-64}$, not only at most?

<details class="answer">
<summary>Solve for the last ticket</summary>

With one value of odd count fixed last, exactly one of $2^{64}$ choices gives zero.

</details>

**5. What changes if** the question is "does every value in the range occur at least twice"?

<details class="answer">
<summary>Parity is the wrong tool</summary>

Parity cannot see "at least twice", so fingerprints do not help directly. You would track counts, for example with a sliding window or offline queries.

</details>

**6. Bound it.** There are $10^6$ questions on arrays of length $10^6$. Is a union bound of $10^6 \cdot 2^{-44}$ small?

<details class="answer">
<summary>Work out the power</summary>

Yes. $|d_v| < 2^{20}$, so each question fails with chance at most $2^{19-64} = 2^{-45}$. A million of them is below $2^{-25}$, about $3 \cdot 10^{-8}$.

</details>

**7. Predict.** What does the range program print if the two ranges have lengths 3 and 4?

<details class="answer">
<summary>Look at the first condition</summary>

It prints NO without comparing sums, because the lengths differ.

</details>

### Change one thing

Ask for the number of stretches in which every colour appears a **multiple of three** times. A sum of tickets cannot tell 3 from 0, and XOR cancels at two. Give each value a short vector of random digits modulo 3 and add the vectors digit by digit. A value then cancels after exactly three copies. The prefix-equality counting stays the same.

The book treatment of random dictionaries, with tickets chosen independently for each element, is [[book:KT:760|KT §13.6 (p. 734)]]. The next lesson uses randomness for a different job: choosing where to cut.
