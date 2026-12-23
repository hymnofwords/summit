---
id: ADH-06.07
title: "Recasting the problem"
level: L4
hard: false
prereqs: [ADH-06.06]
cues: ["recasting the problem"]
---

> [!story]
> You have n cards. Each card has two numbers from 1 to n, one on each side. You must lay every card on the table so that the top faces show each number from 1 to n exactly once. Can it be done, and which side of each card goes up?
>
> There are 2^n ways to lay the cards. With n = 200,000 that is not something you can walk through. Choosing card by card also fails: an early choice can block a later number.

The problem is phrased about cards and faces. Phrased that way, there is no obvious structure to use. **Recasting** means saying the same problem in another language, where tools you know already work.

### The picture

> [!picture] Cards become roads
> Draw a town for every number. Each card is a road joining its two numbers. Choosing the top face of a card is the same as choosing which end of the road "gets" that road. You need every town to get exactly one road.
>
> | With cards | With roads |
> |---|---|
> | a number | a town |
> | a card with a and b | a road between a and b |
> | showing a | town a receives the road |
> | each number shown once | each town receives one road |
> | a card with the same number twice | a road that loops back |
>
> **Where the picture breaks:** real roads run both ways and cost something. Here the only thing that matters is which end claims each road, and each road can be claimed once.

![Numbers 1, 2, 3 form a ring of three cards, and numbers 4 and 5 hang from it.](img/07.svg)

### The idea in plain words

Look at each connected group of towns separately. Each town needs one road and each road serves one town, so the group must have exactly as many roads as towns. A group like that is a single ring with branches hanging from it. Branches have only one possible choice, and the ring has two, one in each direction.

A dead-end town has only one road, so it must take it. Remove that town and road. Repeat. What is left are pure rings.

### A tiny example by hand

Cards: A = 1 and 2, B = 2 and 3, C = 3 and 1, D = 3 and 4, E = 4 and 5. Which card is forced first?

{{trace: ADH-06/07.trace.md}}

Number 5 is only on card E, so E shows 5. After that, number 4 is only on D, so D shows 4. The ring of A, B and C remains, each town with two roads. Pick any card to show one of its numbers and the other two are forced.

### The precise method

1. For each number, list the cards that carry it and count them.
2. If any number has no card, answer no.
3. While some number has exactly one unused card, give that card to the number. Update the other number's count. If that count becomes zero and the number is not yet served, answer no.
4. The rest are rings: every unserved number has exactly two unused cards. Choose one card of one number in each ring, then continue step 3.

### Why it works

> [!why] Forced moves are safe, and rings have no dead end
> A dead-end card has one possible owner. Everything left has degree two.

A number with one remaining card can only be shown on that card. So step 3 never loses a solution. After it finishes, every unserved number has at least two cards. The number of unused cards equals the number of unserved numbers, because each step removes one of each, and they started equal. The total degree is twice the cards, so it is twice the numbers. If every degree is at least two and the average is two, all degrees are exactly two. So what remains is a set of disjoint rings. Each ring is orientable: once one card is placed, its neighbour is forced, and the chain goes round.

So the only way to fail is for some number to run out of cards, which the program detects.

### What it costs

Each card is examined a constant number of times from each of its ends. The method takes O(n) time and memory. A simple queue drives the forced moves.

### The code

{{code: ADH-06/07.teach.cpp region=solve}}

{{code: ADH-06/07.teach.cpp region=main}}

The compact version works component by component. It walks each component with a queue, records the card that joins each town to its parent, and notes the single extra card that closes the ring. It first rejects components whose road count differs from their town count, then assigns the extra card and shifts claims up the path to the root.

{{code: ADH-06/07.contest.cpp region=solve}}

The two programs print different valid lays. A checker confirms that each shown number is on its card and each number appears once. A search over all 2^n lays confirms which inputs are impossible.

### Example problem E1: count the points, not the solutions

Count the pairs of real numbers s and t, both strictly between 0 and 1, for which 2s + 5t and 3s + t are both whole numbers.

**Natural attempt.** Solve the two equations for every pair of whole values. It works, but you must find the range of the whole values and test each for 0 < s, t < 1.

**Recast as geometry.** The point (2s + 5t, 3s + t) equals s times (2, 3) plus t times (5, 1). As s and t range between 0 and 1, this fills the inside of a parallelogram with sides (2, 3) and (5, 1). A whole-number pair is a lattice point inside it. So we are counting **lattice points inside a parallelogram**.

Its area is the absolute value of 2 · 1 − 5 · 3, which is 13. Pick's theorem, a classic fact about lattice polygons that the geometry topics return to, gives the number inside: area minus half the points on the edges, plus 1. The edges (2, 3) and (5, 1) have no extra lattice points, since each pair is coprime. So the boundary holds only the 4 corners. The answer is 13 − 2 + 1 = 12. A program that tries all the whole pairs agrees.

### Example problem E2: colour the regions of circles

Draw any number of circles on paper. Colour the regions with two colours so that neighbouring regions differ.

**Recast.** Instead of colouring, label each region with how many circles contain it. Crossing a circle's boundary changes that label by exactly one, so it flips odd to even. Colour by parity and you are done. A question about colours became a question about counting. You could also prove it by adding circles one at a time and flipping the colours inside the new one.

The same move appears in graphs: to two-colour a graph, colour each vertex by the parity of its distance from a start.

### Choosing a language

When stuck, ask which of these fit.

- Objects with two choices become **edges**, and choices become directions.
- Pairs of numbers become **points**, and constraints become regions.
- "Every pair" and "no pair" become **graphs**, and colours become sides.
- Totals over ranges become **prefix differences**, as in [[DS-02.01]].

Each recast is worth trying for two minutes. If the new form has no known tool, drop it and try another.

### Worked example: a balance becomes a level

Given a row of zeros and ones, find the longest block with equally many of both. Take 0 1 1 1 0 0 1.

**Natural attempt.** Count zeros and ones for each block. That is quadratic.

**Recast.** Read a 1 as a step up and a 0 as a step down. Now the row is a walk through the mountains, and its heights are 0, −1, 0, 1, 2, 1, 0, 1. A block has equally many of both exactly if the walk **ends at the height where it began**.

So look for the same height at two places far apart. Height 0 occurs at the start, after 2 steps and after 6. So the longest block has length 6: 0 1 1 1 0 0. Height 1 occurs after 3, 5 and 7 steps and gives only 4.

The program stores the first place of each height and needs one pass. The word "equally many" has become the word "again".

### Where the picture breaks

The road picture suits this problem because each card joins exactly two numbers. A card with three numbers would be a three-way road, and the clean ring structure disappears. Then you would need matching, a harder tool.

### A second recast: the same cards as a matching

You could also say the cards and numbers form two groups, with a line from each card to its two numbers. A valid lay is then a **matching**: every card paired with its own number. Matching is a general tool that can handle cards with any number of faces.

It is also slower and harder to code. The road picture is better here because each card has exactly two numbers, and that structure lets the forced moves finish the work. This is the honest point about recasting: several languages may be correct, and the one that exposes the most structure gives the simplest program.

### Recast checks that catch mistakes

A recast is only useful if it is exact. Check three things before trusting it.

1. **Every original solution becomes a new solution.** Here each lay of the cards claims one town per road.
2. **Every new solution becomes an original one.** A claim of one road per town flips each card to the claimed number.
3. **The sizes survive.** n cards and n numbers become n roads and n towns, so your limits are unchanged.

If direction 2 fails, your new problem accepts answers the old one rejects. That is the usual failure, and a tiny example shows it quickly.

### Mistakes and misconceptions

> [!watch] Giving a card to a number at will
> Cards D = 3 and 4, E = 4 and 5. If you let E show 4 because it is the first card with a 4, number 5 has no card left. Number 5 was on E only, so it was forced. First serve all numbers with a single card, and choose only when none are left.

> [!watch] Forgetting cards with the same number twice
> Card 5 and 5 is a loop. Count it as two sides of the number 5, or it looks like a dead end.

> [!watch] Testing only the total
> Six cards and six numbers: four cards among the numbers 1 to 3, and two among 4 to 6. The total fits, but the second group has two cards for three numbers. Count cards and numbers for **each** connected group.

> [!watch] Using counts that are out of date
> After card E shows 5, number 4 has one card less. If you do not lower its count, it still seems to have a choice, never enters the queue, and the method stops too early. Lower the count at both numbers of each used card.

> [!watch] Recursing on long chains
> A chain of 200,000 cards can overflow a recursive search. Use a queue or a stack.

> [!watch] Stopping when the queue is empty
> In the ring 1-2, 2-3, 3-1 every number has two cards, so nothing is forced and the queue is empty from the start. "No answer" is wrong. Choose one card and one direction; after that, everything else in the ring is forced.

> [!watch] Adding the choices of separate groups
> Each ring can be laid in two ways. Three separate rings give `2 · 2 · 2 = 8` lays, since each choice combines with all others. If you add, you get 6. Independent choices multiply. For many rings reduce after each step.

### Check yourself

**1. Which structure does each good group have?**

<details class="answer">
<summary>As many roads as towns</summary>

Exactly one ring, with branches hanging on it. A connected group in which each road serves a different town has as many roads as towns, and that is one more than a tree has.

</details>

**2. Cards 1-2 and 1-2: answer?**

<details class="answer">
<summary>Two towns, two roads</summary>

Yes. One shows 1 and the other shows 2.

</details>

**3. Cards 1-1 and 1-1?**

<details class="answer">
<summary>Who serves 2?</summary>

No. Both cards can only show 1, so number 2 never appears.

</details>

**4. A group with four towns and three roads?**

<details class="answer">
<summary>Count first</summary>

Impossible. Each road can serve only one town, so three roads serve at most three of the four towns.

</details>

**5. How many ways are there for a single ring of five cards?**

<details class="answer">
<summary>Direction only</summary>

Two: all cards pass their number on clockwise, or all the other way.

</details>

**6. Why does a single loop card allow only one lay?**

<details class="answer">
<summary>Same number twice</summary>

Both directions show the same number, so they are the same lay.

</details>

### Change one thing

Ask for the number of valid lays. Each group that is a ring of length at least two has two directions, a loop ring has one, and branches have one. Multiply over groups. If any group fails, the count is zero.

Next, a different viewpoint inside the same problem: [[ADH-06.08]].
