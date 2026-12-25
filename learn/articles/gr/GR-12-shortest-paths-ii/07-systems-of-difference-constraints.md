---
id: GR-12.07
title: "Systems of difference constraints"
level: L6
hard: true
prereqs: [GR-12.06]
cues: ["constraints of the form x_b - x_a <= c", "schedule events with minimum and maximum gaps", "decide whether a set of inequalities between positions can all hold"]
---

> [!story] The rehearsal timetable
> A director is fixing rehearsal times. The singers may begin at most three hours after the orchestra. The dancers must begin at least two hours before the singers. The orchestra may start no more than one hour after the dancers. Can all of these be true, and if so, at what times?
>
> With three rules you can juggle numbers by hand. With ten thousand rules between a few thousand events you cannot. The rules, however, all have one shape: the difference of two unknowns is bounded. And that shape is one you have already seen.

The condition that made Johnson's potentials valid was h(v) at most h(u) + w, a bound on a difference. Turn it around: given bounds on differences, shortest path distances are numbers that satisfy them. A system of such bounds is called a system of difference constraints.

### The picture: strings of fixed length tying beads

> [!picture] Beads on a string
> Think of each unknown as a bead on a vertical line. A rule x_b - x_a at most c is a piece of string saying that bead b can hang at most c above bead a. Pull every bead as high as it will go from a ceiling at height zero. The strings go taut along chains, and each bead settles at the tightest limit any chain puts on it. If a loop of strings demands less than nothing, the beads cannot settle.
>
> | In the picture | In the system |
> |---|---|
> | A bead | An unknown x |
> | A string from a to b | Rule x_b - x_a at most c, an arc a to b of weight c |
> | The ceiling | Every x at most 0 |
> | Beads never settling | Negative cycle, no solution |

![The largest solution below the ceiling is given by shortest distances in the constraint graph.](img/diff.svg)

### The idea in plain words

Build a graph with one node per unknown and, for each rule x_b - x_a at most c, an arc from a to b of weight c. Add a virtual source with a zero arc to every node. The shortest distance to a node obeys d(b) at most d(a) + c for every arc, which is the rule. So the distances solve the system.

If the graph has a negative cycle, no solution exists: adding the rules round the cycle cancels every unknown on the left and leaves 0 at most a negative number.

Rewriting rules into the standard shape is most of the work. x_b - x_a at least c becomes x_a - x_b at most -c. An equality is two rules. A strict rule on integers, less than c, becomes at most c - 1. A bound on one variable uses the source: x_a at most c is an arc from the source to a.

Because weights can be negative, run Bellman-Ford, or its queue based form, not Dijkstra.

### A tiny example by hand

Rules: x1 - x0 at most 3, x2 - x1 at most -2, and x0 - x2 at most 1.

> [!pause] Before the table: predict
> Add the three rules. Does a contradiction appear, and what values satisfy them with all x at most 0?

> [!pause] Predict the tighter case
> Change the third bound from 1 to -2. What happens?

<details class="answer">
<summary>Then check</summary>

The cycle total becomes 3 - 2 - 2 = -1. Adding the rules gives 0 at most -1, so the system has no solution and the relaxation never stops improving.

</details>

{{trace: GR-12/diff.trace.md}}

The sum is 0 at most 2, which is true, so there is no contradiction. The values -1, 0 and -2 satisfy all three rules. The table shows the relaxation rounds.

### The precise version

Given unknowns x_0 to x_(n-1) and rules x_b - x_a at most c, construct the graph above. The system is feasible exactly when the graph has no negative cycle. When it is feasible, the distances from the virtual source satisfy every rule, and each is the largest value that variable can take in any solution with all variables at most 0.

Adding the same number to all variables keeps every rule, so you can shift the solution to make the smallest equal zero, or to fix one chosen variable.

{{code: GR-12/diff.teach.cpp region=solve}}

Rules to remember:

1. Arc from a to b with weight c for x_b - x_a at most c.
2. Negative cycle means no solution.
3. Start all values at 0 instead of building the source.
4. Shortest paths give maximum values; longest paths give minimum values.

### Why it works

**In one breath.** The stable state of relaxation is exactly a state in which every rule holds, and a negative cycle is exactly a set of rules that add up to nonsense.

**In more detail.** Feasible when no negative cycle: shortest distances exist and cannot be improved by any arc, so d(b) at most d(a) + c for every rule. Infeasible when there is one: sum the rules along the cycle. Each unknown appears once with a plus and once with a minus, so the left side is 0 and the right side is the negative cycle weight.

Maximality: take any solution with all values at most 0 and any path from the source to v. Applying the rules along the path one after another shows x_v is at most the length of the path. This holds for every path, so x_v is at most the shortest one, d(v). Since d is itself a solution, it is the largest one, in every coordinate at once.

**Check on the tiny example.** For the tiny example the loop settles on -1, 0, -2 after one round and confirms it in the second. Rule one gives 1 at most 3, rule two -2 at most -2, rule three 1 at most 1.

### What it costs

Bellman-Ford takes O(nm) in the worst case and usually stops after a few rounds. With n = 1,000 and m = 5,000 that is at most 5 million steps. For n = 100,000 the worst case is too slow, and you look for structure: if all c are non negative, x = 0 solves it at once; if the rules form a DAG, one topological pass is enough.

### Example problem E1: Consistent times

> **Problem.** Given n unknowns and m rules x_b - x_a at most c, print NO if they cannot hold, else YES and the largest solution with every value at most 0.
>
> Limits: n up to 1,000, m up to 5,000, absolute c up to 10^9.
>
> Example: rules x1 - x0 at most 3 and x0 - x1 at most -4 give NO.

**Plan.** Start all values at 0 and relax every rule up to n + 1 rounds. Stop early when a round changes nothing.

**Testing.** The oracle builds the graph with an explicit extra source and runs Floyd-Warshall, then prints distances or reports a negative diagonal entry. A thousand random rule sets, feasible and not, agree.

**Contest version.**

{{code: GR-12/diff.contest.cpp region=snippet}}

**Prefix sums.** Many problems hide the shape. Choose numbers in positions so that each interval holds at least k chosen ones: let S_i be the count in the first i positions. The demand becomes S_r - S_(l-1) at least k, and the requirement that each position holds 0 or 1 becomes 0 at most S_i - S_(i-1) at most 1. Every line is a difference constraint.

**Smallest values.** To minimise instead, rules are read as longest paths: x_b at least x_a + w, relax with maximum, and a positive cycle means no solution. Project schedules with earliest start times are usually read this way.

**What is not expressible.** x_a + x_b at most c, or 2 x_a - x_b at most c, are not difference constraints. With two colours of variables, negating one colour sometimes turns sums into differences. Otherwise you need another tool.

**Integers come free.** If every c is an integer, the distances are integers, so an integer solution exists whenever a real one does.

**Faster detection.** The queue based variant stops early on most inputs. To detect a negative cycle, count the arcs on the current best path to each node; a path of n or more arcs, counting the source arc, proves a cycle. Its worst case is still O(nm).

### Where the picture breaks

> [!picture] Where the beads mislead
> String and gravity suggest that each rule limits both directions and that there is only one resting position.
>
> | The picture says | What to remember |
> |---|---|
> | A string is symmetric | A rule bounds one difference in one direction only |
> | One resting position | Many solutions exist; this is the highest |
> | Slack strings can be removed | They may become tight if another rule changes |
> | Beads move gradually | Values jump in rounds, and may jump forever |

### Mistakes and misconceptions

> [!watch] Arc reversed
> The rule `x_b − x_a ≤ 3` needs the arc from a to b with weight 3. If you draw it from b to a, you have written `x_a − x_b ≤ 3`. Then `x_a = 0, x_b = 5` is accepted, although it breaks the rule. Compare with `d(b) ≤ d(a) + w`: the unknown with the plus sign is the head.

> [!watch] Starting only at one variable
> The rules `x2 - x1 ≤ -1` and `x1 - x2 ≤ -1` contradict each other. If you start at `x0`, which has nothing to do with them, both stay at infinity and the contradiction is never seen. Join the virtual source to every variable, or start with 0 everywhere.

> [!watch] Using Dijkstra
> A rule such as `x2 - x1 ≤ -2` is an arc of weight -2. Dijkstra closes a node when it is popped and does not correct it later, so the printed values may break a rule. Bellman–Ford is needed, and it also finds the contradiction.

> [!watch] Reading "at least" as "at most"
> "x1 is at least 2 larger than x0" means `x1 - x0 ≥ 2`. Entered as `≤ 2` it allows x1 = x0. Multiply by -1: `x0 - x1 ≤ -2`, an arc from 1 to 0 of weight -2.

> [!watch] Ignoring "strictly"
> `x1 < x0` is not the same as `x1 ≤ x0`. If you leave out the difference, x1 = x0 is accepted. For whole numbers write `x1 - x0 ≤ -1`. For real numbers, a cycle of total 0 with one strict rule is already a contradiction.

> [!watch] Forgetting hidden rules
> You choose places from 1 to 5, and `P[i]` counts the chosen ones up to `i`. From "at least 3" alone, the solution may let `P` jump by 3 in a single place. The rules `0 ≤ P[i] − P[i−1] ≤ 1` are not in the statement, but each step must obey them. Add these arcs too.

> [!watch] Printing values that do not meet an extra wish
> The distances are all 0 or less. If the statement demands `x0 = 0`, they may not fit as they are. All rules speak about differences, so you may add the same number to every value: subtract the found `x0` from all.

### Check yourself

**1. Recall.** Which arc represents x_b - x_a at most c?

<details class="answer">
<summary>Direction.</summary>

From a to b with weight `c`. Then the shortest distances obey `d(b) ≤ d(a) + c`.

</details>

**2. Predict.** All bounds are non negative. Is the system feasible?

<details class="answer">
<summary>Try zero.</summary>

Yes. Set all values to 0: each difference is 0, and that is at most every bound.

</details>

**3. Trace.** In the example, which rule first changes a value?

<details class="answer">
<summary>Look at the table.</summary>

The rule `x2 - x1 ≤ -2`. With all values at 0 the first rule is satisfied, and this one lowers `x2` to -2.

</details>

**4. Explain why.** Why does a negative cycle prove infeasibility?

<details class="answer">
<summary>Add the rules.</summary>

Add all rules round the cycle. Each unknown appears once with plus and once with minus, so "0 is at most a negative number" remains.

</details>

**5. Modify.** Add the rule x_a = x_b + 5.

<details class="answer">
<summary>Two arcs.</summary>

Two rules: `x_a − x_b ≤ 5` and `x_b − x_a ≤ −5`. The second one says "at least 5", and together they allow only 5.

</details>

**6. Find the bug.** A solution prints values that break a rule by sign. Likely cause?

<details class="answer">
<summary>Direction.</summary>

The arc probably goes from b to a. Then the program solves the rules with the roles swapped.

</details>

**7. Apply.** Events need at least 2 and at most 7 minutes between them.

<details class="answer">
<summary>Two rules.</summary>

`x_b − x_a ≤ 7` for the upper limit. "At least 2" is turned round and becomes `x_a − x_b ≤ −2`.

</details>

**A worked model.** Suppose there are five seats in a row and two demands: among seats 1 to 3 at least two are taken, and among seats 3 to 5 at most one is taken. With S counting taken seats in a prefix, the demands read S3 minus S0 at least 2, and S5 minus S2 at most 1. Add ten small rules saying each step of S is between 0 and 1. All twelve are arcs on six nodes, and the relaxation either produces a seating or proves that none exists. No search over the 32 subsets is needed, and the same code handles a million seats if you have a faster method for the shape.

**Why the answer is extreme.** The loop only ever lowers values, and only as far as some rule forces. It never lowers more than needed, which is another view of maximality: every value it holds is an upper limit implied by a chain of rules.

### Change one thing

Ask for the largest possible value of x_t - x_s over all solutions. Run shortest paths from s alone, not from the virtual source. The answer is d(t), and if t is not reachable from s the difference is unbounded. The proof is the maximality argument above, started at s instead of the ceiling.

### Variants and extensions

- **Any solution.** One run of Bellman–Ford from an extra vertex either gives values or finds a negative cycle.
- **Largest difference.** The largest possible `xᵥ − xᵤ` is the shortest distance from `u` to `v`.
- **Choosing days.** Let `S(i)` be the number of chosen days up to `i`. "At least 3 in this range" is `S(r) − S(l − 1) ≥ 3`.
- **Earliest times.** For rules of the form "at least so much later", take longest paths from the start ([[GR-06.03]]).

### What to practise next

- Model an interval selection problem with prefix sums.
- Return to Johnson and notice it is the same system.

### Quick recap

- Each rule is an arc.
- Negative cycle means impossible.
- Distances give the largest solution.
- Most of the work is rewriting rules.
