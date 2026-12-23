---
id: GR-05.05
title: "Can an edge be in some MST or every MST"
level: L4
hard: false
prereqs: [GR-05.04]
cues: ["can an edge be in some MST or every MST", "edge in every MST", "edge in some MST", "edge in no MST", "equal weights", "weight classes", "ties in Kruskal", "candidates and taken", "count minimum spanning trees", "number of MSTs modulo", "make the MST unique", "increase weights by one", "all MSTs have the same weights", "multiset of weights of an MST", "Kruskal with all tie orders", "bridge among equal weight edges", "Matrix tree theorem", "spanning trees of a contracted multigraph"]
---

> [!story] The committee with ties
> A town council has to pick contractors to build bridges. Several contractors quote exactly the same price. The council is allowed to choose any of them, as long as the total stays as small as it can be. Some contractors can never be hired: someone cheaper already covers the same ground. Some can be hired in one valid plan and left out in another. And some are indispensable, because without them a district would be cut off at that price. The council wants to know, for a plan, how many different valid plans there are, and how much it would take to make the plan unique.

When all costs are different the minimum spanning tree is unique ([[GR-05.04]]). With equal costs there can be many. This section explains the structure of **all** cheapest networks, using Kruskal's run cut into classes of equal cost. It answers three questions: how a road can relate to the family of cheapest networks, how many cheapest networks there are, and how to make one of them the only one.

### The picture: one class at a time

> [!picture] The classes of equal cost
> Kruskal reads the roads in order. Roads of the same cost form a *class*. When a class starts, the towns are already arranged in groups. A road of the class is a **candidate** if its two ends lie in different groups right now. Candidates are the only roads of the class that can be useful.
>
> | In the committee | In the program |
> |---|---|
> | all contractors with the same quote | a class of roads of equal cost |
> | the districts that are already connected | the groups of the union-find at the start of the class |
> | a contractor who would connect two districts | a candidate road: its ends are in different groups |
> | a contractor who builds inside one district | a road with both ends in one group: in no cheapest network |
> | the plan needs `k` of the candidates | `taken` = the number of merges the class makes |
> | different valid choices of `k` out of the candidates | the ways to pick `taken` candidates without a cycle |

![The roads of the running example grouped by cost. Cost two has one candidate and one taken. Cost three has two candidates, one taken and two ways. Cost four has two candidates and both are taken. Cost five has one candidate. Costs six, seven and nine have none. The number of cheapest networks is the product of the ways: two.](img/classes.svg)

{{trace: GR-05/classes.trace.md}}

### The idea in plain words

**Three kinds of roads.** For a road `e` of cost `w`, look at the groups formed by all roads that are *strictly cheaper* than `w`:
- If both ends of `e` are already in one group, `e` is the strict maximum of a cycle: it is in **no** cheapest network.
- Otherwise `e` is a candidate of its class. Look at the other candidates of the class as roads between groups (a small graph whose "towns" are groups). If `e` is a **bridge** of that small graph (the only way to connect two parts of it), it is in **every** cheapest network.
- A candidate that is not a bridge of the small graph is in **some** cheapest networks and not in others.

**All cheapest networks look alike.** They all use the same number of roads of each cost. After each class they all produce the same groups. That is because the groups after a class are decided by connectivity only, not by which candidates were chosen.

**Counting.** Inside a class, a valid choice is any set of candidates that joins the same groups without a cycle. The ways to choose inside different classes are independent. So the number of cheapest networks is the **product over the classes** of the number of such choices.

**Uniqueness.** The tree is unique exactly when every class has one choice. That happens when the number of candidates equals the number taken, because then all candidates are used ([[GR-05.04]], E1).

**Making the tree unique.** If a class has more candidates than taken, each extra candidate is a rival. Raising the cost of a rival by one moves it into a more expensive class, where its ends are already joined, so it becomes a cycle-closer. The cheapest network is not changed. The fewest raises needed is the sum over classes of (candidates minus taken). E2 below.

**Why not trust only Kruskal's tree?** Kruskal outputs one cheapest network. It answers "what is the minimum?" but not "what else is possible?". The class view is what lets you ask the second question.

### A tiny example by hand

Towns 1, 2, 3 form a triangle with all three roads costing 1. Road `3-4` costs 2.

**Class of cost 1.** At the start all four towns are separate groups. The three roads `1-2`, `2-3`, `1-3` are candidates (their ends are in different groups). They can join at most `3 - 1 = 2` groups' worth of the triangle: three towns need two roads. So `taken = 2`. Any two of the three roads give a tree on towns 1, 2, 3, so there are `3` ways.

**Class of cost 2.** Groups: `{1,2,3}` and `{4}`. Road `3-4` is a candidate and `taken = 1`. One way.

**Number of cheapest networks:** `3 * 1 = 3`. Total cost `1 + 1 + 2 = 4`.

**Classification.** The three triangle roads are each in two of the three networks: *in some, not in every*. Road `3-4` is a bridge: *in every*. No road is in *none* in this graph. Now add a road `1-4` of cost 3. When its class starts, towns 1 and 4 are already joined: it is a cycle-closer, *in none*.

### The precise version

**Procedure.** Sort the roads. Cut the sorted list into classes of equal cost. For each class:
1. **Candidates.** For every road in the class compute the groups of its ends, before any road of the class is united. If the groups differ, it is a candidate; if not, it is in no cheapest network.
2. **Taken.** Unite the roads of the class one by one; count how many unions succeed.
3. **Ways.** Count the sets of `taken` candidates that contain no cycle when each group is a single point.
4. **Multiply.**

{{code: GR-05/snippets.cpp region=classes}}

The first step must look at the groups **before** the class changes them. If you test and unite road by road, a road that looks like a candidate at its turn may have been made a cycle-closer by an earlier road of the same class, and you lose the count.

How often do ties spoil uniqueness? The run below draws random graphs with 60 towns and 120 roads, with costs from 1 to `K`, and reports the share of graphs whose cheapest network is unique, and the average number of raises needed:

{{code: GR-05/ties.run.md}}

Rules to remember:

1. **Look before you unite.** Candidates are measured at the start of the class.
2. `taken` **is the same for every cheapest network.** It equals the drop in the number of groups over the class.
3. **Self-loops and cycle-closers are in no cheapest network.** Their ends are in one group when their class starts.
4. **Multiply the ways, do not add them.** Choices in different classes are independent.
5. **Classes with one candidate have one way.** Only classes with more candidates than taken multiply the answer.
6. **A raise by one is enough.** Raising a rival's cost by 1 pushes it behind the roads that already join its ends.

### Why it works

**In one breath.** Every cheapest network is what Kruskal produces for some order of the tied roads, so the networks are exactly the ways of choosing inside each class.

**Every tie order gives a cheapest network.** Kruskal is correct for any order of equal costs, because the proof in [[GR-05.01]] only used that roads are read in non-decreasing cost order.

**Every cheapest network is produced.** Let `T` be a cheapest network. Order the roads so that, within each class, the roads of `T` come first. Run Kruskal. In the first class, the roads of `T` are acyclic, so Kruskal takes all of them. Other roads of the class come later. By then the roads of `T` have already joined every pair of groups that this class can join, because all cheapest networks have the same `taken` number, so any other candidate closes a cycle and is rejected. The same holds in the next classes, so Kruskal builds exactly `T`.

**Independence of classes.** After a class the groups are fixed, whatever was chosen inside the class. The next class sees the same groups and the same candidates. So the choices multiply.

**The count inside a class.** A set of candidates is a valid choice exactly when it has `taken` roads and no cycle in the small graph whose points are the groups. For small classes you can test every subset (E1 does it). For large classes the number of spanning trees of the small graph equals a determinant (Kirchhoff's matrix-tree theorem), which is outside this section.

**Check on the tiny example.** Class 1 had three candidates and `taken = 2`. The subsets of size 2 are `{1-2, 2-3}`, `{1-2, 1-3}`, `{2-3, 1-3}`, all acyclic: 3 ways. A subset of size 2 never contains a cycle here, because a triangle has three roads.

### What it costs

The classes are found in one pass after sorting: `O(m log m)`. Counting the candidates costs `O(m α(n))`. The ways are the expensive part: enumerating subsets costs `2^c` for a class with `c` candidates. If `c ≤ 6`, as in E1, that is at most 64 subsets per class, and the total is `O(m · 64 · c)`. If a cost may repeat many times, the matrix-tree theorem replaces the enumeration at the price of an `O(c³)` determinant (modulo a prime).

For uniqueness and for the raises in E2 only the counts `candidates` and `taken` are needed, so those are `O(m log m)` for any class size.

### Example problem E1: how many cheapest networks?

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. No cost appears more than 6 times. Print the number of different sets of `n - 1` roads that connect all towns at the least total cost, modulo `998244353`.
>
> Limits: `1 ≤ n ≤ 10^5`, `0 ≤ m ≤ 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `2`. The only class with a choice is cost 3, where the roads `1-2` and `1-3` both join town 1 to the group `{2,3}`, and exactly one of them is taken.

**Plan.**
1. **Sort and cut into classes.** Keep a union-find over the towns.
2. **For each class** list the candidates as pairs of group names, and count `taken` by uniting the class.
3. **Count the ways:** try every subset of the candidates with `taken` roads and count those without a cycle on the group names (a tiny union-find over the group names).
4. **Multiply the ways** modulo `998244353`.

{{code: GR-05/howmany.teach.cpp region=solve}}

The program was compared with a brute force that tries every set of `n - 1` roads, keeps the spanning trees and counts those of least total cost. The random inputs have 1 to 6 towns, a random tree plus up to four extra roads (no cost used more than 6 times), with costs from 1 to a bound between 2 and 4, so that ties are frequent. The hand-made inputs include a single town (answer 1), two towns with one road (1), two towns with three parallel roads of equal cost (3), a triangle of equal costs (3), four towns with all six roads equal (16, which is `4^2`), a ring of four equal roads (4), a case with two parallel roads at cost 1 and two at cost 2 (4), and a four-town graph where two roads of cost 3 compete for one place (2).

**Cost.** `O(m log m + m · 2^6)`.

**Contest version.**

{{code: GR-05/howmany.contest.cpp region=snippet}}

### Example problem E2: make it unique

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. In one operation you choose a road and raise its cost by 1. Find the fewest operations after which the cheapest network is unique and its total cost is the same as before.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `1`. Raising the road `1-3` (or `1-2`) from 3 to 4 leaves a single network of total cost 18.

**Plan.**
1. **Sort and cut into classes.**
2. **For each class** count the candidates before uniting and the roads taken after.
3. **Add** `candidates - taken` **to the answer.** Each rival that is not taken must be raised, once.
4. **Print the sum.**

{{code: GR-05/unify.teach.cpp region=solve}}

The program was compared with a brute force that tries every set of roads to raise by 1, and for each keeps the case where the least total over all spanning trees is unchanged and exactly one tree reaches it, taking the smallest set. The random inputs have 1 to 6 towns, a random tree plus up to three extra roads, with costs from 1 to a bound between 2 and 4. The hand-made inputs include a single town (0), two towns with one road (0), two towns with three parallel equal roads (2), a triangle of equal costs (1), a ring of four equal roads (1), a triangle with costs 1, 2, 2 (1), a four-town graph with two roads of cost 3 competing (1), and two doubled roads of cost 1 in a chain (2).

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/unify.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the classes stop helping
> The class view explains choices inside ties. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | choose any candidate | any set of `taken` candidates without a cycle, not any single candidate |
> | candidates are independent | inside a class they interact: two candidates between the same two groups compete |
> | the classes multiply | only because the groups after a class do not depend on the choice |
> | a bridge is needed | a bridge of the small candidate graph, not of the whole graph |
> | a raise is free | a raise changes the costs; it does not change the minimum total in E2, but in general it could |
> | the answer is the count | the count can be huge, so it is asked modulo a prime |

### Mistakes and misconceptions

> [!watch] Testing and uniting at the same time
> In the triangle with three equal costs all three roads are possible. If you unite after the first two, the third one closes a cycle and is reported as "never". Test the **whole** class first, and unite afterwards.

> [!watch] Adding the ways of the classes
> The cheap class allows 3 choices, the expensive one 2. Each choice fits with each other one, so there are 6 networks and not 5. The structure after a class is always the same, whichever roads were chosen. So multiply.

> [!watch] Counting all subsets of the candidates
> Three candidates have 8 subsets. But a class adds a fixed number of roads, in the triangle 2, and they must not form a cycle. That leaves 3. Count only the choices with exactly that number and without a cycle.

> [!watch] Believing that equal costs are exchangeable
> Two roads cost 5. One is the only way to town 9, the other lies in a triangle of fives. The first one is in every cheapest network, the second is not. Ask for each road whether its ends stay connected without it.

> [!watch] Forgetting the modulus
> For 100 separate triangles with equal costs there are `3^100` cheapest networks, a number with 48 digits. In 64 bits the product wraps round after 40 factors. Reduce after every single multiplication, not once at the end.

> [!watch] Reading group names after uniting
> The candidates of a class are noted as pairs of group names, for instance (1, 3). After the first union, 3 is called 1, and the second pair suddenly reads (1, 1). Note all names **before** the first union of the class.

> [!watch] Believing that a dear road is never needed
> Road `3-4` costs 2, more than all others. Still it is in **every** cheapest network, because town 4 has no other road. Whether a road is needed does not depend on its price alone. The question is whether cheaper or equal roads already join its two ends.

### Check yourself

**1. Three parallel roads.** Two towns joined by three roads of equal cost. How many cheapest networks?

<details class="answer">
<summary>Show answer</summary>

Three, one for each road. The class has three candidates and takes one.

</details>

**2. Same cost in a ring.** Four towns in a ring, all four roads cost 5. How many cheapest networks, and how many raises make it unique?

<details class="answer">
<summary>Show answer</summary>

Four networks (leave out any one road), and one raise: the class has 4 candidates and takes 3, so `4 - 3 = 1`.

</details>

**3. A road that closes a cycle.** A road of cost 6 joins two towns that are already in one group after all roads of cost 5 or less. Which kind is it?

<details class="answer">
<summary>Show answer</summary>

In no cheapest network: it is the strict maximum of a cycle.

</details>

**4. The same total.** Two cheapest networks. Can they have different numbers of roads of cost 4?

<details class="answer">
<summary>Show answer</summary>

No. Every class takes the same number of roads in every cheapest network, as the groups after a class depend only on connectivity.

</details>

**5. Independence.** Class A has 3 ways and class B has 2 ways. How many networks?

<details class="answer">
<summary>Show answer</summary>

Six. The choices in different classes are independent, so the counts multiply.

</details>

**6. A raise.** Why does raising a rival by 1 not change the total of the cheapest network?

<details class="answer">
<summary>Show answer</summary>

The rival was a candidate that was not taken, so some other road already joins the same two groups at the same cost. After the raise, the rival's cost is above that road's cost, and the cheapest network never needed it.

</details>

### Variants and extensions

- **Per-road classification.** Combine the three kinds (none, some, every) with bridge-finding on the small candidate graph ([[GR-08.03]]).
- **Counting with large classes.** The matrix-tree theorem gives the number of spanning trees of a multigraph.
- **Making it unique at the least total change.** Raise only the rivals, as in E2; any other change costs more.
- **Distinct costs by tie-breaking.** Add the index to each cost to force a unique tree, which is then one particular cheapest network of the original.
- **The set of all cheapest networks as a family.** It is the set of bases of a matroid, so the exchange argument of [[GR-05.04]] always applies.
- **The set of totals.** All cheapest networks have the same total; the *next* total is the topic of [[GR-05.08]].

### What to practise next

- Compute the candidates and taken counts for the six-town network by hand and check the trace.
- Change one cost in the network and predict how the count of cheapest networks changes.
- Continue with [[GR-05.06]]: the same machinery with the order reversed.

### Quick recap

- Cut Kruskal's sorted list into classes of equal cost.
- A candidate is a road of the class whose ends are in different groups when the class starts.
- All cheapest networks take the same number of roads from each class, and the groups after each class are the same.
- The number of cheapest networks is the product over the classes of the ways to choose `taken` candidates without a cycle.
- The tree is unique exactly when candidates equal taken in every class; the fewest raises to make it so is the sum of candidates minus taken.
- A road is in no cheapest network if its ends are already joined by cheaper roads.
