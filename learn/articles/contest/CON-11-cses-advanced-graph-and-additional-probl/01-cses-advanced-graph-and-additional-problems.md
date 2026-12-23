---
id: CON-11.01
title: "CSES Advanced Graph and Additional Problems"
level: L7
hard: true
prereqs: [DP-08]
cues: ["CSES Advanced Graph and Additional Problems", "CSES advanced graph sweep", "Div. 1 practice", "problems rated 2100 to 2500", "tags hidden", "which graph am I searching", "minimise the pass level", "binary search on the answer with a graph check", "0-1 BFS", "state graph modelling", "days 1356 to 1397", "block 135", "block 136", "block 137", "block 138"]
---

> [!story] The map is not on the page
> Day 1359 of the Ladder. Ravi opens a problem from the advanced graph set. It talks about towns and roads, so it is surely a graph problem. Ravi starts typing Dijkstra's algorithm before finishing the last paragraph.
>
> Forty minutes later the program is complete and wrong. The roads in the statement were not the edges that needed searching. The thing to search was a pair: the town, and how Ravi had arrived there. The statement drew one map, and the solution lived on another.

This lesson covers four blocks, 135 to 138, which run from day 1356 to day 1397. The first part works through the last of the CSES advanced graph problems and then turns to Codeforces graph problems rated 2100 to 2500. The second part clears the CSES additional problems and ends with mixed problems, again rated 2100 to 2500, with the tags hidden. That band is where Div. 1 practice starts to bite.

The general sweep method is in [[CON-06.01]], the log is in [[CON-06.03]], and the routine for a problem with no label is in [[CON-10.01]]. This page adds what is particular to hard graph work: **deciding which graph to search,** and checking that decision before you write code.

### What the forty two days hold

| Kind of day | Days |
|:---|---:|
| Study | 25 |
| Contest | 6 |
| Review | 5 |
| Checkpoint and its review | 5 |
| Rest | 1 |
| **Total** | **42** |

The 25 study days name 45 CSES problems. Sixteen come from Advanced Graph Problems, eight from Additional Problems I and twenty one from Additional Problems II. Nine of those entries are marked as redos. Ten study days also give Codeforces work, nineteen problems in all.

![Study days form the largest share of the forty two, followed by contests, reviews, checkpoints and one rest day.](img/days.svg)

By the last day the plan has named all 28 advanced graph problems and all 30 of Additional Problems I. It names 25 of the 30 in Additional Problems II. Count your own ticks before you decide you are finished: a problem named is not the same as a problem you can rebuild from a blank file.

The phase allows about three hours a day and a box of 60 to 75 minutes. Two hard problems with honest boxes and a log line can fill a day. Three rarely fit, so decide in the first ten minutes which one is likely to move.

### The picture: a travel agent with two maps

> [!picture] The map on the wall and the map on the desk
> A travel agent has a road map on the wall. A customer asks for a route where fuel must never run out. The wall map cannot answer that, so the agent draws a second map on the desk. Each dot on it says both where you are and how much fuel is left. An ordinary route search on the desk map then answers the question.
>
> | At the agency | In the problem |
> |:---|:---|
> | the wall map | the graph in the statement |
> | the desk map | the graph you actually search |
> | a dot on the desk map | a state: place plus whatever affects the future |
> | a line on the desk map | one legal move between states |
> | the customer's condition | the rule that decides which lines exist |
> | the price of a line | the edge weight |

The wall map is given to you. The desk map is your work. Most of the difficulty in this band is in drawing it, and very little is in the search itself.

### Five questions before any code

Write the answers down. A minute on paper costs less than a rewrite.

1. **What is one state?** Name everything that changes what can happen next. If two visits to the same town can have different futures, the town alone is not the state.
2. **What is one move?** Say when it is allowed and what it costs.
3. **How many states and moves are there?** Multiply. A hundred thousand towns with two colours is small. A hundred thousand towns with a fuel level up to a billion is not.
4. **What is being optimised?** A shortest total, a smallest largest value, a count, a yes or no. Each points to a different tool.
5. **Is there a number you could guess and then check?** If checking a guess is easy and a larger guess never hurts, search on the answer.

| Signal in the statement | What to draw | Article |
|:---|:---|:---|
| a rule about the previous road | state holds the last road type | [[GR-03]] |
| every move costs 0 or 1 | a deque instead of a heap | [[GR-03]] |
| smallest largest price, widest route | threshold plus a reachability check | [[SRC-05]] |
| roads vanish one at a time | read the list backwards and join | [[DS-14]] |
| one-way roads, mutual reach | collapse strong components | [[GR-07]] |
| any route may use a road once | flow with capacities | [[GR-10]] |

> [!pause] Predict
> A statement says the battery recharges only in certain towns and every road uses some charge. Is the town enough as a state? Decide before you open the answer.
>
> <details class="answer">
> <summary>Two arrivals, two futures</summary>
>
> No. Arriving with a full battery and arriving nearly empty allow different next roads, so the charge belongs to the state, or you must keep only the best charge per town and argue that more charge is never worse.
>
> </details>

### Example problem E1 · The toll pass

This is an original problem, not one from the block. There are `n` towns joined by two-way roads, and each road has a price. You buy a pass of level `P`: every road priced at most `P` is free. You also hold `K` vouchers, and each voucher pays for one dearer road. Find the smallest `P` that lets you travel from town 1 to town `n`, or report that no route exists. Take `n` and the number of roads up to 200 000.

**First guess, and why it fails.** A natural idea is to find the route whose dearest road is as cheap as possible, then spend vouchers on its `K` dearest roads. Four towns and one voucher break it.

![Two routes run from town 1 to town 4, one with prices 5 and 6 and one with prices 2 and 9.](img/toll.svg)

The route through town 2 has the smaller dearest road, 6. A voucher removes the 6 and leaves 5. The route through town 3 has a dearest road of 9, which looks worse. A voucher removes the 9 and leaves 2. The answer is 2, and the guess returns 5. The vouchers change which route is best, so the route cannot be chosen first.

**Brute force.** On a tiny map, try every route that visits no town twice. Sort the prices on the route from dearest to cheapest. Skip the first `K`. The next price is the level this route needs.

{{code: CON-11/toll.brute.cpp region=brute}}

It is slow and hard to get wrong, which is what you want from a referee.

**Turn the question around.** Do not ask for the smallest level. Ask: with level `P` fixed, how few vouchers do I need? Now every road has a cost of 0 or 1, and the question is an ordinary shortest path. A higher level only turns 1s into 0s, so the number of vouchers needed never goes up. That is exactly the shape that allows binary search.

{{trace: CON-11/toll.trace.md}}

Only 0 and the road prices can be answers, because nothing changes between two neighbouring prices.

### Why the method is right

> [!why] The one-line idea
> Feasibility is monotone in the level, and for a fixed level the cheapest number of vouchers is a shortest path with weights 0 and 1.

**Monotone.** Take any route that needs at most `K` vouchers at level `P`. Raise the level. No road on it becomes dearer than the level if it was not before, so it still needs at most `K`.

**The check.** For a fixed `P`, a route needs one voucher for each road priced above `P`. Its cost in the 0 and 1 graph is that count. The smallest count over all routes is the shortest distance, so level `P` works exactly when that distance is at most `K`.

**The search.** The levels are sorted. The last one makes every road free, so it works whenever the two towns are connected at all. Binary search returns the first level that works.

**The deque.** A road of cost 0 puts the next town at the front, a road of cost 1 at the back. The deque then holds towns in order of distance, with at most two different distances in it, as in ordinary breadth first search.

On the four towns at level 2: the road 1 to 3 is free, the road 3 to 4 costs one voucher, so the distance is 1 and the level works. At level 0 every road costs a voucher, both routes need 2, and the level fails.

### What it costs

Sorting the prices takes `O(m log m)`. Each check takes `O(n + m)`, and the search makes about `log m` of them, around 18 for 200 000 roads. The total is `O((n + m) log m)` with `O(n + m)` memory. Prices fit in `int`, and a voucher count is at most the number of roads.

A second method exists: run Dijkstra over states (town, vouchers used). It takes about `K` times longer, so it is only reasonable when `K` is tiny. Comparing the two on paper is a good habit: the limits tell you which drawing of the desk map you can afford.

### The code, two ways

The teaching version keeps the check in its own function and names things in words.

{{code: CON-11/toll.teach.cpp region=teach}}

The contest version is the same idea in less space.

{{code: CON-11/toll.contest.cpp region=contest}}

`partition_point` finds the first level for which the test is false, and the test asks whether too many vouchers are needed. Both programs were compared with the brute force on 1,000 random maps and a set of edge cases, including self loops, repeated roads and a disconnected pair.

### Working the CSES part

The sixteen advanced graph problems on the days ahead are named in your plan. This lesson solves none of them. Use the same five questions, then these habits.

**Box first, map second.** The section heading already says graph. It does not say which graph. Give yourself the whole box before you look anything up.

**Queries change the tool.** When one map is asked many questions, ask what could be computed once: a tree, a component label, an ordering, or an answer for all queries in a batch.

**Redos are exams.** For a marked redo, start from an empty file. If you cannot rebuild it, log it as not solved alone, whatever happened last time.

**Additional problems are mixed.** Their headings hide the method. Treat them as the drawer of odds and ends from [[CON-10.01]] and read the limits before the story.

> [!pause] Recap
> Search on the answer needs two things. Name them.
>
> <details class="answer">
> <summary>Both conditions</summary>
>
> A way to check one guess quickly, and monotonicity: once a guess works, every larger (or every smaller) guess works too.
>
> </details>

### Working the Codeforces part

On days 1373 to 1376 the tag is visible: graphs. On the last days it is hidden. The difference matters less than it seems, because at 2100 to 2500 the tag rarely tells you the state or the tool.

Read every statement twice and restate it without the story. Solve the two smallest interesting cases by hand. If you have a candidate, attack it with a case designed to break it before you write anything, as the four towns did above. When the box ends, read one hint only, then give yourself fifteen more minutes. After an editorial, close it and write the code yourself.

After a contest, upsolve the first problem you missed. One finished upsolve teaches more than three half-read editorials.

### A second picture and a third example

> [!picture] The photo album read backwards
> Flip through an album of a bridge being taken down, from the last page to the first. The bridge now appears to be built, plank by plank. Building is easy to follow: two banks become joined once, and they stay joined.
>
> | In the album | In the problem |
> |:---|:---|
> | a page | a moment in the list of changes |
> | a plank taken away | a road deleted |
> | turning pages backwards | processing the list in reverse |
> | two banks becoming joined | two groups merging |
> | the first joined page, seen backwards | the last moment they were connected |

Take three towns with roads 1 to 2, 2 to 3 and 1 to 3, closed in the order third, first, second. Read it from the end. With everything closed, towns 1 and 3 are apart. Reopen the second road, 2 to 3: still apart. Reopen the first, 1 to 2: now town 1 reaches town 3 through town 2. That road was closed by the second closure, so the second closure is the moment the towns were cut off. No deletion was ever simulated, and each step was one union of two groups.

The same reversal helps with many statements about destroyed roads or removed cells. Its condition is that the whole list is known in advance. If each deletion depends on your previous answer, the album cannot be read backwards.

### Where the picture breaks

The desk map works when the number of states stays small and moves cost something that adds up. It fails in three places. When two players choose moves in turn, you need game values, not a shortest route. When the state must remember the whole set of towns visited, the map is exponential and only works for about twenty towns. When a condition concerns the route as a whole, such as "no road price appears twice", there may be no small state at all, and you need a structural idea instead.

### Mistakes to avoid

> [!watch] Choosing the route before spending the vouchers
> The cheapest-peak route on the four towns gives 5. The true answer is 2.

> [!watch] Binary search on a property that is not monotone
> "Exactly K expensive roads" can be true at one level and false at a higher one. Ask for at most K.

> [!watch] Marking a town as finished too early
> Town 4 is reached first over a paid road, with the cost 1. Later a free way arrives with 0, but 4 is already marked. The answer is 1 too large. Compare the distances: `if (d + w < dist[v])`.

> [!watch] Forgetting that the goal may be unreachable
> Town `n` lies on an island. The binary search ends at the largest price, and you print it. Test once with all roads free: if that does not work either, the answer is −1.

> [!watch] A list of levels without 0
> With enough vouchers everything is free. The search looks only among the prices 3, 5 and 9 and answers 3. Add the 0 to the list, or let the search run over all numbers from 0.

> [!watch] A state that forgets something
> You arrive in town 3 with a voucher or without one. If only the cheaper arrival is kept, the voucher may be gone that you need later. Everything that decides about further moves belongs into the state.

> [!watch] Running a check per candidate without sorting and halving
> Trying all 200 000 prices one by one costs about 200 000 searches instead of 18.

### Check yourself

**1.** Predict the answer for two towns joined by one road of price 7, with no vouchers.

<details class="answer">
<summary>One road</summary>

7. The pass must cover it.

</details>

**2.** True or false: with one voucher on that map the answer is 0.

<details class="answer">
<summary>Spend it</summary>

True. The voucher pays for the only road, and the pass covers no other. The search must allow the price 0 for this.

</details>

**3.** Find the bug: a solution returns the first level where the vouchers needed equal `K`.

<details class="answer">
<summary>Equality is too strict</summary>

Between two prices the number of vouchers needed can jump, for example from 5 to 2, and never equal `K = 3`. A solution exists as soon as **at most** `K` are needed.

</details>

**4.** What changes if the roads are one-way?

<details class="answer">
<summary>Only the edges</summary>

Add each road in one direction. Monotonicity and the check are unchanged.

</details>

**5.** Compute by hand: a single route has prices 4, 8, 1, 6 and `K = 2`.

<details class="answer">
<summary>Skip two</summary>

Sorted from dearest: 8, 6, 4, 1. Skip 8 and 6. The answer is 4.

</details>

**6.** Explain it back: why does a deque replace the heap here?

<details class="answer">
<summary>Two distances at a time</summary>

Weights are 0 or 1, so every waiting town has distance d or d plus 1. Front and back keep them in order.

</details>

**7.** What does the check cost on 200 000 roads over the whole search?

<details class="answer">
<summary>About eighteen passes</summary>

Each pass is linear, so a few million basic steps in total.

</details>

### Change one thing

Suppose a voucher makes a road half price instead of free, and you must minimise the total money paid with at most `K` vouchers. Now there is no pass level to search on. Which of the five questions gets a different answer?

<details class="answer">
<summary>The state and the weight</summary>

The quantity is a sum, so search states (town, vouchers used) with Dijkstra, where each road offers two moves: full price, or half price using one more voucher. Binary search disappears, and the cost grows by a factor of `K + 1`.

</details>

### Variants and extensions

The same turn-around solves many statements: smallest fuel tank that reaches a goal, smallest number of hours before every town is linked, largest minimum width of a delivery route. When the check is connectivity alone, sorting the roads and joining them with union-find answers without any binary search. When many pairs ask at once, a spanning tree or parallel binary search answers them in one batch.

The practice assignment on the article page gives three original programs: a route with a rule about colours, a list of road closures, and a route that must be widest first and shortest second.

### Quick recap

The statement's graph is not always the graph you search. Name the state, the move, the size and the goal. Look for a guess that is easy to check and monotone. Break your own idea with a tiny case before you type, keep a brute force as referee, and log what would have told you sooner.
