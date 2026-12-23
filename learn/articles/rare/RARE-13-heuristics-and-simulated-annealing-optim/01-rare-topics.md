---
id: RARE-13.01
title: "Local search and simulated annealing"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["simulated annealing", "local search", "hill climbing", "2-opt", "optimisation contest", "delta evaluation"]
---

> [!story] The delivery rider
> A rider must visit forty houses and return to the shop. There are more possible orders than anyone could ever list. The rider does not look for the perfect one. They draw any loop, then stare at it: where two streets of the loop cross, they uncross them. Now and then they also try a change that looks slightly worse, because last week such a change opened the way to a much shorter loop. When the clock says it is time to leave, they take the best loop seen so far.

Some problems have no known fast exact method, and the judge does not ask for one. An **optimisation contest** scores how good your answer is. The tools are **local search**, **hill climbing** and **simulated annealing**: start from a valid answer, make small changes, and keep the ones that help, while allowing a controlled number that hurt.

### The picture: a walker in fog

> [!picture] Hills seen only one step at a time
> The walker cannot see the map. They feel the slope under their feet and have a watch.
>
> | On the mountain | In the program |
> |---|---|
> | a spot on the ground | one valid solution |
> | its height | its score |
> | one step | one small change, called a move |
> | the top of the nearest hill | a local optimum |
> | willingness to go downhill | temperature |
> | getting more careful as dusk falls | cooling |
> | the highest flag planted | best solution seen |

![A climber who never steps down stays on the first hill; the taller one lies across a valley.](img/landscape.svg)

### The idea in plain words

Keep one solution. Propose a tiny change to it. Work out how much the score would move, without recomputing everything. If the change helps, take it. If it hurts, take it sometimes: often at the start, almost never at the end, and less often the more it hurts. Remember the best solution you have ever held, and print that one.

Three decisions make or break such a program:

- **What is a move?** It must be small, always produce a valid solution, and allow every solution to be reached through a chain of moves.
- **How fast is a move?** The number of moves tried in the time limit matters more than almost anything else.
- **How willing are you to get worse?** This is the temperature schedule.

### A tiny example by hand

Four houses at the corners of a square of side 10. The first loop goes corner to opposite corner, so two streets cross.

> [!pause] Before the table: predict
> Reversing the middle part of the loop removes two streets and adds two. Which four streets, and what is the change in length?

![Reversing the part between the two removed edges uncrosses the loop.](img/twoopt.svg)

{{trace: RARE-13/twoopt.trace.md}}

Only the two edges at the ends of the reversed part changed. Every street inside it is walked in the other direction but has the same length. This is why the move is called **2-opt** and why its effect costs constant time to compute.

A second tiny example shows the same habit on a different problem. In **maximum cut** we split the vertices of a weighted graph into two sides and want heavy edges to cross between them. A move flips one vertex.

{{trace: RARE-13/flip.trace.md}}

The last flip is downhill: it loses 2. A pure climber refuses it.

> [!pause] Predict first
> A move makes the score worse by 5. Should the program be more willing to take it at temperature 100 or at temperature 1?

<details class="answer">
<summary>Then check</summary>

At temperature 100. The chance is `exp(−5/T)`: about 0.95 at 100, but only 0.007 at 1. Early on the search may wander, later it settles.

</details>

{{trace: RARE-13/accept.trace.md}}

### The precise version

We **minimise** a cost `f` over a set of valid solutions. Each solution `s` has a set of **neighbours**, the results of one move.

**Hill climbing.**

1. Start with any valid `s`.
2. Look for a neighbour `t` with `f(t) < f(s)`.
3. If one exists, set `s = t` and repeat step 2.
4. Otherwise `s` is a **local optimum**. Stop.

**Simulated annealing.**

1. Start with any valid `s`, set `best = s`, and pick a starting temperature `T0` and a final temperature `T1`.
2. Repeat until the budget is used up. Let `q` be the fraction of the budget already spent, from 0 to 1, and set `T = T0 · (T1/T0)^q`.
3. Draw a random neighbour `t` and let `d = f(t) − f(s)`.
4. If `d ≤ 0`, set `s = t`. Otherwise draw `u` uniformly from `[0,1)` and set `s = t` only if `u < exp(−d/T)`.
5. If `f(s) < f(best)`, set `best = s`.
6. Return `best`.

The rule in step 4 is the **Metropolis rule**. The schedule in step 2 is **geometric cooling**. When you maximise, the sign of `d` flips: a move is bad when the score drops, and the chance is `exp(d/T)` for negative `d`.

{{code: RARE-13/anneal.teach.cpp region=solve}}

Read the loop from the top. The temperature is computed from the iteration number. Two positions are drawn, and the pair that would reverse everything except the first city is skipped, since it describes the same loop. The change in length uses four distances. An accepted move reverses a slice of the array. The best tour is copied only when it improves.

Rules to remember:

1. **Always hold a valid solution,** and print the best one seen.
2. **Compute the change,** not the whole score.
3. **Set temperatures from the size of real score changes,** not from habit.
4. **Seed your random generator** so a run can be repeated while debugging.
5. **Keep a slow full scorer** and compare it with the running total.

### Why it works

**One breath.** Downhill steps let the search leave a poor region while the temperature is high, and as the temperature falls the search behaves more and more like a climber, finishing near the best region it has found.

**The longer version.** Freeze the temperature at `T` for a moment. The walk over solutions is then a random process in which the next solution depends only on the current one. Suppose moves are proposed symmetrically, so that going from `s` to `t` is proposed as often as going from `t` to `s`, and suppose every solution can be reached. Give solution `s` the weight `exp(−f(s)/T)`. Take two neighbours with `f(t) > f(s)`. The flow from `s` to `t` is the weight of `s` times the chance of acceptance, `exp(−f(s)/T) · exp(−(f(t)−f(s))/T) = exp(−f(t)/T)`. The flow back is the weight of `t` times 1, the same number. Balanced flows mean these weights are the long-run distribution of the walk. As `T` shrinks, the weight piles up on the solutions of smallest cost.

**What this does not promise.** The argument needs the walk to run long enough to settle at every temperature, and for real problems that time is astronomically large. A contest program runs a few million moves. So annealing is a **heuristic**: it usually gives good answers and it gives no certificate. That is why the program above is tested only for **validity** and for not being worse than its start, never for optimality.

**Why the delta formula is right.** A reversal of positions `i..j` leaves every consecutive pair inside the slice adjacent, only in the opposite order, and distances are symmetric. The pairs outside are untouched. Exactly two adjacencies disappear, `(a,b)` and `(c,d)`, and two appear, `(a,c)` and `(b,d)`. A slice containing all cities but one needs no special case: then `a` and `d` are the same city, the two added edges are the two removed ones, and the formula gives zero by itself.

**Why the climb ends.** Each accepted move in hill climbing strictly improves the score, and there are finitely many solutions. So no solution repeats and the process stops.

### What it costs

One 2-opt step costs constant time to evaluate and, when accepted, up to `n` swaps to reverse the slice. A flip in maximum cut costs the degree of the vertex. A full recomputation would cost `n` or the number of edges every time.

| Operation | With delta | From scratch |
|:---|:---|:---|
| evaluate a 2-opt move | constant | order n |
| apply a 2-opt move | order n | order n |
| evaluate a flip | degree | order edges |

At a thousand cities and a few million iterations, evaluating from scratch allows a few thousand times fewer moves. Keep lengths in 64-bit integers when distances are integers, so that the running total never drifts. With real-valued distances, recompute the total from scratch now and then.

### Example problem E1: walking the loop

> **Problem.** `n` houses have integer coordinates and are first visited in the order given. You are told `q` reversals of positions `i..j` with `1 ≤ i ≤ j < n`. After each, print the loop length, using distances rounded to the nearest integer.
>
> Limits: the stress tests use `n ≤ 12` and `q ≤ 12`.
>
> Example: corners visited as (0,0), (10,10), (10,0), (0,10), then reverse 1..2, gives 40.

**Plan.** Compute the first length once. For every reversal add the four-distance change, then reverse the slice. The order of those two steps matters: the change must be computed from the loop before it is altered.

**Testing.** A second program reverses the slice and recomputes the whole length. They agreed on a thousand random inputs and on fixed cases with repeated points, a single-city slice and a slice containing all but one city.

{{code: RARE-13/twoopt.contest.cpp region=snippet}}

This function is the heart of most travelling-salesman style solutions. Improve it before you touch temperatures.

### Example problem E2: flipping sides

> **Problem.** Every vertex of a weighted graph starts on side 0. You are told a sequence of vertices to flip. After each flip print the total weight of edges joining different sides.
>
> Example: a single edge of weight 5, flipping vertex 0 gives 5.

**Plan.** For the flipped vertex, edges to neighbours on the same side start to count and edges to neighbours on the other side stop. Sum `+w` or `−w` over its neighbours **before** changing its side.

{{code: RARE-13/flip.contest.cpp region=snippet}}

Negative weights are allowed and need no special care. Two vertices may be joined by several edges; each contributes separately.

### Example problem E3: climbing until stuck

> **Problem.** Given a graph and a starting side for every vertex, repeatedly flip the lowest-numbered vertex whose flip increases the cut, until no flip does. Print the final cut and sides.

**Plan.** Keep the gain of every vertex in an array. Flipping `v` negates its own gain and changes the gain of each neighbour by twice the edge weight: up if the neighbour is now on the same side as `v`, down otherwise.

{{code: RARE-13/climb.contest.cpp region=snippet}}

The rule about the lowest number is there to make the answer unique, so it can be checked. A real solution would flip in random order. Note a guarantee that comes free with this local optimum when weights are non-negative: every vertex has at least half of its edge weight crossing, so the cut is at least half of the total weight, and therefore at least half of the best cut.

### Choosing the move

A good move is **local**, **cheap to score** and **closed**: it cannot leave the set of valid solutions.

| Problem shape | Typical moves |
|:---|:---|
| visit in an order | reverse a slice, move one city elsewhere |
| assign items to groups | move one item, swap two items |
| choose a subset of size k | drop one and add one |
| place rectangles or tiles | shift, rotate, remove and refill |
| schedule jobs | swap neighbours, move a job to another machine |

If constraints make most changes invalid, there are two ways out. Design a move that repairs as it goes, or allow broken solutions and subtract a **penalty** for each violation, raising the penalty as the run proceeds.

Sometimes a larger move works better: **destroy and repair** removes a tenth of the solution and rebuilds it greedily. It is slower per step and can jump over barriers that single changes cannot.

### Setting the temperature

Temperature has the same unit as the score. Sample a few hundred random moves and look at the typical size of the bad changes, say `D`. A starting temperature near `D` accepts a typical bad move with chance about 0.37. A final temperature far below the smallest meaningful change makes the run end as a climber. Then experiment: run with both temperatures multiplied and divided by three and keep what scores better on several test inputs.

Using the fraction of **time** spent in place of the fraction of iterations adapts the schedule to the speed of the machine. Reading the clock costs more than a move, so read it once every few hundred iterations and reuse the value. The price is that two runs no longer behave identically.

### Reading limits

Clues that a task wants heuristics: the statement says your score is proportional to quality; many different outputs are accepted; the instances are generated by a published random process; the time limit is generous and `n` is a few hundred or thousand while the problem is one you recognise as hard. If the statement asks for **the** optimum and the limits are tiny, use exact search or a subset table instead.

### Where the picture breaks

> [!picture] Where the walker is not like the program
> A real landscape has two directions. A solution space has as many directions as there are moves.
>
> | The picture says | What is really true |
> |---|---|
> | hills are smooth | neighbouring scores can jump wildly |
> | you can see how far the top is | you never know the best value |
> | downhill is rare and risky | it is a routine part of the method |
> | one mountain | changing the move set changes the whole map |

The last line matters most. When a search stalls, a different move often helps far more than a different temperature.

Annealing is also the wrong tool when the score is flat almost everywhere, for instance when it only says valid or invalid. There is no slope to follow. Invent a finer score, such as the number of violated rules.

### Mistakes and misconceptions

> [!watch] Changing first, computing afterwards
> You reverse a part of the tour and then compute the difference. The neighbours read are already the new ones, so the difference is 0 or wrong. The running length drifts away from the true one. Compute first, then change.

> [!watch] Printing the last solution
> At the end the search stands at 1050, although it had 1000 on the way. It is allowed to get worse, that is the point of the method. Store a copy whenever a new best value is reached, and print this copy.

> [!watch] Whole-number division in the exponent
> `exp(-delta / T)` with `delta = 3` and `T = 10` as `int`: `3 / 10` is 0, and `exp(0) = 1`. Every bad move is accepted, and the search wanders about without aim. Convert to `double` first.

> [!watch] The wrong sign after changing the goal
> The code was written for "as short as possible", and now points shall be as **high** as possible. Without turning the sign round, good moves are refused and bad ones taken. Watch the best value on a tiny input: it must rise.

> [!watch] The running length in 32 bits
> 5,000 roads of 10^6 each are 5 · 10^9. The sum becomes negative, counts as extremely short, and is stored as the best one. Use `long long`, and compute the length of the final tour once from scratch.

> [!watch] Asking for the time in every step
> One look at the clock can cost more than a cheap move. With 25 nanoseconds per look and 5 per move, five sixths of the time is gone. Ask only every 256th step: `if ((it & 255) == 0)`.

> [!watch] Accepting moves that are not allowed
> The random index equals `n`, and one town lands outside the list or appears twice. The score still looks good, but the output is not a tour and gets 0 points. Test at the end that every town occurs exactly once.

> [!watch] Believing one good run
> With one start value the new setting gives 1040 instead of 1000, and you keep it. With the next one it gives 960. Such differences are chance. Compare the averages over many inputs and at least ten start values before you change anything.

### Check yourself

**1. Predict.** At temperature 10, roughly how often is a move that is worse by 10 accepted?

<details class="answer">
<summary>Use the rule</summary>

`exp(−1)`, about 0.37.

</details>

**2. True or false.** With enough iterations in a contest, simulated annealing is guaranteed to print the optimum.

<details class="answer">
<summary>Think about the word guaranteed</summary>

False. The proof needs a cooling so slow that nobody can wait for it. In a contest you get a good solution, without a guarantee. Keep the best one seen.

</details>

**3. Find the bug.** A solution computes `cut += flipGain(...)` after toggling the side of the vertex.

<details class="answer">
<summary>Which sides does it read</summary>

The gain is computed for the new side, so it has the opposite sign. Evaluate first, then toggle.

</details>

**4. What changes if....** edge weights can be negative in the climbing problem?

<details class="answer">
<summary>Two things to check</summary>

The climb still ends, since each flip strictly gains. The half-of-total guarantee is lost.

</details>

**5. Compute by hand.** Vertex `v` has edges of weight 4 to its own side and 1 and 2 to the other side. What is the gain of flipping it?

<details class="answer">
<summary>Add and subtract</summary>

`4 − 1 − 2 = 1`.

</details>

**6. Explain it back.** Why is only a four-distance change needed for a 2-opt move?

<details class="answer">
<summary>Look inside the slice</summary>

Pairs inside stay adjacent, just reversed, and distance is symmetric. Only the two boundary edges change.

</details>

**7. Cost.** A thousand cities, one million accepted moves. What dominates?

<details class="answer">
<summary>Evaluate against apply</summary>

The reversals: up to a few hundred million swaps in total. Reverse the shorter side of the loop, or use neighbour lists so fewer poor moves are accepted.

</details>

**8. Explain it back.** Why keep a slow scorer at all?

<details class="answer">
<summary>Silent errors</summary>

A wrong delta does not crash. The search then optimises a number that is not the score. Comparing with the slow scorer exposes it at once.

</details>

### A full hand run

Take the triangle again, all weights 1, sides `0 0 0`, and climb. The gains are `+2, +2, +2`. The lowest vertex with positive gain is 0, so flip it. The cut becomes 2. Vertex 0 now has gain `−2`. Its neighbours 1 and 2 were on its side and are now opposite, so each loses `2 · 1` from its gain, leaving `0`. Scan from vertex 0 again: no gain is positive. The final sides are `1 0 0` and the cut is 2, which is also the best possible for a triangle.

Now a case where climbing stops short. Take a square `0-1-2-3-0` with weights 1, 10, 1, 10 in that order, all on side 0. Vertex 0 gains 11, so it flips. Vertex 1 then has gain `10 − 1 = 9` and flips. Vertex 2 then has gain `−10 + 1 = −9`, and vertex 3 has gain `1 − 10 = −9`. No flip helps, and the cut is 20, the two heavy edges. The best split puts 0 and 2 together and cuts all four edges for 22. The climber is stuck on a small hill, and only a downhill step or a smarter move leads away. This is exactly the gap that temperature is meant to cross.

> [!pause] Predict first
> From the stuck state above, which single downhill flips would let the climb continue towards 22?

<details class="answer">
<summary>Then check</summary>

With sides `1 1 0 0` only the two light edges are uncut. Flipping vertex 1 loses 9, after which vertex 2 gains 11 and flips, ending on a split that cuts all four edges. A swap move that flips two vertices together would also find it.

</details>

### Engineering a contest solution

**First,** write the reader, a trivial valid answer and the scorer. Submit it. You now have a baseline and a format check.

**Second,** replace the trivial answer by a greedy one. A good start saves a large part of the search.

**Third,** add moves with delta scoring, and assert in debug runs that the running score equals the full score.

**Fourth,** add the temperature schedule and measure moves per second.

**Fifth,** tune on a fixed set of inputs, changing one thing at a time, and keep a small log of average scores.

Useful speedups for tours: keep for each city a list of its nearest few cities and only propose moves that join near neighbours; store for each city its position so a proposed neighbour can be located at once; reverse whichever side of the loop is shorter.

### Scoring problems with many parts

Real contest scores are often sums: distance driven, plus a fine for each late parcel, plus a fine for each unused van. Keep every part separately in the state, so that a move can report how each part changes and you can print the breakdown while debugging. The weights of the fines shape the landscape. If a fine is much larger than any change in distance, the search behaves as if violations were forbidden and may be unable to cross between two good regions. If it is too small, the best state found breaks rules. A common remedy is to start the fines low and raise them over the run, while still storing as the best only states with no violation.

Delta evaluation for such sums is where most bugs live. A move that shifts one parcel to another van changes the load of two vans, the length of two routes and the arrival time of every later stop on both. When the later arrivals make the delta expensive, either store prefix information that lets the change be read in constant time, or restrict the move so that fewer stops are affected. Then verify with the slow scorer on random states, including empty vans and vans with a single stop.

### Randomness without surprises

A small generator such as **xorshift**, used in the code above, is many times faster than heavier generators and is more than good enough for proposing moves. It must never be seeded with zero, which would make it return zero for ever. To draw an index below `n`, the remainder is fine here: the slight bias towards small values has no visible effect on a heuristic. Fix the seed while developing. When two versions of a solver differ, run both with several seeds on the same inputs, since a single lucky seed can make a worse idea look better.

Debug with a hard limit on iterations rather than a timer, so that a failure repeats exactly. Once the program is correct, switch to the timer and leave a safety margin below the limit, because printing and reading also cost time and judges' machines differ from yours.

### Restarts and beams

**Random restarts** run a climber many times from different starts and keep the best. They are simple and easy to get right. They work well when good solutions are scattered and poorly when they cluster, because each restart throws away what was learnt.

**Beam search** builds a solution piece by piece and keeps the best few hundred partial solutions at each stage. It suits problems where a solution is a sequence of decisions and a partial score is meaningful. It does not revise old choices, which is the opposite habit from local search, and the two are often combined: build with a beam, polish with annealing.

### Change one thing

The rider may now use two riders, each with a loop starting at the shop, and the score is the longer loop. What must change?

<details class="answer">
<summary>Predict, then read</summary>

The state becomes two sequences. New moves are needed: shift a house from one loop to the other, swap houses between loops, and reversal inside one loop. The delta must report the new maximum of the two lengths. Because many moves leave the maximum unchanged, add a small fraction of the total length to the score so the search still feels a slope.

</details>

### Variants and extensions

**Threshold accepting** takes any move worse by less than a limit that shrinks, avoiding the exponential. **Late acceptance** compares with the score from many steps ago and has one setting. **Tabu search** forbids undoing recent moves. **Or-opt** moves a short chain of cities elsewhere, and **3-opt** replaces three edges. **Genetic methods** recombine several solutions and usually need local search inside to compete. Exact methods such as branch and bound give proofs of optimality where annealing gives none.

### What to practise next

Write the three practice programs, then take the walking-loop code and add your own annealing loop around it. Compare its result on random points with and without temperature, over several seeds, and write down the averages.

### Quick recap

Hold a valid solution. Make small closed moves. Score the change, not the whole. Accept bad moves with chance `exp(−d/T)` while cooling. Keep the best. Check against a slow scorer. Expect good answers, never proofs.
