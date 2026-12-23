---
id: ADH-06.09
title: "Symmetry"
level: L4
hard: false
prereqs: [ADH-06.08]
cues: ["symmetry"]
---

> [!story]
> You have n points on a map with whole-number coordinates. A garden designer asks whether there is a vertical line that reflects the whole set onto itself, and if so where.
>
> A line could be anywhere, and there are infinitely many. Trying every possible line is not an option. But symmetry gives information away for free.

**Symmetry** means that some action, such as a reflection, leaves an object looking the same. When you have it, you only need to study half. When you do not have it, you can often create it.

### The picture

> [!picture] A folded paper cut-out
> Fold a sheet and cut a shape through both layers. Open it and the two halves match along the crease. If a hole is on one side, there is a hole opposite. The two outermost holes are partners.
>
> | On the paper | With the points |
> |---|---|
> | the crease | the mirror line |
> | a hole and its twin | a point and its reflection |
> | holes on the crease | points whose reflection is themselves |
> | leftmost and rightmost holes | the pair that pins the crease |
> | a missing twin | no symmetry at this crease |
>
> **Where the picture breaks:** paper has a real crease you can choose by eye. In the problem the crease is computed from numbers, and only one candidate can work.

![Five points, with a dashed vertical line at x equals four reflecting them onto each other.](img/09.svg)

### The idea in plain words

If a mirror exists, it must swap the leftmost point with the rightmost, because reflection turns left into right. So the line sits halfway between the smallest and largest x. That leaves only one candidate. Check every point for its twin.

The outermost elements again decide: this is the extremal principle from [[ADH-06.03]], now with a mirror.

### A tiny example by hand

Points (1,0), (3,2), (4,4), (5,2) and (7,0). The smallest x is 1 and the largest is 7. So twice the line's position is 8. A point at (x, y) needs a partner at (8 − x, y). Which point is its own partner?

{{trace: ADH-06/09.trace.md}}

All five have partners. The point (4, 4) lies on the mirror, so it is its own twin. The line is x = 4.

### The precise method

1. Put all points in a set.
2. Let s = smallest x + largest x. This is twice the mirror position, so no fractions appear.
3. For each point (x, y), check that (s − x, y) is in the set.
4. If every check passes, answer yes with s.

### Why it works

> [!why] Only one candidate exists
> A reflection preserves the set, so it must send the minimum to the maximum.

Suppose a vertical mirror at position a maps the set onto itself. A reflection sends x to 2a − x, which reverses order. So the smallest x goes to the largest x: 2a − low = high, hence 2a = low + high. Any mirror that works has this value. So checking one candidate is complete. If the candidate fails, no other can succeed.

The set may contain points with fractional mirrors, for example low 0 and high 1, giving a = 0.5. Working with s = 2a keeps everything whole.

### What it costs

Building the set takes O(n log n), and each lookup O(log n). Coordinates up to 10^9 give s up to 2 · 10^9, which overflows a 32-bit `int`. Use `long long`.

### The code

{{code: ADH-06/09.teach.cpp region=solve}}

The compact version sorts the list, reflects it, sorts again and compares.

{{code: ADH-06/09.contest.cpp region=solve}}

A slow program that tries every doubled position in a range agrees on 1,000 random sets.

### Example problem E1: a game on a ring of stones

Stones sit in a circle. Two players alternate. A move takes one stone, or two stones that are next to each other. The player who takes the last stone wins. Who wins with n stones?

With n = 1 or 2, the first player takes everything. For n ≥ 3 the **second** player wins, by copying across the circle.

After the first move, the ring is broken into a line of n − 1 or n − 2 stones. The second player takes one stone, or two, in the exact middle of that line, leaving two equal arcs. From then on, whatever the first player does in one arc, the second does in the matching place of the other. The mirrored move is always legal, since that arc is untouched. So the second player always has a reply, and takes the last stone.

To take the middle, use parity: the line has n − 1 or n − 2 stones, and the reply removes one stone if that number is odd, two if it is even. A full search of all positions up to n = 14 confirms that only n = 1 and 2 are first-player wins.

### Example problem E2: the shortest walk via a river

Your cabin is 2 units north of a straight river, and a friend's cabin is 4 units north of it, 8 units further east. You walk to the river and then to your friend. How short can the walk be?

**Reflect.** Put your friend's cabin south of the river by the same 4 units. Any walk that touches the river and ends at the friend has the same length as the walk ending at the reflected point. The shortest way to the reflected point is a straight line. Its length is the square root of 8^2 + 6^2, which is 10. It touches the river at 8/3 units east of you.

You invented symmetry that was not there, and it removed the calculus.

### Symmetry in counting

Pairing is symmetry too. To add 1 + 2 + ... + 100, pair 1 with 100, 2 with 99, and so on. To see why a number has an odd number of divisors only when it is a perfect square, pair each divisor d with n/d; only the square root pairs with itself.

### Worked example: how many openings are really different?

In noughts and crosses the first two moves can be made in 9 · 8 = 72 ways. But the board can be turned four ways and mirrored, which makes 8 symmetries. How many openings differ in earnest?

The first move is a corner, an edge or the centre: only 3 kinds.

- **Centre.** The reply is a corner or an edge: 2.
- **Corner.** The mirror along its diagonal remains. The other eight fields fall into 5 kinds: the opposite corner, the centre, a near corner, a near edge, a far edge.
- **Edge.** The mirror through its middle remains, and again there are 5 kinds.

Together 12 in place of 72. Notice that 72 / 8 would be 9, which is wrong. Positions that are their own mirror image have fewer than eight copies. So never just divide. In a program, produce all eight images, and store only the smallest one as the representative.

### Worked example: fix one to break the tie

Ten people are to be split into two teams of five. Choosing one team gives 252 results, but each split appears twice, since the teams have no names. The remedy: put the first person into team one, always. Then choose 4 companions from 9, which gives 126.

In a search this rule saves more than a factor of two. With k teams without names there are k! copies of each split. The rule "the first free person always starts the next team" removes them all, without a table of what has been seen.

### Worked example: symmetry instead of calculation

A hundred passengers board a plane with a hundred seats. The first has lost their ticket and takes a random seat. Everyone after that takes their own seat if it is free, and a random free one otherwise. How likely is it that the last passenger sits in their own seat?

Look at seats 1 and 100. As long as neither is taken, anyone who has to choose at random picks each of them with the same chance. Once seat 1 is taken, all later passengers find their own seats. Once seat 100 is taken, the last one has lost. One of the two is taken first, and nothing distinguishes them. So the chance is 1/2.

With two, three, four or five passengers a full calculation also gives 1/2 each time. The symmetry between two seats replaced a sum with a hundred terms. Ask in every question about chance: **which two things could I swap without anyone noticing?**

### Where the picture breaks

The paper picture assumes one straight crease. A set can have several kinds of symmetry, or a rotation instead of a reflection. A vertical line test says nothing about diagonal mirrors. Name the exact action the statement means.

### Example problem E3: symmetry that halves a search

The queens puzzle asks for the number of ways to place n queens on an n by n board so that none attack each other. The plain search places one queen per row, as in [[SRC-04.02]].

**Mirror the board.** Reflect a solution left to right. Columns swap, and diagonals swap direction, but queens still do not attack. So solutions come in pairs: one with its first-row queen in the left half, one in the right half. You only need to count the left half and double.

**The odd case.** With odd n, the middle column is its own mirror. Count it separately and do **not** double it. For n = 5, the left two columns give 4 solutions, the middle gives 2, and 2 × 4 + 2 = 10, which matches the full count. For n = 8, the left half gives 46, and 2 × 46 = 92. A check over all permutations confirms both.

The mirror was not something the statement said. You found it in the rules, then used it to cut the work nearly in half. Before you double, prove that no solution is its own mirror, or count those once. Here no solution is its own mirror when n > 1, since every queen would have to stand in the middle column. The solutions that start in the middle mirror onto each other, so counting them once is right.

### Mistakes and misconceptions

> [!watch] Taking the mean for the mirror line
> The points 0, 1, 9 and 10 plus a second one at 0: the mean is 4, but the only possible mirror stands at 5, halfway between the smallest and the largest. Then test whether every point has its partner.

> [!watch] Forgetting `y`
> The points (1, 0) and (7, 5) fit in `x`: `1 + 7 = 8`. But a vertical mirror keeps the height, and 0 is not 5. A test on `x` alone says "symmetric". Look for the whole point `(8 - x, y)`.

> [!watch] Dividing by two too early
> Smallest 2, largest 9: the mirror stands at 5.5. Integer division makes it 5, and no point finds its partner. Keep the sum `s = 11`, and compute the partner as `s - x`. No fraction ever appears.

> [!watch] Ignoring how often a point occurs
> Points (1, 0), (1, 0), (7, 0): as a set they are symmetric. If each entry needs its own partner, one is missing. Read which one is meant. For the second kind, compare the **counts** of a point and its twin.

> [!watch] Mirroring before there is a centre
> In the ring game the second player wants to copy moves. But after the first move the rest is one arc and not yet two equal parts. First take the middle of that arc, then copy. Without this step the first copied move may be impossible.

> [!watch] Copying a move that is not allowed
> The mirror strategy works only if your copy is always legal. If a move reaches over the axis, its twin overlaps it, and you are stuck. Prove this point before you trust the strategy: a move and its twin must never disturb each other.

> [!watch] Demanding a different partner
> The point (4, 4) stands on the mirror, and its partner is itself. A program that removes pairs and asks for **another** point reports "not symmetric". Points on the axis are fine alone.

### Check yourself

**1. Smallest x is 2 and largest is 9. What is twice the mirror?**

<details class="answer">
<summary>Add them</summary>

11, the sum of the two extremes: 2 + 9.

</details>

**2. Why is there at most one vertical mirror for a finite set?**

<details class="answer">
<summary>Order reverses</summary>

The leftmost point must go to the rightmost one. That fixes the line halfway between them, so there is only one candidate.

</details>

**3. With 4 stones, who wins?**

<details class="answer">
<summary>Ring of at least three</summary>

The second player. After the first move the ring has become a line, and the second player takes the middle, so that two equal parts are left. From then on every move can be copied. Only 1 and 2 stones are wins for the first player.

</details>

**4. In the river walk, what if both cabins were on opposite sides?**

<details class="answer">
<summary>No reflection needed</summary>

Then no reflection is needed. The straight line between the cabins crosses the river by itself, and no way is shorter than a straight line.

</details>

**5. How do you test symmetry about a point instead?**

<details class="answer">
<summary>Both coordinates</summary>

The partner of (x, y) is (s − x, t − y), with t the sum of extreme y values.

</details>

**6. Which divisor of 36 pairs with itself?**

<details class="answer">
<summary>Only the root</summary>

Only 6 pairs with itself.

</details>

### Change one thing

Ask for a horizontal mirror. Swap x and y and run the same program. Ask for a diagonal mirror y = x + c. Reflection sends (x, y) to (y − c, x + c), and the constant comes from comparing the extremes of x with those of y. Derive it once, on paper, before coding.

That completes the nine strategies. The article summary and practice tasks bring them together.
