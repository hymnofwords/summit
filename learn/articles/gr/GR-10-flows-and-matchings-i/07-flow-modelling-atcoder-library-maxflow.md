---
id: GR-10.07
title: "Flow modelling, and the AtCoder Library's maxflow"
level: L6
hard: false
prereqs: [GR-10.06]
cues: ["choose a set with dependencies to maximise profit", "each item goes to one of two sides with a penalty", "project selection", "can the team still win", "schedule exams into slots", "AtCoder Library maxflow", "lower bounds on edges"]
---

> [!story] The festival budget
> A festival committee can stage acts that bring in money, but each act needs equipment that costs money, and equipment can be shared. Choosing greedily by the best act fails: two weak acts that share one expensive stage can be worth more together than a single strong one.
>
> There are too many subsets to try. Yet one maximum flow picks the best set of acts.
>
> The skill is building the network.

Most flow problems do not mention flow. **Modelling** means describing a choice problem as a network whose maximum flow or minimum cut equals the answer. This lesson covers the patterns that recur and the ready-made class in the AtCoder Library.

### The picture: paying for a divorce

> [!picture] Two camps and a toll
> Each item joins the source camp or the sink camp. Every disagreement that matters has an edge from one camp to the other, and its capacity is the toll paid.
>
> | In the picture | In the network |
> |---|---|
> | taken items | source side |
> | left items | sink side |
> | missed earnings | edge from source to a profitable item |
> | a price paid | edge from a costly item to sink |
> | a requirement | infinite edge |
> | total toll | cut capacity |

![Project selection as a cut](img/project.svg)

### The idea in plain words

Start with every profit as if you got it. Then pay for what goes wrong: a profitable item left out loses its profit, a costly item taken costs its price, and taking an item without its requirement is forbidden. Each of these is a cut edge. The minimum cut is the least total loss, so the answer is the sum of profits minus the maximum flow.

### A tiny example by hand

Acts A and B earn 8 and 7. Equipment C costs 5 and D costs 20. A needs C; B needs C and D.

> [!pause] Before the table: predict
> Is it worth staging B if you already pay for C for A?

> [!pause] Read the cut
> Total positive profit is 15 and the minimum cut is 12. Which edges does the cut use?

<details class="answer">
<summary>Then check</summary>

The source edge of B (7) and the sink edge of C (5). That is "give up B and pay for C".

</details>

{{trace: GR-10/project.trace.md}}

Adding B also needs D at 20 to gain 7, so B stays out. The best set is A and C, profit 3.

### The precise version

Source joins each item of positive value with that value as capacity; each item of negative value joins the sink with its cost; each requirement "a needs b" is an edge a to b with a capacity larger than any possible total. The source side after the flow is the chosen set.

{{code: GR-10/project.teach.cpp region=solve}}

Rules to remember:

1. Decide what the two sides mean.
2. Turn every penalty into an edge from source side to sink side.
3. Forbidden combinations get infinite capacity.
4. Answer is the total of gains minus the cut.
5. Check the direction of each requirement edge.

### Why it works

**In one breath.** Finite cuts correspond one to one with sets closed under requirements, and their capacity is exactly the profit given up.

**In more detail.** A cut with finite capacity cannot have a requirement edge from S to T, so S minus the source is closed: everything it needs is inside. Its capacity is the profits of positive items left in T plus the costs of negative items in S. Total positive profit minus that equals the net profit of S. Minimising the cut therefore maximises profit, and every closed set appears as some cut.

**Check on the tiny example.** For A and C: capacity is B profit 7 plus C cost 5, equal to 12, and 15 - 12 = 3.

### What it costs

One max flow on items plus two vertices, with one edge per item and per requirement.

### Example problem E1: the best set of projects

> **Problem.** n projects have values, some negative, and m requirements say project a can be chosen only if b is chosen. Print the largest total value of a valid choice, which may be empty.
>
> Limits: n up to 500, m up to 5000, values up to 10^9 in size.
>
> Example: values 10 and -3 with 1 needing 2 give 7.

**Plan.** Build the network above and subtract the flow from the positive total.

**Testing.** The brute force tries all subsets for up to 8 items. 1,000 random cases and edge cases, including requirement loops, agree.

**Contest version.**

{{code: GR-10/project.contest.cpp region=snippet}}

#### Two sides with a penalty

Split pixels of an image into foreground and background. Each pixel has a cost for each label, and two neighbouring pixels with different labels pay a penalty. Join source to each pixel with the cost of labelling it background, pixel to sink with the cost of labelling it foreground, and each neighbouring pair with the penalty in both directions. The minimum cut is the cheapest labelling. The same shape assigns programs to two machines with a communication cost. It works because penalties punish disagreement; a reward for disagreeing cannot be written this way.

#### Elimination and supply

Can team X still finish first? Give X all its remaining wins. Every other pair of teams has games left: join the source to a vertex per pair with that number, the pair to both teams with infinite capacity, and each team to the sink with the most wins it may still take without passing X. X can finish first exactly when all source edges fill. When they cannot, the cut names a group of teams that must, together, win too much.

#### Scheduling and surveys

Exams need a slot, a room and an examiner. A chain of layers works: source, exams with capacity 1, exam-slot pairs, then limits on rooms and on examiners. It is valid only while each limit is separate; if one constraint couples three independent choices at once, flow cannot express it. A survey where each person answers between 2 and 5 questions and each question needs at least 10 answers has **lower bounds**. To handle an edge with lower bound L and capacity c, keep capacity c - L, record that its head is given L and its tail owes L, add edges from a new source and to a new sink for these balances, add an edge from the old sink to the old source, and require every new source edge to fill.

#### The AtCoder Library

Include atcoder/maxflow and declare `atcoder::mf_graph<long long> g(n)`. Call `g.add_edge(u, v, cap)`, then `g.flow(s, t)`, which may also take a limit. `g.min_cut(s)` returns a boolean per vertex marking the source side, and `g.edges()` lists each edge with its capacity and flow, which is how you recover assignments. Its flow is Dinic. Calling flow again continues from the current state, so edges can be added between calls.

#### Choosing a model

Ask what one unit of flow stands for. If it is one assignment, you want a matching or a layered network. If there is no natural unit and each object makes a yes or no choice, you want a cut. Then test the model on a tiny input by listing all choices, as the brute force here does.

#### A layered model, worked

Three workers may each take at most two shifts; three shifts need two workers each; worker 1 cannot do shift C and worker 3 cannot do shift A. Draw the source to each worker with capacity 2, each allowed worker to shift edge with capacity 1, and each shift to the sink with capacity 2. The sink edges total 6 and the source edges total 6, so a schedule exists exactly when the maximum flow is 6. Here worker 1 takes A and B, worker 2 takes A and C, worker 3 takes B and C. The capacity of 1 on the middle edges is what stops one person filling a shift twice; forgetting it is the most common modelling error in this family.

#### Checking a model before trusting it

Write down, for the network you built, how a solution of the problem becomes a flow and how a flow becomes a solution. Both directions are needed. If a solution has no matching flow, your network forbids something allowed and the answer is too small. If a flow has no matching solution, the network allows something forbidden and the answer is too large. Then run the brute force on random tiny inputs, which finds reversed edges within a few trials.

### Worked example: who can still win the league?

Team X has 5 wins and 2 games left, so at most 7. The others:

| team | wins | may still win without passing 7 |
|:---:|:---:|:---:|
| A | 7 | 0 |
| B | 6 | 1 |
| C | 6 | 1 |

Among themselves A and B still play once, and B and C twice. Nobody has more than 7 wins yet. Can X finish at least level?

Three games must be won by someone. But A, B and C may take only `0 + 1 + 1 = 2` wins together. So X is out, although no single team shows it.

As a flow: the source gives each pairing its number of games, each pairing passes them to its two teams, and each team passes on at most what it may still win. X has a chance exactly if all 3 games flow through. Here only 2 do. This is known as **baseball elimination**.

Notice what the full flow would tell X in the other case: it is a list of results, game by game, with which X still wins the league.

### Worked example: classes, rooms and hours

Each class needs one room and one hour. A room must be large enough for the class, and a room can hold only one class per hour. How many classes can be placed?

**First idea:** layers for classes, rooms and hours, with one vertex each. This is wrong. Two classes could then both use room A and both use hour 9, although each limit is kept on its own.

**Repair:** the limited thing is the **pair** "room A at 9". So make one vertex per pair, with capacity 1 to the sink, and join each class to all pairs whose room is large enough. It becomes an ordinary matching.

If on top of that a supervisor is needed, and each supervisor has a limit on hours, add a further layer behind the pairs: "room at hour", then "supervisor at hour", then "supervisor". Such chains choose a **tuple** (class, room, hour, supervisor) as one path. They are correct as long as each condition concerns only two neighbouring layers. A rule such as "this class must not get that supervisor" joins the first layer to the last, and the path has forgotten by then where it came from.

### Where the picture breaks

> [!picture] Tolls are never refunds
> Capacities cannot be negative, so a cut can only add costs. Rewards must be rewritten as losses avoided.
>
> | The picture says | What to remember |
> |---|---|
> | any pairwise rule | only penalties for disagreeing |
> | infinite means a huge number | it must exceed the sum of finite capacities without overflowing |
> | flow handles any schedule | coupled constraints are beyond it |
> | one network per problem | several models may work, with different sizes |

### Mistakes and misconceptions

> [!watch] Turning a requirement around
> "A needs C" forbids: A chosen, C not chosen. An edge from A to C is cut exactly in this case, if "chosen" means the source side. With the edge from C to A, buying C would force you to stage A. Test with one act and one piece of equipment.

> [!watch] Adding costs to the total
> For profits 8 and 7 and costs 5 and 20 the total is `8 + 7 = 15`. If you also add -5 and -20, you start at -10, and the flow is subtracted from that: the costs count twice. Add the positive values only.

> [!watch] An "infinity" that is too small
> If a requirement has capacity 10 and the act earns 50, the minimum cut may break the requirement and pay 10. The program then reports a profit without the equipment. Infinity must exceed the sum of all finite capacities, and still not overflow when added.

> [!watch] Printing the flow
> In the theatre example the flow is 12, but the best profit is 3. The flow measures the **loss**: lost profits and paid costs. The answer is the total of the profits minus the flow, `15 - 12`.

> [!watch] Forgetting that nothing may be chosen
> One act earns 6 and needs equipment for 10. The best is to do nothing, 0. A program that starts its search for the maximum with "at least one" prints -4. The cut handles this by itself. Read whether the statement demands a non-empty choice.

> [!watch] Charging for agreement
> A cut edge costs something when its two ends are on **different** sides. "Pay 3 if both friends join the same team" is the opposite. If the friendships form a graph with two sides, swap the meaning of source and sink for one side. In general that trick is not available.

> [!watch] Building the model before counting it
> One vertex for every pair of 2,000 people gives 2 million vertices and 6 million edges, and the memory is gone before the flow starts. Write down the number of vertices and edges first. Often a chain of helper vertices replaces most of the pairs.

### Check yourself

**1. Trace.** Profits 6 and -10 with 1 needing 2. Answer?

<details class="answer">
<summary>Empty.</summary>

0. Taking both would give `6 - 10 = -4`, so the empty choice is better.

</details>

**2. Reason.** Why can a finite cut not break a requirement?

<details class="answer">
<summary>Infinite edge.</summary>

Breaking it means cutting its edge. That edge alone is worth more than all finite cuts together.

</details>

**3. Predict.** All values positive, no requirements.

<details class="answer">
<summary>Take all.</summary>

The sum of all values. No item is joined to the sink, so the flow is 0 and nothing is lost.

</details>

**4. Build.** Items of two kinds, pay 3 if two friends differ.

<details class="answer">
<summary>Edge both ways.</summary>

Capacity 3 in each direction between the two. Whoever is on the source side, exactly one of the edges is cut if they differ.

</details>

**5. Decide.** Each person at most 2 shifts, each shift needs exactly 3 people.

<details class="answer">
<summary>Layers.</summary>

Source to person with 2, person to shift with 1, shift to sink with 3. The plan exists only if all edges into the sink are full.

</details>

**6. Debug.** The reported profit is higher than any allowed choice gives.

<details class="answer">
<summary>Infinity.</summary>

Then the minimum cut can break a requirement and pay its small capacity. The reported profit belongs to a choice that is not allowed.

</details>

**7. Cost.** n = 500, m = 5000 with Dinic.

<details class="answer">
<summary>Small.</summary>

Very fast in practice, a few milliseconds. The bound `V²·E` is over a billion, but such networks need only a few phases.

</details>

### Change one thing

Make a bonus for taking two items together. Add a vertex for the bonus with that profit, which requires both items.

### Variants and extensions

- **Best closed set.** "If you take `a`, you must take `b`": this is a minimum cut with endless capacities on these rules ([[GR-13.04]]).
- **At least so much.** Lower bounds on edges are moved to the vertices as demand ([[GR-13.03]]).
- **Prices.** If each unit has a price per edge, use min-cost flow ([[GR-13.01]]).

### What to practise next

- Work the practice problems below.
- Model a problem of your own and check it by brute force.

### Quick recap

- Decide what a unit or a side means.
- Penalties become cut edges.
- Total minus min cut for selection.
- ACL mf_graph gives flow, cut and edges.
