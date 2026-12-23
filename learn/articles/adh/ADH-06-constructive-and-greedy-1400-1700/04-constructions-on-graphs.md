---
id: ADH-06.04
title: "Constructions on graphs"
level: L4
hard: false
prereqs: [ADH-06.03]
cues: ["constructions on graphs"]
---

> [!story]
> A canteen runs two dinner shifts. Some pairs of workers argue, and each worker has a list of the people they argue with. You must give everyone a shift so that no worker has **more** rivals in their own shift than in the other one. Is this always possible, and if so, how do you find it?
>
> You might try to split the workers so that no rivals share a shift. Three workers who all argue with each other make that impossible: with two shifts, two of them share. The request is weaker, and it can always be met.

This problem says nothing about how rivalries are arranged. There could be 100,000 workers and a tangled network. A graph construction like this is solved by finding a small repair step that always improves something, and repeating it.

A **graph** here is a set of points (people) joined by lines (rivalries). The words are explained in [[GR-01.01]].

### The picture

> [!picture] Guests moving between two rooms
> At a party, guests stand in two rooms. A guest who has more quarrel partners in their own room than in the other one walks next door. Each walk leaves fewer quarrels inside rooms. Sooner or later, nobody wants to move.
>
> | At the party | In the method |
> |---|---|
> | a guest | a vertex |
> | a quarrel | an edge |
> | a room | one of two groups |
> | quarrels across rooms | cross edges |
> | a guest walking | flipping one vertex |
> | nobody wants to move | the construction is finished |
>
> **Where the picture breaks:** real guests might all move at once and swap the problem to the other room. The method moves **one** vertex at a time, and the next guest looks at the rooms as they are now.

![Person 3 has two rivals in the same shift and none across, then moves to the other shift.](img/04.svg)

### The idea in plain words

Start anyhow, for example everyone in shift 1. While someone has more rivals beside them than across, move that person. Every such move increases the number of rivalries that are across the two shifts. That number cannot exceed the total number of rivalries, so the moving stops.

When it stops, nobody has more rivals beside them than across. That is exactly what was asked.

### A tiny example by hand

Five people, with rivalries 1-2, 1-3, 2-3, 3-4, 3-5 and 4-5. Everyone starts in shift 1. Person 1 has two rivals beside them and none across, so they move. Who moves next, and how many rivalries are across afterwards?

{{trace: ADH-06/04.trace.md}}

After two moves the count is 4, and no one wants to move. A full search of all 32 splits shows that 4 is also the largest possible here. That is luck. The method promises a split where nobody wants to move, not the one with the most cross rivalries. On other graphs it can stop earlier than the best.

### The precise method

1. Put every vertex in group 0.
2. For a vertex v, count neighbours in the same group and in the other group.
3. If same > other, move v to the other group.
4. Repeat steps 2 and 3 over all vertices until a whole pass moves nothing.

The strict sign matters. With same = other, moving v would not increase the cross count, and two vertices could shuffle for ever.

> [!pause] A vertex has 5 neighbours, 2 of them in its group. Does it move?
>
> <details class="answer">
> <summary>Compare both sides</summary>
>
> No. It has 3 across, which is more than 2 beside.
>
> </details>

### Why it works

> [!why] A number that only goes up and has a ceiling
> A process that increases a whole number on every step, with a known largest value, must end.

Moving v changes only the edges at v. An edge to a neighbour in the same group becomes a cross edge, and an edge across becomes inside. So the cross count changes by (same − other), which is at least 1 when we move. The cross count starts at 0 or more and never exceeds m, the number of edges. So there are at most m moves. When the loop ends, every vertex has been checked in a full pass with no move, so every vertex has same ≤ other.

A quantity that only moves one way like this is often called a **monovariant**. It is the growing twin of the invariant from [[ADH-06.02]]. An invariant proves a move cannot reach something. A monovariant proves a process stops.

### How to invent the repair move

Three questions find the move in most problems of this kind.

- **What makes a vertex unhappy?** Here, more rivals beside than across.
- **What is the smallest change that could help?** Move only that vertex.
- **What number goes up when I make it?** Cross edges, because the move turns inside edges into cross edges and back.

If the third question has no answer, the move may loop for ever. Try a different quantity: the sum of squared group sizes, the number of bad vertices, or a pair compared in dictionary order. If none works, the move is wrong, or the statement needs a smarter idea.

A related habit is to think about the best object. Choose the split with the most cross edges. If some vertex were unhappy, moving it would give a better split, which cannot exist. So the best split is good. This proves existence without any loop, and the loop is the same argument run step by step.

Note what the loop does **not** promise. On the five-person graph it happened to reach the best possible count. On other graphs it can stop at a split far from the best, since it only looks one move ahead.

### What it costs

There are at most m moves. The teaching loop does a full pass of O(n + m) per round, and each round except the last moves someone, so the worst case is about O(m · (n + m)). For 100,000 edges that is too slow. The compact program keeps a work list of vertices that currently want to move and updates neighbour counts after each move. Each move costs the degree of the moved vertex, so the total is O(n + m · D), where D is the largest degree.

### The code

{{code: ADH-06/04.teach.cpp region=solve}}

{{code: ADH-06/04.teach.cpp region=main}}

The compact version stores the difference "beside minus across" per vertex. A move flips that sign for the moved vertex and changes each neighbour by 2. Entries in the work list can go stale, so it rechecks before moving.

{{code: ADH-06/04.contest.cpp region=solve}}

Many splits are valid, so the test is a checker that verifies the promise for every vertex. A search over every possible split confirms that a valid one always exists.

### Example problem E1: lining up a round-robin

In a round-robin every pair of players plays once, with no draws. Line all the players up so that each one beat the next.

**Natural attempt.** Start with the player who won most, then pick someone they beat, and so on. This can strand you: the last player you choose might have beaten everyone left.

**Build one player at a time.** Keep a valid line for the players added so far. To add a new player v, walk the line from the front and stop before the first player that did **not** beat v. In other words, skip every player who beat v. Put v there.

Why is the new line valid? Everyone before the gap beat v, so the last of them beat v. The player just after the gap, if there is one, did not beat v, so v beat them. If there is no such player, v goes at the end after someone who beat v.

Try it with 1 beat 2, 2 beat 3, 3 beat 1, 3 beat 4, 4 beat 1 and 2 beat 4. Insert 2 after 1: line 1, 2. Insert 3: it beat 1, so it goes in front: 3, 1, 2. Insert 4: 3 beat 4, so skip 3; 4 beat 1, so place it before 1: 3, 4, 1, 2. Check the three results: 3 beat 4, 4 beat 1, 1 beat 2.

This is **induction used as an algorithm**. The proof that adding one player is always possible is exactly the program that adds it. Each insertion scans the line, so the whole method is O(n^2), and reading the n^2 results costs that much anyway.

### Example problem E2: a player with a short chain to everyone

In the same round-robin, show that some player A beats every other player either directly or through one player A beat.

Choose A with the **most wins**. Suppose some player B is not reached: B beat A, and B beat everyone A beat. Then B has all of A's wins plus the win over A, so B has strictly more wins. That contradicts the choice of A. So A works.

The construction is one line: count wins and take the largest. The extremal principle gave both the existence and the program.

### Where the picture breaks

The party moves work because a move affects only the edges at the moved vertex, so the gain is exactly (same − other). With a rule about three people at once, a single move would no longer have a clean gain, and the quantity might go down. Also, the method says nothing about making group sizes equal. Asking for equal sizes is a different and harder question.

### Mistakes and misconceptions

> [!watch] Moving at a tie
> A vertex has two rivals in each shift. Moving it gains nothing, and in the next round the count is again 2 against 2. If your rule says "move if it is not worse", it goes back and forth without end. Move only if the number of quarrels falls by at least 1.

> [!watch] Moving everybody at once
> Ada and Ben are rivals in shift 1. Both are unhappy, both move to shift 2, and there they meet again. This repeats for ever. After every **single** move the counts must be updated.

> [!watch] Taking the result for the best possible split
> On a ring of four the method may stop at 2 edges between the sides, although 4 are possible. It guarantees at least half of all edges, no more. The largest cut is a hard problem. Read whether "at least half" is enough.

> [!watch] Stopping after one round
> Vertex 1 was content. Then 5 moves to its side, and now 1 has two rivals there. If the loop is over, it stays unhappy. Go round again until a whole round brings no move.

> [!watch] Entering a rivalry only once
> For `1-2` you add 2 to the list of 1 and forget the other direction. Person 2 then seems to have no rivals and never moves, and the count of crossing rivalries is wrong. Add both directions, or count each edge from both ends.

> [!watch] Taking any player as the king
> Player 1 lost to 2, 3 and 4, and beat nobody. From 1 no one can be reached. The proof chooses the player with the **most** wins. Count the wins first, and take the largest.

> [!watch] Expecting two shifts of equal size
> In a star, the centre has rivalries with five others. The best split puts the centre alone in one shift: all five rivalries cross. If you force three and three, only three cross. The argument promises something about the rivals, nothing about the sizes.

### Check yourself

**1. What grows on every move?**

<details class="answer">
<summary>Edges between groups</summary>

The number of edges between the two sides, by at least 1. It can never be more than all edges, so the moves come to an end.

</details>

**2. Why at most m moves?**

<details class="answer">
<summary>A ceiling</summary>

The cross count starts at 0 or more and cannot exceed m.

</details>

**3. A vertex of degree 6 has 3 beside and 3 across. Move?**

<details class="answer">
<summary>Strictness</summary>

No. The move would leave the number of crossing rivalries at 3, and such moves could go on for ever.

</details>

**4. In the insertion method, where does a player go if everyone in the line beat them?**

<details class="answer">
<summary>Follow the scan</summary>

To the end of the line. The rule asks only that each player beat the next one. The last person in the line beat the newcomer, so this is satisfied.

</details>

**5. Why does the answer to the first question exist for every graph?**

<details class="answer">
<summary>Best split</summary>

The split with the most cross edges cannot be improved by a single move.

</details>

**6. Would the split still exist with three shifts and "no more rivals beside than in any other shift"?**

<details class="answer">
<summary>Same argument</summary>

Yes. Move a vertex to a shift with fewer rivals; inside edges strictly fall.

</details>

### Change one thing

Ask that each worker have at most one rival in their own shift, when everyone has at most three rivals. A worker with two or more rivals beside them has at most one across, so moving gains at least one cross edge. The same loop solves it, with the condition changed to same ≥ 2.

Next, graphs without loops, and permutations: [[ADH-06.05]].
