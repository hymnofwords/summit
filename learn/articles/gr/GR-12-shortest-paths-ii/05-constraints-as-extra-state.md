---
id: GR-12.05
title: "Constraints as extra state"
level: L6
hard: true
prereqs: [GR-12.04]
cues: ["no two consecutive edges of the same kind", "turn restrictions, cooldowns, or alternate between two types", "the rule involves the previous move"]
---

> [!story] The tour that must change colour
> A sightseeing pass in an old city has one odd rule. Tram lines are painted red, blue or green, and a passenger may not ride two lines of the same colour one after the other. A visitor wants the cheapest trip from the station to the castle under this rule.
>
> The cheapest way to a square might arrive on a red tram, which forbids the red tram that leads straight to the castle. A dearer arrival on a blue tram may be exactly what is needed. So the square alone does not describe the visitor. The square together with the last colour does.

Lesson 1 added a counter. Here the added fact is memory of the last step. This lesson is about deciding how much memory a rule needs, which is the whole skill in constrained shortest path problems.

### The picture: each town split into one seat per last colour

> [!picture] A waiting room with several doors
> Every town has a small waiting room for each way of arriving: a red door, a blue door, a green door. Which door you came in by decides which trams you may board next. The same town with a different door is a different place to be. The start has its own door, marked none, from which every tram is allowed.
>
> | In the picture | In the algorithm |
> |---|---|
> | Town and door | State (node, last colour) |
> | Boarding a tram | An arc to the next town and door |
> | A forbidden tram | An arc that is not generated |
> | Door marked none | The initial state |

![A rule about the previous step becomes a second coordinate that records the previous step.](img/colours.svg)

### The idea in plain words

Ask what the rule looks at. It looks at the colour of the last road, so store that. With three colours and a start marker there are four values, and four times n states. From state (v, last) every road out of v of colour c with c different from last goes to state (to, c).

The queue entry carries distance, node and last colour. A state is final when popped with a matching distance, exactly as before. The first time any state of the target is popped gives the answer, since all of its colours count as arriving.

The design question is always the same: what is the smallest summary of the past that tells you which moves are legal and what they cost? Too little and the answers are wrong. Too much and the state count explodes. A summary is large enough when two histories with the same summary allow exactly the same futures.

### A tiny example by hand

Town S has a red road to A costing 1. A has a red road to T costing 1 and a blue road to B costing 1. B has a green road back to A costing 1.

> [!pause] Before the table: predict
> The direct route S, A, T costs 2 but uses red twice. Is there any legal route, and what does it cost?

> [!pause] Predict the state count
> With n towns and three colours plus the marker, how many states are there, and can the answer route visit one town more than once?

<details class="answer">
<summary>Then check</summary>

There are 4n states. A route can visit a town once for each door, so up to three times besides the start. It never needs the same state twice.

</details>

{{trace: GR-12/colours.trace.md}}

Yes: S to A in red, to B in blue, back to A in green, then to T in red, for a total of 4. The route visits A twice, once through each door, and that is fine.

### The precise version

Let each edge have a weight w at least 0 and a colour from 0 to 2. A walk is legal when consecutive edges differ in colour. The state graph has a vertex (v, last) with last in 0 to 3, where 3 means no edge yet. There is an arc (u, last) to (v, c) of weight w for each edge u to v of colour c with c not equal to last. The answer is the smallest distance from (s, 3) to any state with node t.

Self loops are allowed: riding a loop changes the colour in your memory at a price, and it can be useful for exactly that reason.

{{code: GR-12/colours.teach.cpp region=solve}}

Rules to remember:

1. Store exactly what the rule reads, no more.
2. Give the start its own value that forbids nothing.
3. Accept the target in any of its states.
4. Allow revisiting a node in a different state.

### Why it works

**In one breath.** Legal walks are exactly the paths of the state graph, so the shortest path there is the cheapest legal walk.

**In more detail.** Follow a legal walk and tag each node with the colour used last. Consecutive colours differ, so every step is an arc of the state graph. The walk becomes a path there with equal cost.

Backwards, every path of the state graph projects to a walk of the road map. Each arc was generated only when the new colour differs from the stored one, and the stored one is the colour of the previous road. So the walk is legal.

Since the two families match, Dijkstra on the state graph gives the cheapest legal walk. A shortest path never repeats a state, so the walk repeats a node at most once per state, however the roads are arranged.

Why is the last colour enough? Two walks that end in the same town with the same last colour can be continued by exactly the same suffixes. Nothing older matters, so merging them and keeping the cheaper one loses nothing.

**Check on the tiny example.** In the example the only legal route to T costs 4. The brute force, which grows the set of reachable states one unit of cost at a time, agrees.

### What it costs

With c colours there are n(c + 1) states and each edge is examined from up to c + 1 states of its tail, so time is O(c m log(cm)). For 3 colours and 200,000 roads that is under 800,000 relaxations. If c is large, say 100,000 colours, keep only the best two arrivals with different colours at each node, because any forbidden colour blocks at most one of them.

### Example problem E1: Changing colours

> **Problem.** Given a directed graph where each edge has a weight and a colour in 0 to 2, find the cheapest walk from node 0 to node n - 1 with no two consecutive edges of one colour, or -1.
>
> Limits: n up to 100,000, m up to 200,000, weights up to 10^9.
>
> Example: roads 0 to 1 and 1 to 2, both red with cost 1, give -1.

**Plan.** Dijkstra over (node, last colour). Skip a road of the same colour as the last one.

**Testing.** The brute force marks which states are reachable with total cost exactly 0, then 1, then 2 and so on, using small weights, and prints the first cost at which the target appears. It agrees with the queue on a thousand random graphs with self loops and parallel roads.

**Contest version.**

{{code: GR-12/colours.contest.cpp region=snippet}}

**Two best with different colours.** When colours are numerous, do not build a state per colour. At each node keep the cheapest arrival and the cheapest arrival with another last colour. When the next road has the colour of the first, the second is usable. A third could never be needed. This keeps the state count at 2n for any number of colours. The same idea solves many problems of the form: the best choice excluding one forbidden class.

**Turn restrictions.** If some turns are illegal, the memory is the road you came on, not only the town. The state is then an edge, and arcs join consecutive roads. There are m states, and the arcs number the sum over towns of in degree times out degree, which can be large.

**Cooldowns.** An ability that needs five steps before it can be used again gives a state with a timer from 0 to 5. Fuel, hunger and temperature are the same pattern with a resource level.

**Parity and remainders.** Requiring a length divisible by k uses the remainder as the second coordinate, with k states per node.

**Finding the state.** A practical routine: write two different histories that reach the same node and ask whether any future treats them differently. Each difference you find must be visible in the state. When you cannot find one, stop adding.

### Where the picture breaks

> [!picture] Where the doors mislead
> A waiting room suggests that you choose your door and that the start is one of the colours.
>
> | The picture says | What to remember |
> |---|---|
> | You pick the door | The road you took picks it for you |
> | The start has a colour | It has a fourth value that blocks nothing |
> | One visit per town | A town can be visited through several doors |
> | Three doors are enough for any rule | A rule about the last two roads needs pairs of colours |

### Mistakes and misconceptions

> [!watch] Marking a town as finished
> A is first reached by the red road. If A is now closed for everything else, the traveller who comes back over B with green finds it finished, and the answer is -1 instead of 4. Mark the pair (town, last colour).

> [!watch] Starting with a real colour
> If the start state is (S, red), the first road cannot be red. In the example the only road out of S is red, so nothing is reachable. Use an extra value "none yet" that differs from every colour.

> [!watch] Deleting loops from the input
> In ordinary shortest paths a road from A to A is useless. Here a blue loop at A turns "last colour red" into "last colour blue" and opens the red road to T. Such clean-up steps must be checked again for each new rule.

> [!watch] Storing the complete route
> A state "set of all visited towns" has `2^n` values, over a million for only 20 towns. The rule looks at the last colour alone, so four values are enough. Ask what the **next** move needs to know.

> [!watch] A memory that is too short
> "Never three roads of the same colour in a row" cannot be judged with the last colour alone. You also need to know whether it was already used twice. Otherwise legal routes are blocked or illegal ones pass. Test with a sequence that breaks the rule at the last possible moment.

> [!watch] Dropping a state because the same town is cheaper elsewhere
> (A, red) costs 1 and (A, green) costs 3. It is tempting to throw the second away. But only the second may take the red road to T. Compare costs only between states that are equal in **all** parts.

> [!watch] Reading the answer from a single state
> T may be entered by red, blue or green. Looking only at (T, red) misses the others. Take the minimum over all last colours, or stop at the first pop of T, whatever its colour.

### Check yourself

**1. Recall.** What is the extra coordinate here?

<details class="answer">
<summary>The rule reads it.</summary>

The colour of the last road, because it decides which roads are allowed next. Before the first road it is the marker "none yet".

</details>

**2. Predict.** With 1000 towns and 3 colours, how many states?

<details class="answer">
<summary>Include the marker.</summary>

4000: each town exists once for each of three colours and once for the marker.

</details>

**3. Trace.** Why is T not reached from (A, red) directly?

<details class="answer">
<summary>Look at the colours.</summary>

The road from A to T is red as well, and two red roads in a row are forbidden.

</details>

**4. Explain why.** Why is older history irrelevant?

<details class="answer">
<summary>Futures.</summary>

Legal continuations depend only on the current town and the last colour.

</details>

**5. Modify.** No colour may appear three times running. What state?

<details class="answer">
<summary>Run length.</summary>

Last colour and whether it has been used once or twice in a row.

</details>

**6. Find the bug.** The answer is -1 although a route exists that returns to a town. Why?

<details class="answer">
<summary>Marking.</summary>

The code closed the town after the first arrival. It has to mark states, since the second arrival has another last colour.

</details>

**7. Apply.** A robot turns left only every second move. What do you store?

<details class="answer">
<summary>What the rule reads.</summary>

The heading, and whether the previous move was a left turn. Nothing earlier can influence the next move.

</details>

**A worked comparison.** Without the colour rule the cheapest route in the example costs 2. With it, the cost is 4, and the route contains a loop through B whose only job is to change what colour is remembered. A solution that forbids revisiting towns would report that no route exists. This is the clearest sign that the state and not the town is the unit of the search: the walk visits A twice, the states (A, red) and (A, green) once each.

**Debugging a state model.** Print each popped state with its cost on a graph of four towns. Look for the first pop whose history breaks the rule, or for a legal history that never appears. The first points to an arc you should not have generated, and the second to a memory value that merged two different situations.

### Change one thing

Now each colour change costs a fee, and riding the same colour is allowed for free. Nothing about the states changes. Every road becomes legal from every state, and its weight gets the fee added when the new colour differs from the stored one. A prohibition is a fee of infinity.

### Variants and extensions

- **Two colours in turn.** The state is (vertex, colour of the last edge). It doubles the graph.
- **A fee for changing trains.** Give each station one vertex per line plus one neutral vertex. Getting in costs the fee, getting out is free.
- **Forbidden turns.** Make the edges the states. A turn is then a step from edge to edge.
- **Many colours.** Keep for each vertex the best arrival and the best one with a different last colour. Two are enough.

### What to practise next

- Code the best two arrivals version and compare it with this one.
- Next lesson: what to do when some weights are negative.

### Quick recap

- The state is what the rule reads.
- Forbidden moves are arcs you do not generate.
- Visit states, not nodes.
- Many colours: keep two best.
