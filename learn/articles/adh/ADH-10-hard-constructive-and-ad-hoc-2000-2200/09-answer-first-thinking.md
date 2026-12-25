---
id: ADH-10.09
title: "Answer-first thinking"
level: L6
hard: false
prereqs: [ADH-10.08]
cues: ["answer first", "lower bound then construction", "antichain partition", "highest bit grouping", "divisibility chain"]
---

> [!story] The delegates
> A congress has the delegates 1 to `n`. Two delegates quarrel if one number divides the other. Put them into rooms so that nobody quarrels, and use as few rooms as possible.
>
> You can put 2, 3, 5 and 7 together. But where does 6 go? You try, move people about, and get to three rooms for `n = 7`. Would two be enough?

Look at 1, 2 and 4. Each divides the next, so all three quarrel with each other. They need three rooms. With this observation you know the answer **before** you have a rule for the seating. And knowing the answer makes the rule much easier to find.

### The picture: climb from below and from above

> [!picture] Two numbers that must meet
> Someone proves "at least 3 rooms". Someone else shows a plan with 3 rooms. When both numbers agree, the work is finished.
>
> | At the congress | In the program |
> |---|---|
> | a group in which all quarrel | a **chain** 1, 2, 4, 8, … |
> | "at least this many rooms" | the length of the longest chain |
> | a room without a quarrel | an **antichain** |
> | the seating plan | grouping by the highest bit |
> | both numbers agree | a proof that the plan is best |

![The limit from below and the plan from above meet](img/chains.svg)

### The idea in plain words

**Answer-first** means: guess the answer, prove that it cannot be better, and only then build the solution, with the proof as a guide. The proof of the limit tells you what the construction must look like. Here each room may contain only one power of two. So let each power of two open a room and ask who fits in.

### A tiny example by hand

{{trace: ADH-10/chains.trace.md}}

> [!pause] Predict first
> For `n = 7` the third room holds 4, 5, 6 and 7. Why can none of them divide another?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A proper multiple of a number is at least twice as large. Twice 4 is 8, and that is not in the room.
>
> </details>

### The precise version

**The limit.** The numbers 1, 2, 4, …, `2^k` with `2^k ≤ n` all divide each other. They need `k + 1` rooms, where `k` is the position of the highest bit of `n`.

**The construction.** Room `j` gets all numbers from `2^j` to `2^(j+1) − 1`.

{{code: ADH-10/chains.teach.cpp region=solve}}

`low` runs through the powers of two. In the inner loop, the second condition cuts off the last room at `n`.

### Why it works

**In one breath.** The powers of two force the number of rooms, and a room between a power and its double contains no multiple.

**In more detail.** Let `a < b` be in the same room, both between `2^j` and `2^(j+1) − 1`. If `a` divided `b`, then `b ≥ 2a ≥ 2^(j+1)`. That is outside the room. So nobody quarrels. The number of rooms is `k + 1`, equal to the limit. So it is optimal.

**Check on the tiny example.** For `n = 7`, `2^2 = 4 ≤ 7 < 8`, so 3 rooms. ✓

### What it costs

`O(n)` for the output. The number of rooms is `floor(log2 n) + 1`: 20 rooms are enough for a million delegates.

### Example problem E1: the congress

> **Problem.** Divide the numbers 1 to `n` into as few groups as possible so that in no group one number divides another. Print the groups.
>
> Limits in the local tests: `n ≤ 300`.
>
> Example: `n = 7` gives the groups `1`, `2 3` and `4 5 6 7`.

**From first reading to a plan.** Make a table of the answer for small `n`: 1, 2, 2, 3, 3, 3, 3, 4. It jumps at 1, 2, 4 and 8. That suggests powers of two. Then ask: why do they force a new group?

**Testing.** The number of groups is compared with the longest chain of divisors, found by a DP. The groups themselves are checked for quarrels.

{{code: ADH-10/chains.contest.cpp region=snippet}}

### Where limits come from

| Kind of limit | The question to ask | Example |
|---|---|---|
| all conflict | which elements must all be separated? | powers of two |
| counting | how much does one step achieve at best? | breaking a bar into `k` pieces takes `k − 1` breaks |
| pigeonhole | are there more objects than drawers? | below |
| sums | what is the smallest sum of `k` different numbers? | below |
| information | how many cases can `k` answers distinguish? | `k` yes/no questions separate at most `2^k` cases |
| parity | what cannot change? | [[ADH-10.01]] |

**A limit by pigeonhole.** How many numbers can you choose from 1 to `2n` so that none divides another? Write each number as an odd number times a power of two. Two numbers with the same odd part always divide one another. There are only `n` odd numbers up to `2n`. So at most `n` can be chosen. The construction: `n + 1, …, 2n`. That is exactly `n` numbers, and twice the smallest is too large.

**A limit by sums.** Write `s` as a sum of as many different positive numbers as possible. The smallest sum of `k` different numbers is `1 + 2 + … + k = k(k + 1)/2`. So `k(k + 1)/2 ≤ s` is necessary. It is also enough: take 1 to `k − 1` and give the rest to the last. For `s = 12`: `k = 4`, since 10 ≤ 12 < 15, and `1 + 2 + 3 + 6 = 12`.

**A limit by information.** Which weights do you need to weigh every whole amount from 1 to `n` on one side of the scales? With `k` weights there are `2^k − 1` nonempty choices. So `2^k − 1 ≥ n`. The weights 1, 2, 4, … reach it.

### What the limit tells you about the construction

If the limit is reached, **every step of its proof must be tight**. That is a detailed instruction:

- In the pigeonhole example, every drawer must be used exactly once. So one number for each odd part.
- In the sum example, the numbers must be almost 1, 2, 3, …
- In a proof of the form "each move lowers the potential by at most 2", every move must lower it by exactly 2.

If you cannot satisfy all of these at once, the limit is probably not the answer. Compute small cases: is the true value one larger? Then look for the special reason, and add it to the proof.

> [!pause] Quick check
> A bar of chocolate has 4 × 6 pieces. Each break divides one part along a line. How many breaks are needed at least, and how many at most?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 23 in both cases. Each break raises the number of parts by exactly one, from 1 to 24. The order does not matter.
>
> </details>

**An example where the first limit is too small.** Five people sit in a ring, and neighbours quarrel. The largest group in which all quarrel has two members, so the first limit is 2 rooms. Try to reach it: the rooms must alternate round the ring. After five steps the first person would need the other room. So 2 is impossible, and 3 rooms are enough. The failed attempt has delivered the missing argument: a ring of odd length cannot alternate.

### Working backwards from the output

The same attitude helps with problems that do not ask for a smallest number.

- **"Print any valid object."** Ask what the simplest valid object looks like: almost sorted, almost all zeros, one large value and many small ones.
- **"Is it possible?"** Assume the answer is yes, and collect what follows. Either there is a contradiction, or the consequences describe the object.
- **"In at most `2n` moves."** The number is a hint. `2n` often means two moves per element. `n + 1` suggests one preparation and then one move for each. `n·log n` suggests halving.
- **"The sum of all n is at most 10^5, but you may print −1."** Look for the cases in which −1 is right. They are often tiny.

### Where the picture breaks

> [!picture] Where the congress differs
> Not every limit is reached.
>
> | The picture suggests | What is true |
> |---|---|
> | the largest group in which all quarrel gives the answer | true for divisibility; in general graphs, more colours may be needed than the largest such group has members |
> | the table of small answers is a proof | it is a guess with good evidence |
> | first the limit, then the plan | often you go back and forth several times |
> | the simplest limit is the best | another argument may give a larger one |

For relations like "divides", where `a` divides `b` and `b` divides `c` gives `a` divides `c`, the limit is always reached. This is Mirsky's theorem: put each element into the room with the number of the longest chain that ends at it.

### Mistakes and misconceptions

> [!watch] Building before knowing the answer
> Without a limit you never know whether your 5 rooms are bad or perfect. For `n = 16` the answer is 5. For `n = 15` a plan with 5 rooms is one too many.

> [!watch] Believing a limit is the answer
> A cycle of five people, in which neighbours quarrel, has no three who all quarrel. The limit is 2. But three rooms are needed. Show the plan too.

> [!watch] Reading a formula out of three values
> The answers 1, 2, 2 fit `floor(log2 n) + 1` and also "the number of digits of n in binary" (the same thing), "the rounded square root" and "`n/2` rounded down, plus 1". Compute up to 20, and compare at the places where the candidates differ.

> [!watch] Computing the logarithm with `double`
> `log2(8)` may come out slightly below 3 in some calculations, and rounding down gives 2. Use a loop with powers of two or `bit_width`.

> [!watch] Letting `low *= 2` overflow
> For `n` near `2^31`, `low` becomes larger than the `int` range before the loop ends. Use 64 bits if `n` may be that large.

> [!watch] Ignoring the number in the statement
> If `3n` moves are allowed and you search for the smallest number, you solve a harder problem than the one asked. Use the freedom.

> [!watch] Proving the limit for the plan only
> Your plan for 1 to 7 uses the rooms {1}, {2, 3} and {4, 5, 6, 7}. "I cannot join two of these rooms, so three are needed." That speaks about your plan, and another one could be smarter. The numbers 1, 2 and 4 divide each other in a chain, so **every** plan needs three rooms.

### Check yourself

**1. Compute by hand.** How many groups are needed for `n = 100`?

<details class="answer">
<summary>Answer</summary>

7. The chain is 1, 2, 4, 8, 16, 32, 64.

</details>

**2. Compute by hand.** The most different positive numbers with the sum 20?

<details class="answer">
<summary>Answer</summary>

5: `15 ≤ 20 < 21`. For example `1 + 2 + 3 + 4 + 10`.

</details>

**3. Predict.** From 1 to 10, how many numbers can you choose so that none divides another?

<details class="answer">
<summary>Answer</summary>

5, for example 6, 7, 8, 9, 10. More is impossible, because there are five chains, one for each odd number up to 9.

</details>

**4. True or false.** If the limit and the plan do not agree, one of them is wrong.

<details class="answer">
<summary>Answer</summary>

False. Both can be correct statements. The answer lies between them, and at least one can be improved.

</details>

**5. Find the bug.** "Three questions with yes or no separate 8 cases, so a number from 1 to 10 can be found with 3 questions."

<details class="answer">
<summary>Answer</summary>

8 < 10. The limit says that 3 are not enough. Four are needed.

</details>

**6. What changes if.** only the numbers from `m` to `n` take part?

<details class="answer">
<summary>Answer</summary>

The longest chain starts at `m`: `m, 2m, 4m, …` up to `n`. Rooms: `m` to `2m − 1`, `2m` to `4m − 1`, and so on.

</details>

**7. Explain it back.** How does the proof of the limit help with the construction?

<details class="answer">
<summary>Answer</summary>

If the limit is reached, no step of the proof may waste anything. That tells which elements must be used, and how often.

</details>

### Change one thing

Delegates now quarrel if their numbers have a common divisor greater than 1. Predict a limit.

All even numbers quarrel with each other. So at least `floor(n/2)` rooms are needed for `n ≥ 2`. The construction puts each pair `2i, 2i + 1` into one room: neighbours never have a common divisor. The number 1 quarrels with nobody and joins any room. So the limit is reached.

### Quick recap

- Find the answer first: a table for small cases and a limit that holds for every plan.
- Limits come from conflicts, counting, drawers, sums, information and parity.
- If a limit is reached, each step of its proof is tight. Use that as a building instruction.
- If the numbers do not meet, improve one of the two.
- A number of allowed moves in the statement is a hint.
