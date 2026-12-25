---
id: ADH-06.08
title: "Changing your point of view"
level: L4
hard: false
prereqs: [ADH-06.07]
cues: ["changing your point of view"]
---

> [!story]
> Beads sit on a straight wire of length L. Each bead moves left or right at one unit per second. When two beads meet they bounce and reverse. A bead that reaches an end falls off. When does the last bead fall, and which bead is it?
>
> The natural attempt is to simulate every collision. With 100,000 beads there can be billions of bounces. Half-second meetings and rounding errors make it worse. Is there a way to look at this where collisions do not happen at all?

The trouble is that we follow beads by name. Change the thing you follow and the trouble disappears.

### The picture

> [!picture] Two walkers in a narrow corridor who swap parcels
> Two people walk towards each other in a corridor too narrow to pass. They meet, hand over their parcels, and turn back. To someone watching only the parcels, each parcel walks straight through.
>
> | In the corridor | On the wire |
> |---|---|
> | a parcel | a "ghost" that moves straight on |
> | the two walkers | two beads |
> | handing over parcels | a bounce |
> | walkers never swap places | beads keep their order |
> | the time the last parcel leaves | the time the last bead falls |
>
> **Where the picture breaks:** the walkers need a moment to hand over. The beads bounce instantly. A delay or a change of speed at each meeting would ruin the trick.

![Three beads on a wire, position across and time upwards: the beads turn at two meetings while the ghost of bead 1 walks straight on.](img/08.svg)

### The idea in plain words

When two identical beads bounce, it looks exactly like two beads passing through each other. So pretend they pass through: each "ghost" walks straight to an end. The set of positions at every moment is the same. So the time when everything has gone is the largest straight walk to an end.

The names need one more fact. Beads never cross, so their left-to-right order never changes. The number that fall off the left equals the number of ghosts that walk left.

### A tiny example by hand

The wire is 10 long. Beads 1, 2 and 3 start at positions 2, 5 and 9, moving right, left and left. Beads 1 and 2 meet at time 1.5. Which bead falls last?

{{trace: ADH-06/08.trace.md}}

The ghosts walk 8, 5 and 9. So everything is gone at time 9, as the table shows. Two ghosts walk left, so two beads fall on the left, and they are the two leftmost in order: beads 1 and 2. The longest left walk, 9, belongs to the second of them, so bead 2 falls last.

### The precise method

1. Sort beads by starting position.
2. Count the beads moving left, k. Track the longest left walk (its position x) and the longest right walk (L − x).
3. The finish time is the larger of the two.
4. If the longest left walk equals the finish, the k-th bead from the left falls then. If the longest right walk equals it, the (k+1)-th bead does.

Both can be true: two beads fall at the same moment at opposite ends.

### Why it works

> [!why] Ghosts carry the times, order carries the names
> Separate "when does something happen" from "to whom". Each question gets its own invariant.

At every moment, the multiset of bead positions equals the multiset of ghost positions, since a bounce only swaps the two names. So a bead falls exactly when a ghost does, and the last fall is at the longest ghost walk.

Beads cannot pass each other, so the order from left to right is fixed. A bead leaving on the left is always the current leftmost. So the beads that leave on the left are the first k in the order, and they leave one at a time, in that order. The k-th leaves when the last left ghost does. Similarly, the rest leave on the right, and the (k+1)-th leaves last among them.

### What it costs

Sorting costs O(n log n) and the rest is O(n). With L up to 10^9, times fit in `int` but `long long` removes all doubt.

### The code

{{code: ADH-06/08.teach.cpp region=solve}}

{{code: ADH-06/08.contest.cpp region=solve}}

The check program does the real bouncing, doubling all positions so that meetings happen at whole steps. It agrees on 1,000 random wires.

### Example problem E1: the dog between two friends

Two friends start 12 km apart and walk towards each other, one at 2 km/h and one at 4 km/h. A dog runs back and forth between them at 9 km/h until they meet. How far does the dog run?

**Natural attempt.** Work out each leg of the dog's run and add them. The legs shrink for ever, which is a sum of infinitely many terms.

**Change what you follow.** The dog runs at 9 km/h for exactly as long as the friends walk. They close the 12 km at 6 km/h, so the walk takes 2 hours. The dog runs 18 km. Its path, with all its turns, never matters.

The lesson: find the quantity that stays simple. Here it is **time**, not the dog's legs.

### Example problem E2: move the floor, not the walkers

You are told that two things move on a conveyor. Sit on the belt. Now the belt is still and everything else moves at adjusted speeds. A drifting object is at rest, so any question about meeting it becomes easier. The same trick appears in array problems: "add 1 to every element except one" is the same as "subtract 1 from that one", because only differences matter. In sorting problems, "shift every value by the same amount" rarely changes the answer, so shift the values to begin at zero.

This is a change of **reference frame**. It costs nothing and often deletes half the moving parts.

### Example problem E3: add contributions instead of pairs

Points sit on a line at 1, 4, 6 and 11. Find the sum of the distances between all pairs.

**Natural attempt.** Look at each of the six pairs. With 200,000 points there are about 2 · 10^10 pairs, far too many.

**Change the question.** Do not ask what each pair walks. Ask how often each **gap** is walked. The gap between the second and third point is crossed by every pair with one point on the left and one on the right. With k points on the left and n − k on the right, that is k(n − k) pairs.

The gaps are 3, 2 and 5. Their counts are 1 × 3, 2 × 2 and 3 × 1. So the sum is 3 · 3 + 2 · 4 + 5 · 3 = 32. A direct count over the pairs agrees. The method takes O(n log n) for sorting and O(n) for the gaps, and needs care with types. With coordinates up to 10^9 the total can reach about 10^19, which is beyond `long long`, so read the limits before choosing.

**Why it works.** A pair's distance is the sum of the gaps between its two points. Swapping the order of the two sums, over pairs and over gaps, keeps the total the same. Nothing was approximated.

> [!pause] How would you do the same for all pairs in a tree?
>
> <details class="answer">
> <summary>Think of an edge as a gap</summary>
>
> Each edge splits the tree into s vertices and n − s. It is used by s(n − s) pairs. Add weight times that product over edges.
>
> </details>

### Ways to change the view

- Follow something that does not interact (ghosts, parcels, time).
- Count contributions: instead of asking what each pair does, ask how often each element is used.
- Reverse time, as in [[ADH-06.01]].
- Swap the roles: ask "which queries does this element affect?" instead of "which elements does this query use?".

### Worked example: run the film backwards

A fence has six boards. First someone paints boards 1 to 4 red, then 3 to 6 blue, then 2 to 3 green. What does it look like at the end?

**Natural attempt.** Follow the painter. Board 3 is painted three times. With 200,000 strokes over long stretches, that is far too much paint.

**Backwards.** The last stroke is certainly visible. Boards 2 and 3 are green and finished. The stroke before it can only colour boards that are still open: 4, 5 and 6 become blue. The first stroke gets what remains: board 1 becomes red. Result: red, green, green, blue, blue, blue.

Now each board is painted once. The program only needs to jump quickly to the next open board, and a disjoint set union does that.

The same trick helps when roads are **removed** one by one and you are asked for the connected parts. Backwards, roads are added, and adding is easy. So whenever deleting is hard, ask whether you may know all the questions in advance and read them from the end.

### Worked example: ask each number where it rules

Add up the smallest value of every block of 3, 1, 2.

**Natural attempt.** List the six blocks: 3, 1, 2, then 1, 1, and 1 for the whole. The sum is 9.

**From the number's point of view.** In how many blocks am I the smallest? The 1 may start at 2 places and end at 2 places, so it rules in 4 blocks. The 3 and the 2 rule only when they are alone. So 3 · 1 + 1 · 4 + 2 · 1 = 9. ✓

For long lists each number needs only the nearest smaller one on its left and on its right. A stack finds them all in one pass. With equal values, be strict on one side only, or blocks are counted twice.

### Where the picture breaks

The ghost trick needs the beads to be identical for time questions, and to reverse instantly at full speed. If beads have different speeds, a bounce exchanges speeds in a more complex way, and the positions no longer match straight walkers. Order preservation survives, but the times do not.

### Mistakes and misconceptions

> [!watch] Keeping the names on the ghosts
> Ghost 1 walks from 2 to the right end and arrives at time 8. But bead 1 bounces at time 1.5 and falls on the left. Ghosts tell you **when** something falls, never **who**. The names come from the order on the wire.

> [!watch] Forgetting to sort
> The beads never pass each other, so the order on the wire stays. If the input lists the positions 9, 2, 5, "the first `k` beads" means nothing. Sort by position, and keep the original numbers beside them.

> [!watch] Counting from the wrong side
> Two ghosts walk left, so two beads fall on the left: the two **leftmost** ones, in this order. If you match the last left time to the first bead, you name bead 1 instead of bead 2. The leftmost bead falls first on the left side.

> [!watch] Missing a tie
> On a wire of length 10, one bead at 3 walks right and one at 7 walks left. Both ghosts need 7. Two beads fall at the same moment, and a program that keeps only one maximum prints one name. Compare both sides, and print both if they are equal.

> [!watch] Simulating with decimals
> Beads at 2 and 5 meet at time 1.5, at 3.5. With many beads the rounded meeting points decide who turns first, and one bead slips past another. If you must simulate, double all positions: then all meetings happen at whole numbers.

> [!watch] Forgetting that `k` can be 0
> Nobody walks to the left, so "the position of the `k`-th bead from the left" asks for the 0-th one and reads in front of the array. Treat the case separately: only the group walking to the right counts.

> [!watch] Measuring to the nearest end
> The bead at 2 walks to the right on a wire of length 10. Its ghost needs 8, not 2: it goes in **its** direction, whatever end is nearer. With the smaller distance you get 5 instead of 9 as the final time.

The most useful change of view for "sum over all blocks" is to ask how often each value counts: [[DS-12.06]].

### Check yourself

**1. Which bead leaves first on the left?**

<details class="answer">
<summary>Order is fixed</summary>

The leftmost one. No other bead can get past it.

</details>

**2. One bead at position 0 moving left, wire length 10. When does it fall?**

<details class="answer">
<summary>At once</summary>

At time 0. It already stands at the end.

</details>

**3. Why does a bounce not change the set of positions?**

<details class="answer">
<summary>Swap of names</summary>

Exchanging directions is the same as exchanging labels.

</details>

**4. The dog runs at 15 km/h instead. How far?**

<details class="answer">
<summary>Same time</summary>

30 km. The walkers still need two hours, and the dog runs the whole time.

</details>

**5. When is changing reference frame useless?**

<details class="answer">
<summary>Different speeds everywhere</summary>

When no single shift simplifies every object.

</details>

**6. What answers "who" in the bead problem?**

<details class="answer">
<summary>Not the ghosts</summary>

The fixed order along the wire: beads never pass each other.

</details>

### Change one thing

Put the beads on a circle instead of a wire. Ghosts still give the set of positions, but now order is fixed only up to rotation. Every time a ghost passes the zero mark, the names rotate by one. Count those passes to find which bead is where.

The last section turns to mirrors: [[ADH-06.09]].
