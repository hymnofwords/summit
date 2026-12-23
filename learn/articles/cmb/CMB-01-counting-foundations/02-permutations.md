---
id: CMB-01.02
title: Orders, seatings and dividing out repeats
level: L3
hard: false
prereqs: [CMB-01.01]
cues: ["number of permutations n!", "in how many orders", "arrangements of n people in a row", "round table, rotations are the same", "first, second and third prize", "all digits different", "identical objects counted twice", "divide by the overcount", "two people must not sit together", "next_permutation brute force", "factorial overflow"]
---
> [!story] The talent show
> A school talent show has 8 acts, and the organiser must choose the running order. How many orders are there?
>
> Any of the 8 acts can go first. Whatever goes first, 7 acts are left for the second slot, then 6 for the third, and so on, until one act is left for the last slot. By the product rule of [[CMB-01.01]], there are 8 · 7 · 6 · 5 · 4 · 3 · 2 · 1 = 40,320 orders.
>
> A computer can try 40,320 orders in a blink. But the number grows terribly fast. With 12 acts there are 479,001,600 orders, and with 20 acts about 2.4·10^18, more than a computer can try in years. Problems about orders therefore come in two kinds: small ones, where you try every order, and big ones, where you must count without trying. This section gives you the tools for both.

### The picture: filling seats, and turning the table

> [!picture] Seats filled one at a time, and a table that turns
> Picture a row of n seats and n guests waiting at the door. The guests come in one at a time and pick a free seat. Or, the other way round: you walk along the seats and, at each one, pick a guest who has no seat yet. The first seat has n candidates, the second n − 1, and the last seat gets the one guest left.
>
> Now move the guests to a **round** table that can turn, like a revolving tray in a restaurant. If everyone moves one seat clockwise, nobody's neighbours change. A host who only cares who sits next to whom sees no difference. So every round seating is counted n times among the row seatings: once for each way of turning the table.
>
> | In the picture | In counting |
> |---|---|
> | Picking a guest for each seat in turn | The product rule with n, n − 1, …, 1 options: n! orders |
> | Stopping after k seats | An ordered choice of k from n: n(n − 1)…(n − k + 1) |
> | Turning the round table | A change that does not count as a new arrangement |
> | The n turns of one seating | The n row seatings that give one round seating |
> | "Count the row seatings, then divide by n" | The division rule |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

An **order** (a **permutation**) of n different things is a way to line them all up. Building it slot by slot gives n options, then n − 1, and so on, so there are n · (n − 1) · … · 1 of them. This number is written n! and read "n factorial".

If you only fill k slots, you stop after k factors: n · (n − 1) · … · (n − k + 1).

Sometimes the product rule counts each object you want **several times**, always the same number of times. A round seating appears n times among row seatings. Two identical flags placed on a field appear twice among "first flag, second flag" placements. Then count the easy thing and **divide** by how many times each wanted object was counted.

### A tiny example by hand

Four guests, A, B, C and D, sit at a round table. Seatings count as the same if one is a turn of the other.

In a row, there are 4! = 24 seatings. The program listed them all and grouped together those that are turns of each other:

{{trace: CMB-01/perms-rotations.trace.md}}

Every group has exactly 4 members, the 4 turns of the table, so there are 24 / 4 = 6 round seatings. Another way to see the same number: seat A first, anywhere, since all seats of a turning table are alike. Then the other 3 guests fill the 3 remaining seats, clockwise from A, in 3! = 6 ways.

![Four round tables showing the row seatings ABCD, BCDA, CDAB, DABC; each has the same clockwise order A, B, C, D](img/round-table.svg)

### The precise version

**Factorial.** For a whole number n ≥ 0, n! = 1 · 2 · … · n, and 0! = 1. The value 0! = 1 is a product of no numbers, which is 1 for the same reason that a sum of no numbers is 0. It also has a meaning: there is exactly one way to line up nothing.

**Permutations.** The number of orders of n different things is n!.

**Ordered choices.** For 0 ≤ k ≤ n, the number of ways to choose k different things from n **in order** (a first, a second, …, a k-th) is

$$P(n, k) = n(n-1)\cdots(n-k+1) = \frac{n!}{(n-k)!}.$$

When k = 0, the product is empty and equals 1. When k is outside 0..n, the count is 0. Count the factors: the last one is n − k + 1, not n − k, so there are exactly k of them. For example, a gold, a silver and a bronze medal for 10 finalists, one medal each, gives P(10, 3) = 10 · 9 · 8 = 720 results. If one finalist could win several medals, it would be 10^3 = 1000 instead.

**The division rule.** A rule f that sends every object of a set A to an object of a set B is **k-to-1** if every object of B is the image of exactly k objects of A. Then

$$|A| = k \cdot |B|, \quad\text{so}\quad |B| = \frac{|A|}{k}.$$

Uses:
- **Round tables.** Row seatings → round seatings is n-to-1, so there are n!/n = (n − 1)! round seatings.
- **Round tables where a mirror image is also the same** (a bracelet of beads that can be flipped, or a host who cares only about who is next to whom, not left or right). For n ≥ 3, with all guests distinct, fixing one guest leaves two different clockwise orders for every pair of mirror images. Reflecting reverses the order of the remaining guests, and that reversal cannot equal the original order. The count is (n − 1)!/2. With one or two guests the reflection does not give a second distinct order.
- **Identical items.** Two identical flags on a 5 × 5 field, not in the same row or column. Ordered placements (first flag, then second): 25 · 16 = 400, because the second flag must avoid the first flag's row and column, leaving 4 · 4 cells. Swapping the two flags gives the same picture, so the map is 2-to-1, and there are 200 placements.
- **A word with a repeated letter.** The letters of STARS can be ordered in 5! = 120 ways if the two S's are told apart (S₁ and S₂). Every real word is made twice, once with S₁ first and once with S₂ first, so there are 120 / 2 = 60 words. Several repeated letters divide by several factorials; the general formula comes in the next combinatorics article (CMB-02).

**Gluing.** To count orders in which two given guests sit **next to each other**, glue them into one block. The block and the other n − 2 guests are n − 1 units, ordered in (n − 1)! ways, and inside the block the two guests can stand in 2 orders. So there are 2 · (n − 1)! such row orders. "Never next to each other" is then the complement.

> [!booknote] Where these ideas are in the books
> The division rule is Lehman, Leighton and Meyer's: they count rooks, poker hands and King Arthur's knights by first counting sequences and then dividing [[book:MCS:671|(p. 663 printed)]], [[book:MCS:672|(p. 664 printed)]]. Zeitz sums up the method in one sentence: multiply to count a joint choice, divide to remove an overcount that is the same for every object [[book:ZTZ:207|(p. 191 printed)]]. Sannemo derives P(n, k) by grouping all n! permutations by their first k elements: each group has (n − k)! members [[book:PAPS:276|(p. 264 printed)]].

### Why it works

**Permutations.** Build the order slot by slot. The first slot has n options. After any first choice, exactly n − 1 things are left, so the second slot always has n − 1 options, and so on. The **number** of options at each step does not depend on what was chosen before, so the general product rule of [[CMB-01.01]] applies: n · (n − 1) · … · 1 = n!.

**P(n, k), a second way.** Group the n! full orders by their first k entries. Two full orders with the same first k entries differ only in how they order the remaining n − k things, which can happen in (n − k)! ways. So every group has (n − k)! members, and the number of groups, which is the number of ordered k-choices, is n!/(n − k)!.

**The division rule.** Sort the objects of A into piles, one pile for each object of B, by where f sends them. Every pile has exactly k objects. There are |B| piles, so |A| = k · |B|.

**Check on a small example.** Round seatings of 4 guests: the trace shows 6 piles of exactly 4 row seatings each: 6 · 4 = 24 = 4!.

The proof shows what you must check before dividing: **every** object of B must be counted the **same** number of times. For round tables this is true because every seating of distinct guests has n different turns. If some objects were counted 4 times and others 2 times, dividing by one number would be wrong. The mirror-image rule is the place to be careful: with n = 2, a seating and its mirror image are the same seating, so halving would be wrong there.

### What it costs

The factorials grow faster than any power. The program printed n! for n up to 21, and what an `int` and a `long long` make of it:

{{trace: CMB-01/perms-factorials.trace.md}}

Read three facts from it:
- **13! does not fit in an `int`.** It is 6,227,020,800, over the `int` limit of about 2.1·10^9. The program used unsigned arithmetic, which wraps around, and the `int` column shows the wrapped value, 1,932,053,504. With a plain `int`, the overflow is undefined behaviour.
- **20! is the last factorial that fits in a `long long`.** 21! ≈ 5.1·10^19 cannot be represented in a signed 64-bit integer. The displayed negative value is a demonstration of the wrapped bit pattern, not a guarantee about signed overflow.
- **Trying every order is possible up to about n = 10 or 11.** 10! = 3,628,800 orders, and 11! ≈ 4·10^7. With some work per order, say n steps, 11 · 11! ≈ 4.4·10^8 steps is about the limit for a few seconds. At 12, 13 or more, you must count without trying.

For positive n, Stirling’s formula estimates the factorial: n! ≈ √(2πn) · (n/e)^n. It is an approximation for growth and digit counts, with relative error shrinking as n grows. The program compared it with the real values:

{{trace: CMB-01/perms-stirling.trace.md}}

The ratio approaches 1 as n grows: already at n = 10 the formula is less than 1% too small.

**Trying every order in C++.** `std::next_permutation(v.begin(), v.end())` rearranges v into the next order in dictionary order and returns `false` after the last one. Starting from a **sorted** v of n distinct elements, a do-while loop visits all n! orders. If equal values occur, it visits each different value sequence once, which is useful for repeated letters. It is the standard way to check a counting formula on small inputs, and the brute-force programs of this section use it.

```pseudo
sort v
do
    check the current order v
while next_permutation(v)
```

### Example problem E1: The round dinner

> **Problem.** n guests sit at a round table. Two of them, guests 1 and 2, have fallen out and must not sit next to each other. Seatings that differ only by a turn of the table are the same. If m = 1, a seating and its mirror image also count as the same. For each of t tables, print the number of different seatings.
>
> Limits: 3 ≤ n ≤ 20, m is 0 or 1, t ≤ 10^5.

**Plan.**
1. All round seatings: (n − 1)!, by the division rule.
2. The unwanted ones, with guests 1 and 2 side by side: glue them into a block. At a round table, the block and the other n − 2 guests are n − 1 units, giving (n − 2)! round seatings, and the block has 2 inner orders: 2 · (n − 2)!.
3. Complement: (n − 1)! − 2 · (n − 2)! = (n − 2)! · (n − 1 − 2) = (n − 3) · (n − 2)!.
4. If mirror images are the same, divide by 2. This is safe: for n ≥ 3, a seating of different guests is never a turn of its own mirror image, and the rule "1 and 2 are not neighbours" is the same for a seating and its mirror image.

**Does it fit?** The largest answer is 17 · 18! ≈ 1.1·10^17, far below the `long long` limit.

{{code: CMB-01/dinner.teach.cpp region=count}}

The contest version uses the simplified formula:

{{code: CMB-01/dinner.contest.cpp region=snippet}}

**Small answers to check by hand.** n = 3: every guest sits next to both others, so the answer is 0, and (3 − 3) · 1! = 0 agrees. n = 4: the 6 round seatings of the tiny example; guests 1 and 2 are apart only when they sit opposite each other, which happens in 2 of them, and (4 − 3) · 2! = 2. With mirror images the same, those 2 are mirror images of each other, leaving 1.

The code was checked against a program that lists all n! row seatings with `next_permutation`, turns each into a standard form (the smallest of its turns, and of its mirror images when m = 1), and counts the different standard forms in which guests 1 and 2 are apart. It agreed on 1,000 random tests with n up to 8 and on 4 hand-made inputs, including n = 3 and n = 4.

### Where the picture breaks

- **Not every table turns freely.** If the seats are numbered, or one seat is the head of the table, turning the table gives a different seating, and you must not divide by n. Read the statement for what "the same" means.
- **Mirror images are a separate question.** Turning a table never flips it. Whether a seating and its mirror image are the same is a second, independent rule, and it divides by 2 only when n ≥ 3.
- **The guests must all be different.** If guests can be indistinguishable, check whether some rotations leave an arrangement unchanged. A pattern of alternating two kinds of guests, for instance, can repeat after half a turn. Counting rotations by a uniform divisor requires a proof that every equivalence class has the same size. Counting such cases needs Burnside's lemma, a much later tool (CMB-04).
- **Seats can stay empty.** With more seats than guests, a row of n seats and k guests gives P(n, k) seatings, and the round-table division must count turns of the whole table, empty seats included.

### Mistakes and misconceptions

> [!watch] One factor too many in P(n, k)
> P(n, k) = n(n − 1)…(n − k + 1) has k factors. Writing n(n − 1)…(n − k) gives k + 1 factors. Smallest breaking case: P(3, 1) = 3, but the wrong product is 3 · 2 = 6. Check with k = 1: the answer must be n.

> [!watch] Factorials overflow early
> 13! is already too big for an `int`, and 21! too big for a `long long` (see the table above: the table displays the wrapped bit pattern as −4,249,290,049,419,214,848). Use `long long` up to 20!. Beyond that, follow the requested exact or modular output format ([[CMB-01.04]]).

> [!watch] Dividing when the overcount is not the same for every object
> The division rule needs **every** object to be counted the same number of times. Smallest breaking case: round seatings of 2 guests with mirror images the same. There is (2 − 1)! = 1 round seating, and it is its own mirror image, so dividing by 2 gives 1/2. Always check the smallest case.

> [!watch] Pairs that cannot be told apart
> 5-letter codes from 6 letters made of two pairs and a single, like "abbca", counted as "first pair letter, second pair letter, single letter, then the order":
>
> {{trace: CMB-01/perms-pairs.trace.md}}
>
> The ordered method gives 3600, twice the true 1800, because "pair of a's and pair of b's" and "pair of b's and pair of a's" are the same code. Either divide by 2, or choose the two pair letters together as a set (the next section counts sets).

> [!watch] The "leftover" trap
> Three different prizes go to 3 of 9 children (4 boys, 5 girls), one prize each, and at least 2 boys must get a prize. A tempting method: a boy gets prize 1 (4 options), another boy prize 2 (3), anybody prize 3 (7), and times 3 for which prize is the "leftover". The program compared it with listing every way:
>
> {{trace: CMB-01/perms-prizes.trace.md}}
>
> The method gives 252, but the truth is 204. When the leftover child is also a boy, the same result is counted once for each of the three prizes that could have been the "leftover". When a problem says "at least", split into exact cases (exactly 2 boys, exactly 3 boys) and add.

> [!watch] `next_permutation` from an unsorted start
> The loop stops after the **last** order in dictionary order, so it only visits the orders that come after the starting one:
>
> {{trace: CMB-01/perms-nextperm.trace.md}}
>
> Starting from 3 1 2, it saw only 2 of the 6 orders. Sort first.

> [!watch] Forgetting the inner order of a glued block
> Gluing guests 1 and 2 into a block gives (n − 1)! row orders **times 2**, because the block can be "1 2" or "2 1". Smallest breaking case: n = 2 in a row: both orders, "1 2" and "2 1", have the two side by side, but (2 − 1)! = 1 without the factor 2.

> [!watch] Dividing by n − 1 instead of n for a round table
> n guests at a turning table: each round seating has n turns, so divide n! by n, giving (n − 1)!. Dividing by n − 1 gives n!/(n − 1) = n · (n − 2)!, which is wrong. Smallest breaking case: 3 guests: (3 − 1)! = 2 round seatings (clockwise ABC or ACB), but 3!/2 = 3.

### Check yourself

**1. Predict the output.**
How many 4-digit PIN codes have four different digits? What share of all PINs is that?

<details class="answer">
<summary>Answer</summary>

10 · 9 · 8 · 7 = 5040, a P(10, 4). The program counted them by listing all 10,000 PINs and got the same:

{{trace: CMB-01/perms-pins.trace.md}}

So only about half of all PINs use four different digits.

</details>

**2. True or false, with a reason.**
The number of ways to seat 6 people at a round table, where turns are the same, is 6!/6 = 120.

<details class="answer">
<summary>Answer</summary>

True: (6 − 1)! = 5! = 120. Every round seating appears 6 times among the 720 row seatings, once for each turn.

</details>

**3. Find the bug.**
"Two identical rooks on an 8 × 8 board, not in the same row or column: 64 · 49 = 3136 placements." What is wrong?

<details class="answer">
<summary>Answer</summary>

The rooks are identical, so each placement is counted twice, once for each rook being "first". The right answer is 64 · 49 / 2 = 1568. (The 49 is right: the second rook avoids the first rook's row and column, leaving 7 · 7 squares.)

</details>

**4. What changes if …**
… in the round dinner, the table has a head seat for the host, who is guest 0 and always sits there, and the other seats are fixed in place (no turning)?

<details class="answer">
<summary>Answer</summary>

With the host fixed, the table can no longer turn, so there is nothing to divide by: the other n − 1 guests fill n − 1 seats in (n − 1)! ways. That is the same number as before, because fixing one guest's seat is exactly what dividing by the n turns does. The count with 1 and 2 apart is again (n − 3)(n − 2)!, if neither 1 nor 2 is the host. (Mirror images are no longer the same, because left and right of the host are different seats.)

</details>

**5. Explain to a friend.**
Why is 0! = 1 and not 0?

<details class="answer">
<summary>Answer</summary>

n! counts the ways to line up n things, and there is exactly one way to line up nothing: do nothing. It also keeps the formulas working: P(n, n) = n!/0! must equal n!, and n! = n · (n − 1)! at n = 1 needs 1! = 1 · 0!.

</details>

**6. Predict the output.**
A word uses the letters of LETTER: L, E, T, T, E, R. How many different 6-letter words can be made from them?

<details class="answer">
<summary>Answer</summary>

6!/(2! · 2!) = 720 / 4 = 180. If the two T's and the two E's were told apart there would be 720 orders. Each real word is counted 2 times for the T's and 2 times for the E's, so 4 times in all.

</details>

### Variants and next steps

- **Choosing without order.** When the k chosen things form a set and the order does not matter, divide P(n, k) by k!: combinations, [[CMB-01.03]].
- **Many repeated letters.** The full formula for words with repeated letters (n!/(k₁! k₂! …)) and for splitting a set into labelled groups is in the next combinatorics article (CMB-02).
- **Orders with a forbidden position for everyone.** "Nobody gets their own hat back" (derangements) needs inclusion–exclusion (CMB-02).
- **Permutations as moves.** A permutation can also be read as a rule that moves things around. Doing it twice, undoing it and finding when it repeats lead to cycles and the lcm of cycle lengths (NT-05). Sannemo's chapter covers this view [[book:PAPS:270|(p. 258 printed)]].
- **The k-th order in dictionary order** without listing the ones before it: CMB-03.
