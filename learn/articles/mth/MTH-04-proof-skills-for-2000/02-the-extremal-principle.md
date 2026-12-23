---
id: MTH-04.02
title: "The extremal principle"
level: L6
hard: true
prereqs: [MTH-04.01]
cues: ["extremal principle", "take the smallest one", "consider the largest", "there always exists a vertex", "every subgraph has a vertex of degree at most d", "degeneracy", "local maximum", "infinite descent", "tournament king"]
---

> [!story] The club with no lonely corner
> A club wants to seat its members by friendship. The organiser claims: "in every group you pick from our club, somebody has at most 2 friends inside that group". If true, she can seat people one at a time with very few clashes. How do you check a claim about **every** group when a club of 40 has about a trillion groups?

Some problems ask you to show that a thing with a nice property exists. The **extremal principle** says: look at the thing that is largest, smallest, longest or first. It is special, and its specialness is a free fact you can use. [[MTH-02.06]] met the smallest-element rule for whole numbers. Here it becomes a working tool, and often an algorithm.

### The picture: the record book

> [!picture] Nobody beats the record
> A sports club keeps one record. Look at its holder. Anyone who had done better would **be** the record holder. So the moment you can show that some small change would beat the record, you have a contradiction, or else the change is impossible.
>
> | In the club | In the proof |
> |---|---|
> | all attempts ever made | all candidate objects (finitely many) |
> | the score | the quantity you maximise or minimise |
> | the record holder | the extreme object |
> | "a small change would score higher" | the perturbation |
> | "but it is the record" | the property must already hold |

**Where the picture breaks.** A record book always has an entry. A set of real numbers need not have a largest member: the numbers below 1 have none. You need finiteness, or whole numbers bounded below, before you may say "take the largest".

> [!picture] Peeling an onion
> A second picture suits groups and graphs. Remove the person with the fewest friends, then the fewest among those left, and so on. The outside layers come off first. The toughest core shows itself at the end.
>
> | Onion | Graph |
> |---|---|
> | outer skin | a vertex of lowest remaining degree |
> | one layer off | delete it and lower its neighbours' counts |
> | the toughest layer | the largest count seen at the moment of removal |

**Where this picture breaks.** An onion has one centre. A graph may have several dense cores, or none.

### The idea in plain words

Choose the object that pushes some number as far as it goes. Ask what would happen if the property you want failed there. Usually you can then build an object that pushes the number further. That cannot be, so the property holds.

### A tiny example by hand

Six members. The friendships are 1-2, 1-3, 2-3, 3-4, 3-5, 4-5, 4-6 and 5-6. Peel the onion.

> [!pause] Predict
> Who is removed first, and whose count drops?
>
> <details class="answer">
> <summary>Look for two friends</summary>
>
> Members 1, 2 and 6 have two friends. Take member 1. Members 2 and 3 each lose one.
>
> </details>

{{trace: MTH-04/02.trace.md}}

The counts at the moments of removal never exceed 2. So the organiser's claim holds with the number 2.

![A six-vertex friendship graph made of two triangles joined by edges, with the removal order written beside each vertex.](img/02.svg)

### The precise version

The **degeneracy** of a graph is the smallest $d$ such that every non-empty set of vertices contains one with at most $d$ neighbours inside the set. The method is:

1. Keep every vertex's number of remaining neighbours.
2. Remove a vertex where this number is smallest.
3. Record the largest number seen at a removal.

{{code: MTH-04/degen.hpp region=peel}}

The `set` of pairs acts as a queue that can also update entries. That costs $O((n + m)\log n)$. A bucket array indexed by degree brings it to $O(n + m)$ when you need the speed.

### Why it works

> [!why] Look at the first member of a group to be peeled
> Any group has one member who leaves first. When that happens, the rest of the group is still there.

**The answer is large enough.** Take any group $S$. Look at the first member $v$ of $S$ to be removed: an extreme choice, the earliest. At that moment all of $S$ is present. So $v$ has at most its removal count of neighbours inside $S$, and that count is at most the recorded maximum.

**The answer is not too large.** Take the moment the maximum $d$ was recorded. The removed vertex had the fewest neighbours among those still present, namely $d$. So in that particular set **everyone** has at least $d$. No smaller number works.

Both halves are needed. The first shows the claim "at most $d$" is true. The second shows you cannot claim less.

> [!pause] Recap
> Two different extremes appeared: the first member of a group to leave, and the step with the largest count. Which one proves the lower bound?
>
> <details class="answer">
> <summary>The largest count</summary>
>
> The set present then is a witness in which every member has at least $d$ neighbours.
>
> </details>

### Example problem E1: two teams that mix

> Split people into two teams so that everyone has at least half of their friends on the **other** team. Show it is always possible.

Among all the splits, take one with the most friendships crossing between the teams. There are $2^n$ splits, so a largest exists. Suppose a person has more friends on their own side. Move them. Their same-side friendships now cross, their crossing ones no longer do, and the total rises. That beats the record. So no such person exists.

The proof does not tell you how to find the best split, and finding it is hard. You do not need it. Any split where no single move helps is enough:

{{code: MTH-04/teams.hpp region=flip}}

Each move raises the crossing count by at least one, and it can never pass $m$. So there are at most $m$ moves. A proof by extremes became a loop by replacing "the best" with "nothing small improves it".

One pass over the people is not enough. In the graph with edges 1-2, 2-3 and 2-4, a single pass leaves member 1 with their only friend on their own side.

### Example problem E2: the champion

> In a league everyone plays everyone once, with no draws. Show that someone beats every other player either directly or through one middle player.

Take the player $K$ with the most wins. Suppose player $X$ is out of reach: $X$ beat $K$, and $X$ also beat everyone $K$ beat. Then $X$ has at least one more win than $K$, against the record. So no such $X$ exists.

{{code: MTH-04/teams.hpp region=king}}

Note the direction of the claim. The top scorer is such a "king", yet a player can be a king without the top score.

### Worked example: descent with no solution

> Show that $x^2 + y^2 = 3z^2$ has no solution in positive whole numbers.

Suppose it has, and take the solution with the **smallest** $z$. A square leaves remainder 0 or 1 when divided by 3. The left side is divisible by 3, so both $x^2$ and $y^2$ leave 0. Then $x = 3p$ and $y = 3q$. Substituting gives $9p^2 + 9q^2 = 3z^2$, so $z^2 = 3(p^2 + q^2)$. So $z = 3r$, and $p^2 + q^2 = 3r^2$. This is a solution with a smaller $z$. Contradiction. The method is called **infinite descent**.

### Worked example: the longest path

> In a graph, every vertex has at least $d \ge 2$ neighbours. Show there is a cycle with at least $d + 1$ vertices.

Take a **longest** path that repeats no vertex, and let $v$ be its last vertex. Every neighbour of $v$ lies on the path. A neighbour outside it would extend the path, which beats the record.

So $v$ has at least $d$ neighbours among the earlier path vertices. Walk back from $v$ to the neighbour that sits farthest away. The stretch between them holds that neighbour, $v$, and the other $d - 1$ neighbours. That is at least $d + 1$ vertices, and the edge back to $v$ closes them into a cycle.

A program cannot find a longest path quickly. It does not need to. Walk forward to any unused neighbour until none is left. The last vertex then has all its neighbours on the path, which is the only property the proof used. [[ADH-08.03]] turns that walk into code.

This is the second time the same trade appeared. The proof takes a global extreme. The algorithm settles for a local one that still satisfies the key sentence.

### What it costs

The proof technique costs nothing to run. The programs do: peeling is near linear, the flip loop is $O(m \cdot (n + m))$ in the worst case as written, and finding the champion is $O(n^2)$. With $n = 2000$ that is four million reads.

### Where to look for the extreme

| The problem talks about | Try the extreme of |
|---|---|
| a path, a chain | the longest one, then its end points |
| a set of points or segments | the shortest distance, or the total length |
| equations in whole numbers | the smallest solution |
| a graph condition | the vertex of least or greatest degree |
| a process that might never stop | the best value ever reached |

For points, a case Engel also treats: match $n$ red points to $n$ blue points with non-crossing segments, no three points on a line. Choose the matching of **least total length**. Two crossing segments could be swapped into a shorter pair, by the triangle inequality. So the shortest matching never crosses.

### Where the picture breaks

"Take the largest" proves that something exists. It may give you no quick way to find it. The maximum cut above is the standard example: the record split exists, and computing it is NP-hard. Look for a weaker extreme that a simple loop reaches.

### Mistakes and misconceptions

> [!watch] Peeling the biggest first
> On a star with four leaves, removing the hub first records the number 4. The degeneracy is 1.

> [!watch] Using the first smallest degree as the answer
> A triangle with one tail has a vertex of degree 1, yet degeneracy 2. You must keep the maximum over all removals.

> [!watch] Assuming that the extreme object is unique
> In a ring of six people everyone has two friends, so the "person with the fewest friends" is six people. A proof that says "the others have more" is wrong here. Say "take **one** of the smallest", and use only `at least` for the others.

> [!watch] An extreme that does not exist
> "Take the smallest positive fraction in the set": for 1/2, 1/3, 1/4, … there is none, and the proof is built on nothing. A finite set always has a smallest element, and so does every non-empty set of positive whole numbers.

> [!watch] A change that leaves the rules
> "If we move Ada to the other team, there are fewer quarrels. Contradiction." But the teams must be equally large, and now they are not. The new arrangement must be **allowed**. Exchange two people instead, and compute again.

> [!watch] Non-strict improvement
> If a move can leave the score unchanged, the loop may cycle for ever. Move only when there is **more** on your own side, not equally many.

> [!watch] Turning the champion claim round
> Proved is: whoever has the most wins is a king. Now let A beat B and C, B beat C and D, C beat D, and D beat A. D has a single win, but reaches B and C through A, so D is a king too. "Every champion is a king" does not say "every king is a champion".

### Check yourself

**1. Compute.** What is the degeneracy of a tree with at least one edge?

<details class="answer">
<summary>Every part of a tree has a leaf</summary>

1. Any group of vertices forms a forest, which has a vertex with at most one neighbour inside.

</details>

**2. And** of a complete graph on 6 vertices?

<details class="answer">
<summary>Look at the whole graph</summary>

5. Every vertex has five neighbours, so nobody can be removed below that.

</details>

**3. Explain.** Why can the flip loop make at most $m$ moves?

<details class="answer">
<summary>Count crossing friendships</summary>

Each move raises the count by at least 1, it starts at 0 and cannot exceed $m$.

</details>

**4. What changes if** friendships have positive weights and you want at least half of each person's **weight** to cross?

<details class="answer">
<summary>Maximise the crossing weight</summary>

The same argument works with weights. The bound on the number of moves is no longer $m$; it relies on there being finitely many splits.

</details>

**5. True or false.** In a tree, the ends of a longest path are leaves.

<details class="answer">
<summary>Extend it</summary>

True. Another neighbour at an end would either lengthen the path or close a cycle.

</details>

**6. Predict.** In a league of three players where each beats one other in a circle, who is a champion?

<details class="answer">
<summary>All tie on wins</summary>

All three. Each beats one directly and the other through them.

</details>

**7. Find the gap.** "Take the longest path in this infinite graph."

<details class="answer">
<summary>Does one exist</summary>

An infinite graph may have paths of every length and no longest one.

</details>

### Change one thing

Use degeneracy to colour. Colour the vertices in the **reverse** of the peeling order. Each has at most $d$ already coloured neighbours, so $d + 1$ colours suffice. The same order lets you list all triangles quickly, since each vertex looks only at $d$ later neighbours.

Engel collects many geometric and number examples in [[book:ENG:53|ENG ch.3, from p. 39]]. The next lesson counts instead of choosing, in [[MTH-04.03]].
