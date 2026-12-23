---
id: ADH-06.03
title: "Exchange proofs"
level: L4
hard: false
prereqs: [ADH-06.02]
cues: ["exchange proofs"]
---

> [!story]
> You stack n crates in one tall column. Crate i has a weight and a strength. The **strain** of a crate is the total weight resting on it minus its strength. A large strain means a crushed crate. Choose the order so that the worst strain in the column is as small as possible.
>
> Trying every order works for ten crates, which is 3,628,800 orders. For 200,000 crates the number of orders has more than a million digits. You need a rule that says which of two crates goes higher.

Two natural rules fail. "Strongest at the bottom" ignores weight. "Lightest on top" ignores strength. The right rule uses both, and an **exchange proof** shows why it cannot be beaten. The same kind of argument appeared in [[GRD-01.06]] and [[GRD-02.02]]. Here you will derive the sort key yourself.

### The picture

> [!picture] Two neighbours swapping places in a queue
> Two people stand next to each other in a long queue and swap. Everyone in front of them notices nothing. Everyone behind them notices nothing either, because the same two people are still ahead. Only the two swappers can be better or worse off.
>
> | In the queue | In the stack of crates |
> |---|---|
> | the two swappers | two neighbouring crates A and B |
> | people in front | crates above, total weight W |
> | people behind | crates below, which still carry A and B |
> | how long each swapper waits | the strain on each of the two |
>
> **Where the picture breaks:** in a queue the two swappers only care about themselves. In the stack you care about the **worst** strain, so a swap is good if it lowers the larger of the two, even if one crate gets worse.

![Two stacks differing only in the order of crates A and B, with the same weight above and below.](img/03.svg)

### The idea in plain words

Compare two neighbouring crates. Work out how bad the worse of them is in each order. If one order is never worse, apply that rule everywhere and sort. The rule turns out to be: put the crate with the smaller **weight plus strength** higher.

An exchange proof has a fixed shape. Take any best answer. Find two neighbours that disagree with your rule. Swap them and show nothing got worse. Repeat until the answer agrees with your rule.

### Deriving the key

Let W be the weight above the pair. Put A on top of B. A carries W, so its strain is W − sA. B carries W plus A, so its strain is W + wA − sB.

Swap them. B's strain becomes W − sB and A's becomes W + wB − sA.

Now compare the two worst values. We want conditions under which A on top is at least as good:

max(W − sA, W + wA − sB) ≤ max(W − sB, W + wB − sA).

The first term on the left, W − sA, is at most W + wB − sA, which appears on the right, because weights are positive. So it causes no trouble. The second term on the left, W + wA − sB, is at most W + wB − sA exactly when wA + sA ≤ wB + sB. So if A has the smaller sum, both terms on the left are covered. A goes on top.

The weight W cancels out of the comparison. That matters: the rule does not depend on where in the stack the pair is, so one sort order is right everywhere.

### A tiny example by hand

Four crates: A weighs 7 and has strength 2; B weighs 2, strength 4; C weighs 4, strength 9; D weighs 3, strength 1. The sums are A 9, B 6, C 13, D 4. So from the top the order is D, B, A, C.

Predict where the worst strain will be before reading the table.

{{trace: ADH-06/03.trace.md}}

The worst value is 3. It appears twice, on A and on C. Compare the two tempting rules. Sorting by strength, weakest on top, gives D, A, B, C with a worst strain of 6. Sorting by weight, lightest on top, gives B, D, C, A with a worst strain of 7. All 24 orders confirm that 3 is the best possible.

### The precise method

1. Read each crate's weight w and strength s.
2. Sort by w + s, smallest first. This is the order from top to bottom.
3. Walk down, keeping the weight above. Record the largest of (weight above − s).
4. Print that maximum. It may be negative: every crate then has strength to spare.

### Why it works

> [!why] Any best answer can be turned into the sorted one
> Each swap of a wrongly ordered neighbouring pair makes nothing worse and removes one inversion. A list has only finitely many inversions.

Take an order with the smallest possible worst strain. If it is not sorted by w + s, some neighbouring pair has the larger sum on top. Swap the pair. By the calculation above, the worse of their two strains does not rise. Every other crate keeps the same set of crates above it, so its strain is unchanged. The new order is still best.

A swap of neighbours fixes exactly one out-of-order pair and leaves all others as they were. So the number of inversions drops by one each time. It cannot drop below zero, so after finitely many swaps the order is sorted and still best.

There is a tidier way to say the same thing, called the **extremal principle**. Among all best orders, choose the one with the fewest inversions. If it had a wrongly ordered neighbouring pair, swapping would give a best order with fewer inversions, which is impossible. So it has none. Picking the most extreme object and showing that any imperfection would let you do even better is a tool you will use again.

### What it costs

Sorting costs O(n log n) and the sweep O(n). Weights and strengths up to 10^9 with n up to 200,000 can make the load above reach 2 · 10^14, so use `long long` for the load and the strain.

### The code

{{code: ADH-06/03.teach.cpp region=solve}}

{{code: ADH-06/03.teach.cpp region=main}}

The starting value of `worst` is a very negative number, not zero, because all strains can be negative. The compact version stores w + s as the sort key and recovers s as key − w.

{{code: ADH-06/03.contest.cpp region=solve}}

Both agree with a program that tries every order of up to seven crates.

### Example problem E1: cables that do not cross

Two charging points sit at (0, 0) and (4, 0). Two sockets sit at (4, 3) and (0, 3). Connect each point to its own socket with a straight cable so that no two cables cross.

**Natural attempt.** Connect point 1 to socket 1 and point 2 to socket 2. The cables form an X, with total length 10.

**Exchange.** Swap the two sockets. The cables are now two parallel uprights of total length 6, and they no longer cross. In general, whenever two cables cross, swapping their ends gives a shorter pair, by the triangle inequality.

That settles existence for any number of points and sockets, with no three on a line. Among all the finitely many ways to connect them, choose the shortest total. It has no crossing, because a crossing could be uncrossed to make it shorter. The proof is three sentences and uses the extremal principle from above.

To **build** it, start from any matching and keep uncrossing. Each swap shortens the total, and there are finitely many matchings, so the process stops. This is correct but can be slow. For a large input you would look for extra structure, such as points and sockets on two parallel lines, where sorting both by coordinate works at once.

### Example problem E2: check the exchange before you trust it

A student claims: "to minimise the total waiting time, do the longest job first". Test it with a swap. Jobs of length 3 and 1, with the long one first, wait 0 and 3. In the other order they wait 0 and 1. The swap makes things better, so the claim is false, and the calculation has told you the correct rule. Always try your exchange on a pair of small numbers before writing the sort.

### Where the argument can fail

An exchange proof needs the effect of a swap to stay local. If crate strength were lost each time a neighbour is added, or if the cost depended on the positions of far-away items, the swap would change more than two values. Also the comparison must be consistent: if A should precede B and B should precede C, then A must precede C. A rule built from a single key, such as w + s, is consistent automatically. A rule that compares pairs by a formula might not be, so check it.

### How to find the key when you cannot see it

You will not always guess w + s. There is a routine that works on many ordering problems.

1. Write the cost of the order AB and of the order BA for two items with letters, as above.
2. Set "AB is no worse than BA" as an inequality.
3. Move everything about A to one side and everything about B to the other. If you can, each side is the key.
4. If you cannot separate them, try a few numeric examples and look for a rule, then verify it with brute force.

Step 3 worked here because W cancelled. When a shared quantity does not cancel, the right order can depend on where the pair sits, and sorting alone is not enough.

Next comes the step people skip. A comparison used by `std::sort` must be **consistent**. If A comes before B and B before C, then A must come before C. Also, when neither of two items should come first, call them equivalent; equivalence must be consistent in the same way. A key such as w + s meets this because numbers compare consistently. A rule written as a product of two differences may not, and then `std::sort` can misbehave in ways that look random. If your rule compares pairs, test three items at a time in a brute force before trusting it.

The same discipline protects the proof. The argument that "any best order can be turned into the sorted one" needs a sorted order to exist.

### Mistakes and misconceptions

> [!watch] Looking at one crate only
> After the exchange crate A carries less, and you say "better". But crate B carries more now, and the question is about the **largest** load. Show that the larger of both loads does not grow.

> [!watch] Not mentioning the others
> You compare the two exchanged crates and stop. A reader asks: and those below? Their load is the sum of everything above them, and this sum has not changed. This one sentence belongs to every proof with an exchange.

> [!watch] Insisting on one order for a tie
> Two crates have the same weight plus strength. Both orders are equally good. With `<=` in the comparison each one claims to come first, and `sort` may crash. Use `<`, and let ties stand as they are.

> [!watch] Starting the worst strain at zero
> A single crate has the strain `0 - strength`, for example -5. If the maximum starts at 0, you print 0. The strain may well be negative when all crates are strong. Start with the smallest value of the type, or with the first crate.

> [!watch] Adding up weights in `int`
> 200,000 crates of 10^9 weigh 2 · 10^14 together. In 32 bits the sum turns negative after three crates, and the heaviest stack seems the lightest. Keep the running weight in `long long`.

> [!watch] Testing the rule only on the sample
> "The stronger crate goes to the bottom" passes the sample. For A (weight 1, strength 5) and B (weight 9, strength 4) it puts A below, with the strain `9 − 5 = 4`. The other way round it is `1 − 4 = −3`. Compare the rule with **all** orders for a few random crates.

> [!watch] Sorting by strength alone
> Take A with weight 10 and strength 1, and B with weight 1 and strength 2. "Weaker crates on top" puts A above B, and B carries 10 with strain 8. The other way round the worst strain is 0. The weight you put on others counts as well, which is why the rule uses the sum.

### Check yourself

**1. Which crate goes on top: weight 5 strength 1, or weight 2 strength 3?**

<details class="answer">
<summary>Compare sums</summary>

Sums are 6 and 5, so the second goes on top.

</details>

**2. Why does W drop out of the comparison?**

<details class="answer">
<summary>Both orders share it</summary>

It is added to every term on both sides of the comparison, so it cannot change which side is larger.

</details>

**3. How many inversions does one neighbour swap remove?**

<details class="answer">
<summary>Only that pair changes order</summary>

Exactly one: the pair that is exchanged. Every other pair keeps its order, because no other person moves.

</details>

**4. Why does uncrossing two cables terminate?**

<details class="answer">
<summary>A quantity that only falls</summary>

Each step makes the total length strictly smaller, so no matching occurs twice. There are only finitely many matchings, so the process ends, and at the end nothing crosses.

</details>

**5. What does the extremal principle choose here?**

<details class="answer">
<summary>The most ordered best answer</summary>

Among all best orders, the one with the fewest inversions. If it had an inversion, an exchange of neighbours would give an equally good order with one inversion fewer: a contradiction.

</details>

**6. Name one change that breaks the locality of a swap.**

<details class="answer">
<summary>Far-away effects</summary>

A cost that depends on the absolute position, or on the whole list. For example, if each crate also pays for its place number, an exchange may shift costs that the comparison of the two does not see.

</details>

### Change one thing

Ask to minimise the **sum** of positive strains instead of the maximum. The swap now compares sums of two terms, and w + s stops being enough. Try crates A and B with small numbers and you will find cases where neither order wins for every W. The key is tied to the goal, so derive it again.

Next: build things on graphs, where the exchange is a single vertex moving sides, in [[ADH-06.04]].
