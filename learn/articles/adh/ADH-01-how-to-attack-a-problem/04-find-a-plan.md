---
id: ADH-01.04
title: "Phase 2: find a plan"
level: L2
hard: false
prereqs: [LNG-10]
cues: ["I understand the problem but have no idea", "have I seen this before", "related problem", "work backwards", "what is the last step", "which technique could this be", "the brute force is too slow, what next", "go back to the definition", "did I use all the data", "restate the problem"]
---
> [!story] Seen it before
> Two students meet a new problem: count the pairs whose sum is divisible by 3. The first one starts from nothing and tries clever loops. The second one stops and thinks: "I counted pairs with an **even** sum last week. There, only odd or even mattered, and I grouped the numbers by that. Here, maybe only the remainder by 3 matters." Two minutes later they have the answer.
>
> The second student was not faster at thinking. They had a **related problem** ready, and they asked the question that finds one: what kind of answer is this? Finding the plan is the hard, creative part of solving. But it is not magic. There are questions that lead you to plans, and this section collects them.

### The picture: planning a trip

> [!picture] Getting to a town you have never visited
> You need to reach a small town you have never been to. You do not invent roads. You first ask: **have I been anywhere near it?** If you know the way to a bigger town nearby, you plan to go there first and finish the last stretch from it. If you do not, you open the map at the **destination** and ask which road arrives there, then which road reaches that road, working backwards until you hit a road you know. If no route works, you ask whether a different destination would do: maybe the friend you are visiting can meet you at the station.
>
> | Planning the trip | Planning the solution |
> |---|---|
> | The town you must reach | The **unknown**: what you must output |
> | Your starting point | The **data**: what the input gives you |
> | Roads you already know | Problems and methods you have already solved |
> | Going via a known bigger town | Using a **related problem**, its result or its method |
> | A stop-over town on the way | An **auxiliary problem** or sub-goal |
> | Planning from the destination back | **Working backwards** from the goal |
> | "Meet me at the station instead" | **Restating** the problem into an easier, equal one |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

A plan is a path from what you are given to what you must find. Ideas for the path come from three places:

- **From what you already know.** A related problem with the same kind of answer, a standard technique, a trick you used before.
- **From changing the problem.** A special case, a more general case, a part of the problem, the same problem seen backwards or restated.
- **From the problem's own details.** The limits, a fact you have not used yet, the exact meaning of a key word.

You do not wait for a plan to appear. You ask questions that lead to one, starting with general questions and moving to more specific ones until one of them sparks.

### A tiny example by hand

Start at 1. One move either doubles the number or adds 1. What is the fewest number of moves to reach 45?

Going forwards, there are many choices at every step. So start at the **goal** instead and ask: what came just before 45? 45 is odd, so it cannot be the result of doubling. It must come from 44 by adding 1. And 44? It could come from 22 (doubling) or from 43 (adding 1). Halving gets much closer to 1, so try 22. Continue: 22 from 11, 11 from 10, 10 from 5, 5 from 4, 4 from 2, 2 from 1. That is 8 moves. Working backwards turned a tree of choices into a single path.

![The walk back from 45 to 1 in eight steps](img/backwards.svg)

### The precise version: the plan questions

Ask these roughly in order. Stop when one gives you an idea, and go back to the list when the idea runs out.

1. **What kind of answer is it?** A count of pairs, a fewest number of moves, a largest sum, a yes or no. Pólya calls this **looking at the unknown**.
2. **Have I solved a problem with the same kind of answer?** Can I use its **result**? Its **method**? Do I need to add something (an extra variable, a sorted copy, a counter array) to make it usable?
3. **What is the brute force, and where does it waste time?** The waste is often where the plan comes from: the same sums recomputed, the same pairs checked many times.
4. **Can I solve a special case?** Small n, all values equal, a sorted array, only one query. Then grow the special case back to the full problem.
5. **Can I solve a more general problem?** Sometimes a bigger question is easier, because it shows what really matters. Pólya calls this the **inventor's paradox**.
6. **Can I work backwards?** Assume the goal is reached. What must the last step look like? What would give the answer in one step (the **penultimate step**)?
7. **Can I split it?** Into cases, into sub-goals, into a part I can solve first. Can I solve a part of the problem?
8. **Can I restate it?** Go back to the definitions: replace each key word by what it means. "Divisible by 3" means "remainder 0 when divided by 3".
9. **Did I use all the data?** A limit like n ≤ 20, a fact like "all distinct", a rule you have not used yet.
10. **Which standard tool fits?** Sorting first, splitting in halves, processing left to right with a table of results, a data structure for repeated questions, trying everything when n is tiny.

For question 10, Skiena suggests **modelling**: describe the problem with standard objects, because each object comes with known algorithms. Words in the statement point to the objects:

| Words in the statement | The object it probably is |
|---|---|
| order, arrangement, sequence, tour | a permutation |
| group, team, selection, committee | a subset |
| network, roads, friends, connections | a graph |
| boss and staff, family tree, folders | a tree |
| text, word, pattern, letters | a string |
| locations, points, shapes, distances | geometry |

Later articles add more plan moves: **draw a picture**, **look at the problem from another point of view**, **recast it** in another language (counting as a graph question, for example), and **look at the biggest or smallest object**. ADH-06 treats the first three in depth, and MTH-04 the last.

> [!booknote] Planning in the books
> Pólya's list asks, in this order: have you seen it before; do you know a related problem; look at the unknown; can you use its result or method; could you restate the problem; go back to definitions; solve a more general, more special or analogous problem; solve a part; did you use all the data [[book:POLYA:fm4.html|("How to Solve It" list)]]. His dictionary explains auxiliary problems, working backwards from the goal (the ancient method that Pappus called analysis), and the inventor's paradox [[book:POLYA:part3.html|(Part III)]]. Zeitz names the **penultimate step** [[book:ZTZ:40|(pp. 24–25)]]. Skiena's design questions ask for brute force, a simple rule, a known problem, special cases and standard paradigms [[book:ADM:444|(pp. 431–432)]], and his modelling advice lists the standard objects and the words that point to them [[book:ADM:34|(pp. 17–19)]]. Bentley shows how one new basic operation, reversing part of an array, makes rotating an array almost trivial [[book:PEARLS:26|(pp. 13–15)]].

### Why these questions work

> [!why] Why ask "have I seen it before?" first?
> Pólya compares knowledge to building materials: having bricks does not build a house, but without bricks there is no house. A plan is almost always old knowledge put together in a new way. The question "what kind of answer is it?" is the fastest way to find the right old knowledge, because it filters thousands of things you know down to the few problems with the same kind of answer.
>
> Working backwards works for a different reason. At the start, many moves are possible and few look meaningful. At the goal, the target is fixed and often only a few moves could have produced it. Looking backwards, choices shrink; looking forwards, they grow. This is why the doubling puzzle had a single obvious path backwards.

There is also a reason to move from general questions to specific ones. A general question ("what kind of answer is it?") fits every problem, so it never misleads you. A specific question ("can I sort first?") fits only some problems, but when it fits, it gives a full idea at once. Starting general and moving specific is how you avoid both blank staring and blind guessing.

### Example: from 1 to n by doubling and adding one

**The problem.** Given n (1 ≤ n ≤ 10^18), print the fewest moves to get from 1 to n, where a move doubles the number or adds 1.

**The brute force.** Breadth-first search over the numbers 1 to n finds the true fewest moves, but only for small n, since it visits every number. It is still useful: it is the checker.

**The plan is to work backwards.** An odd number above 1 must go down by one. At an even number `n`, suppose the first halving comes after `2k` subtractions. That takes `2k + 1` moves to reach `n/2 − k`. Halving first and then subtracting `k` times reaches the same number in `k + 1` moves. If the path never halves, it needs `n − 1` subtractions. Halving first and then subtracting to 1 takes `n/2` moves, no more for any even `n ≥ 2`. This covers every possible path.

The walk back from 45, as a program printed it:

{{trace: ADH-01/plan-back45.trace.md}}

The idea in one sentence: "Walk back from n, halving when even and subtracting 1 when odd, and count the steps." The code:

{{code: ADH-01/doubler.teach.cpp region=backwards}}

Is the reason really enough? A breadth-first search computed the true answers, and the walk-back matched every one for n up to 16:

{{trace: ADH-01/plan-table.trace.md}}

A stress run compared the two on 1,000 random n up to 5,000 and seven hand-picked values. They never differed. The walk back takes at most about 2 log₂ n steps: for n up to 10^18 the most it needs is 117 steps (for example at n = 864,691,128,455,135,231).

Look at the table once more, now with the look-back habit. Powers of two (2, 4, 8, 16) need the fewest moves for their size: 1, 2, 3, 4. Numbers like 7 and 15 need the most. The answer depends on the binary digits of n: every 1 digit after the first costs an "add one" move. That is a second explanation of the same result, and it came from the table.

### Example: pairs with a sum divisible by 3

**The problem.** Given n (1 ≤ n ≤ 2·10^5) and a₁, …, aₙ with 1 ≤ aᵢ ≤ 10^9, count the pairs i < j with aᵢ + aⱼ divisible by 3.

**Look at the unknown.** A count of pairs with a property of their sum. That is exactly the kind of answer in the even-sum problem of [[ADH-01.01]]. There, only parity mattered, so we grouped the numbers by parity and counted pairs inside groups.

**Use its method.** Go back to the definition: a + b is divisible by 3 when (a mod 3) + (b mod 3) is 0 or 3. So only remainders matter. The remainder pairs that work are 0 with 0, and 1 with 2. Group the numbers into three counts r0, r1, r2. Pairs inside the 0 group: r0(r0 − 1)/2. Pairs between the 1 and 2 groups: every one of r1 with every one of r2, so r1 · r2.

On the sample 4 9 5 7 12 2:

{{trace: ADH-01/plan-mod3.trace.md}}

{{code: ADH-01/mod3pairs.teach.cpp region=mod3pairs}}

A stress run against the all-pairs brute force passed 1,000 random tests and six hand-made ones. Notice that the new part (pairs **between** two different groups) was not in the old problem. The related problem gave the method, and a small change made it fit. That is the usual way a related problem helps.

### More plan moves in one line each

- **Add an auxiliary element.** An extra array, a sentinel value at the end, a sorted copy, a counter per value. Add it for a reason, not at random: it should make a known result usable.
- **Keep the symmetry.** If two parts of the problem play the same role, treat them the same way in your plan. Breaking a natural symmetry by accident often creates extra cases and bugs.
- **Solve a stepping stone.** Find something easier to compute from the data that helps compute the answer. Prefix sums are a stepping stone for range sums.
- **Generalise on purpose.** "Count pairs with sum divisible by 3" becomes "by k", and the method (group by remainder) is easier to see.
- **Write "no, because …".** When you reject a plan, write the reason. Skiena points out that a clear reason often reveals that the rejection was wrong.

### Where the picture breaks

- **A traveller has a map; a solver draws it.** For towns, roads already exist and are printed. For a new problem, the "roads" (methods that might work) appear only as you try things. Small cases and brute force are how you draw your map.
- **Changing the destination is allowed in problems.** A traveller can rarely change where they need to be. A solver can often replace the problem by an equal one that is easier, as long as the answers are the same. Restating is one of the strongest moves you have.
- **A detour can be harder than the trip.** A stop-over town is always easier to reach than the final one. An auxiliary problem might be harder than the original. Pólya notes that a side problem costs time, so choose it for a reason: it is easier, or it teaches you something, or at least it is fresh.

### Mistakes and misconceptions

> [!watch] Reaching for a fancy technique first
> Seeing "n ≤ 2·10^5" and thinking "segment tree" before understanding the problem skips the easy questions. Many problems at this level need a count, a sort or a single pass. Ask the general questions first; fancy tools come at question 10, not question 1.

> [!watch] Forcing a related problem that does not fit
> A related problem helps when its **unknown** matches yours. "Shortest path" methods do not help to count paths, even though both mention paths. Check that the old problem asks for the same kind of answer before borrowing its method.

> [!watch] Leaving a datum unused
> If your plan never uses "n is even" or "all values are different", either the fact is a hint, or your plan solves a harder problem than needed and may be too slow. Pólya's question "did you use all the data?" often finds the missing step.

> [!watch] Keeping the plan only in your head
> A plan held in your head feels complete and hides gaps. Write it as two to five short lines before coding. Gaps show up as lines you cannot write.

> [!watch] Jumping between ideas every minute
> Trying many ideas is good; abandoning each one after thirty seconds is not. Give an idea enough time to either work or fail for a clear reason. Then vary it with purpose: change one thing, keep the rest.

> [!watch] Believing a simple rule because it sounds right
> "Always take the biggest" and "always halve when you can" sound reasonable, and sometimes they are wrong. The doubling plan came with a reason and a stress test. A rule without either belongs in [[ADH-01.05]], the counterexample hunt, before it goes into code.

> [!watch] Planning without estimating the cost
> The plan is right, and only when typing do you notice that it needs `n²` steps for `n = 200,000`. Half an hour is lost. The last line of each plan is its cost: number of steps, memory, and the comparison with the limits.

### Check yourself

**1. Look at the unknown.**
A problem asks for the fewest coins that make a given amount. Name the kind of answer, and one kind of problem you might know with the same kind of answer.

<details class="answer">
<summary>Answer</summary>

It is a "fewest number of steps" answer. Problems with the same kind of answer include the doubling puzzle in this section (fewest moves) and shortest paths in general. That suggests thinking of amounts as positions and coins as moves, which later leads to breadth-first search or dynamic programming.

</details>

**2. Predict the output.**
What is the fewest number of moves from 1 to 100 with "double" and "add 1"?

<details class="answer">
<summary>Answer</summary>

Walk back: 100 → 50 → 25 → 24 → 12 → 6 → 3 → 2 → 1. That is 8 moves. Check with the binary digits: 100 is 1100100 in binary, 7 digits and three 1s. Six doublings plus two additions (the 1s after the first) give 8.

</details>

**3. Use the method.**
Count pairs i < j with aᵢ + aⱼ divisible by 4. Which remainder groups pair up?

<details class="answer">
<summary>Answer</summary>

Remainders 0 with 0, 2 with 2, and 1 with 3. The count is r0(r0 − 1)/2 + r2(r2 − 1)/2 + r1 · r3. Groups that pair with themselves use "choose 2"; two different groups multiply.

</details>

**4. Work backwards.**
You have a 5-litre jug and a 3-litre jug and a tap. You want exactly 4 litres in the big jug. What state must come just before the end?

<details class="answer">
<summary>Answer</summary>

One way: the big jug is full (5 litres) and the small jug already holds 2 litres, so pouring from big into small moves exactly 1 litre and leaves 4. Working backwards again: how do you get 2 litres into the small jug? Fill the big jug and pour into the empty small jug (5 − 3 = 2 left in the big one), empty the small jug, pour the 2 litres across. Then refill the big jug and finish.

</details>

**5. Explain to a friend.**
Why does working backwards help in the doubling puzzle, while working forwards does not?

<details class="answer">
<summary>Answer</summary>

Forwards, every number has two possible next moves, and nothing tells you which one leads to n. Backwards, the goal decides: an odd number has only one possible previous step, and for an even number halving is never worse. So backwards there is no real choice to make.

</details>

**6. What changes if …**
… the moves are "double" and "subtract 1", and you go from 1 to n? Does walking back still work the same way?

<details class="answer">
<summary>Answer</summary>

The reverse moves become “halve when even” and “add 1”. Stop at 1. At an odd number above 1 the addition is forced. At an even number, every route to 1 must eventually halve. If it adds `2k` times first, it reaches `n/2 + k` in `2k + 1` moves. Halving first and adding `k` times reaches the same number in `k + 1` moves. So immediate halving is optimal here too. For example, `7 → 8 → 4 → 2 → 1` shows why a forward search limited to 7 would miss the best route.

</details>

### Variants and next steps

- **Checking that a plan is right before coding it**: [[ADH-01.05]].
- **Stuck with no plan at all**: [[ADH-01.07]].
- **Halving as a plan**: binary search in [[SRC-03.01]].
- **Grouping by a key and counting**: the counting rules in [[CMB-01.01]].
- **Pictures, other points of view and recasting**: ADH-06 (Constructive and greedy).
