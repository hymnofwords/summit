---
id: SRC-07.01
title: "Pruning"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["pruning a search", "branch and bound", "cut a branch", "bound on the best answer", "lower bound", "upper bound", "feasibility check", "cannot reach the target any more", "prune when worse than best so far", "stop early in backtracking", "search tree too big", "exponential search made fast", "largest clique small n", "distinct numbers with given sum", "symmetry cut", "count of calls", "optimistic estimate"]
---

> [!story] The road-trip planner
> Karim plans a trip through twelve towns and wants the cheapest route. His first tool lists every route and adds up the costs. That is twelve factorial routes, nearly half a billion, and the laptop fan starts to scream. Then he adds one rule. After a good route is found, say one that costs 35, any route that has already cost 38 after a few legs is dropped on the spot. So is a route that has cost 20 and still has three towns to visit, each at least 6 away. The planner no longer looks at the million routes below such a leg. The answer is the same as before. Only the work is smaller, often by a factor of a thousand.

A backtracking search builds a solution one choice at a time, and the number of partial solutions is usually enormous. **Pruning** is any test that proves a partial solution cannot lead to what you want, so that the whole subtree below it can be skipped. This article is about the tests: what kinds exist, how to design a bound that is both safe and sharp, and how to check that you did not cut away a good answer. The simple form, a feasibility cut inside a search, was introduced in [[SRC-04.03]]. Here we add the bound against the best answer so far, which turns a search into branch and bound.

### The picture: a route planner that drops hopeless routes

> [!picture] Spent so far, plus the least still to pay
> The planner holds the cost of the best complete trip so far. At every leg it asks one question: "even if the rest of this trip is as cheap as it could possibly be, would the total beat the best trip?" If not, the branch is dropped.
>
> | In the planner | In the search |
> |---|---|
> | the cheapest complete trip found so far | `best` |
> | money spent on the legs chosen so far | the cost of the partial solution |
> | the least the remaining legs can cost | an optimistic estimate, a lower bound for a minimisation |
> | dropping a route | `return` from the recursive call |
> | every route below the dropped leg | the subtree that is never visited |
> | a route that cannot even be completed (a town is closed) | a feasibility cut |

![A tree of route choices. The best complete trip found so far costs 35. Branch A has spent 38 and is cut. Branch B has spent 20 and needs at least 18 more, making 38, and is cut. Branch C has spent 12 and needs at least 14 more, making 26, and goes on.](img/planner.svg)

The trace below runs the same idea on a very small question: the largest group of mutual friends among six people. The bound is "people in the group so far, plus the people who could still join".

{{trace: SRC-07/bound.trace.md}}

Call 5 reaches the group `{0,1,2,3}` of four people, so `best` is 4. At call 6 the group is only `{1}`: with two candidates it could reach three people, which is no better than 4, so the branch is cut. When control returns to the first call, the remaining candidates `{2,3,4,5}` would give at most four people, so the whole loop stops. Six calls instead of dozens.

### The idea in plain words

**Three kinds of cut.** Every pruning rule is one of these.

1. **Feasibility.** The partial solution can never be completed. A sum that is already too large, a town that cannot be reached, a cell with no digit left. The test needs no knowledge of the best answer.
2. **Bound.** The partial solution can be completed, but never into something better than the best known. This needs an *optimistic estimate* of what the rest can achieve.
3. **Symmetry or duplicate.** The same solution, or a mirror image of one already seen, would be found again. Fix an order of choices (for example "numbers in increasing order") or fix one choice (the first step goes right, then double the answer).

**The safe-bound rule.** For a minimisation, the estimate of the remaining cost must never be larger than the true remaining cost. For a maximisation, the estimate of the remaining gain must never be smaller than the truth. An estimate on the optimistic side only makes you explore a little too much. An estimate on the pessimistic side cuts away answers and the program prints a wrong result. This is the single most important rule of this article.

**The sharp-bound goal.** The closer the estimate is to the truth, the more is cut. A bound of zero is safe and useless. The exact answer is perfect and costs as much as the search. Good bounds are cheap to compute and fairly close.

**The cut should be early.** A cut at depth 2 removes a whole tree. A cut at depth 20 removes a twig. When you have a choice, put the checks that cut often near the top, and find a good answer early so that `best` is tight from the start.

**When the cut is** `<=` **and when it is** `<`. If you only want the best value, a branch that can at most tie the best can be cut: use `<=` for a maximisation (`size + candidates <= best`) and `>=` for a minimisation (`cost + bound >= best`). If you must count or list *all* optimal solutions, ties must survive, and the cut becomes strict. And if you count all solutions of any kind, no bound against `best` is allowed at all: only feasibility and symmetry cuts remain.

### A tiny example by hand

Find the sets of three different numbers from 1 to 6 that add up to 10.

- Choose numbers in increasing order, so each set appears once. This is the symmetry cut.
- Suppose the first two numbers are 1 and 2. One more number from 3 to 6 must bring the sum to 10, so it would have to be 7. The largest number available is 6, so the branch is dead. This is a feasibility cut that uses the least and the largest sums still reachable.

The trace shows the whole search with the reachable range at each call.

{{trace: SRC-07/distsum.trace.md}}

Call 3 is the example: with next number 3, one number left to choose and a need of 7, the reachable range is only 3..6, so the call is cut. Calls 11, 17, 18, 19 and 20 are cut the same way. Three sets survive: `{1,3,6}`, `{1,4,5}` and `{2,3,5}`. Without the range test the search would visit every increasing triple, that is 20 triples and all their prefixes.

### The precise version

The code below is a general branch and bound for a minimisation. It takes the start state, a function that lists the children of a state with their step costs, a lower bound on the remaining cost, and a test for a finished state.

{{code: SRC-07/snippets.cpp region=bound-skeleton}}

Rules to remember:

1. The lower bound is for the *rest* of the cost, and it must never exceed the true rest.
2. Compare `cost + bound >= best`, because a tie cannot improve the answer.
3. Start `best` at a very large value, or at the cost of a quick greedy solution. A good first answer prunes from the first call.
4. Reset `best` for every test case when a program reads many cases.
5. Keep the bound cheap. A bound that takes as long as the search it saves is a loss.

### Why it works

**In one breath.** A cut branch is only a branch whose best possible completion is already no better than the answer in hand, so cutting it cannot change the final answer.

**The full argument.** We prove that branch and bound for a minimisation returns the same value as plain search.

*Claim: if the lower bound is safe, no solution better than `best` is lost.* Take a state `s` with cost `c` that is cut because `c + bound(s) >= best`. Every complete solution below `s` has total cost `c + r` where `r` is its true remaining cost. A safe bound means `bound(s) <= r` for each of those. So the total is at least `c + bound(s) >= best`. None of them is strictly better than `best`.

*Claim: `best` is never worse than at the start of the call.* The value only decreases, because it is changed only to the minimum of itself and a found cost. So a cut that was valid when it was made stays valid.

*Conclusion.* The search ends with the minimum over all solutions that are not strictly worse than the best at the time they were met. By induction on the order of discovery, that is the global minimum.

For a feasibility cut the argument is simpler: if no completion exists, the subtree contains no solution at all.

**Check on the tiny example.** The cut at call 3 of the trace says no pair of numbers from 4..6 sums to 7. The smallest pair sum is 9, so none does.

### What it costs

The cost depends on how early good answers appear and how sharp the bound is, so there is no formula. In the worst case the search is as large as before plus the cost of the tests. In the typical case the difference is dramatic. The table below, produced by the program, shows the number of recursive calls with and without the cut for two searches from this article.

{{code: SRC-07/pruning.run.md}}

For the clique search the bound cuts the number of calls by a factor of fifteen to thirty. For the sum search, the plain loops always make 8.6 million calls. Stopping the loop at the last useful number removes under ten per cent. The sum bounds reduce the calls to a few hundred when the target is extreme (36 or 200) and to a million for the middle target 120, where almost every branch has a real solution below it. Pruning helps most when most branches are hopeless.

### Example problem E1: the largest group of friends

> **Problem.** There are `n` people and `m` pairs of friends. Find the size of the largest group in which everybody is a friend of everybody else.
>
> Limits: `1 <= n <= 36`, `0 <= m <= n(n - 1)/2`.
>
> Sample input: `6 9` and the pairs `1 2`, `1 3`, `1 4`, `2 3`, `2 4`, `3 4`, `4 5`, `5 6`, `3 6`. Sample output: `4`.

People 1, 2, 3 and 4 know each other, which gives a group of four. No group of five exists.

**Plan.**
1. **Masks.** Keep, for each person, the set of friends as a bit mask.
2. **Grow.** The state is the group so far (only its size matters) and the set of *candidates*: people who know everybody in the group and who come later in the numbering. Each person is tried as the next member, and the candidates shrink to the friends of that person.
3. **Bound.** If the group size plus the number of candidates is not larger than `best`, even adding every candidate would not help: stop.

The later-in-the-numbering rule is the symmetry cut. A group is only built in increasing order of its members, so each group is reached once.

{{code: SRC-07/clique.teach.cpp region=solve}}

The program was compared with a brute-force program that tests every subset of people for being a clique, on inputs up to 14 people. The 1,000 random inputs have 1 to 13 people and a friendship density between 0 and 100 per cent. The hand-made inputs include one person, two strangers, two friends, eight people who all know each other, fourteen people who all know each other, a random half-dense graph of 14, a path of 14 and two triangles sharing a person.

**Cost.** The bound is not strong in the worst case, but for 36 people it is far faster than the `2^36` subsets. The measured table above shows calls falling by a factor of 15 to 30.

**Contest version.** The same recursion in a few lines, using the `<bit>` header.

{{code: SRC-07/clique.contest.cpp region=snippet}}

### Example problem E2: distinct numbers with a given sum

> **Problem.** Count the sets of exactly `k` different integers from `1` to `M` whose sum is `S`.
>
> Limits: `1 <= k <= M <= 30`, `1 <= S <= 500`.
>
> Sample input: `6 3 10`. Sample output: `3`.

**Plan.**
1. **Increasing order.** Choose the numbers in increasing order, so each set is built once.
2. **State.** The smallest number still allowed, the number of numbers still to choose and the sum still needed.
3. **Range cut.** The smallest sum of `left` numbers starting at `next` is `left · next + left(left - 1)/2`. The largest is `left · M - left(left - 1)/2`. If the need is outside this range, return 0.
4. **Loop limit.** The next number cannot exceed `M - left + 1`, or too few numbers remain above it.

{{code: SRC-07/distsum.teach.cpp region=solve}}

The program was compared with a brute-force program that tests every subset of the numbers 1 to `M` for `M` up to 16. The 1,000 random inputs have random `M` and `k`, and a target either inside the possible range or random up to 200. The hand-made inputs include `M = 1` with the only possible target and with an impossible one, all five numbers of 1..5 with the full sum and with one less, a few `M = 22` cases (one number, all numbers, four numbers) and a huge target of 500.

**Cost.** The number of calls is at most the number of increasing prefixes that can still be completed. See the table above.

**Contest version.** For counting there is no need to search at all: a table of "ways to pick `j` numbers with sum `s`" is filled in `O(M · k · S)` steps.

{{code: SRC-07/distsum.contest.cpp region=snippet}}

This is the lesson of the second problem. Pruning makes a search faster, but when the question is only *how many* and the state is small, a table beats any search ([[DP-01]]). Use pruning when the answer needs the solutions themselves, or when no table fits.

### Where the picture breaks

> [!picture] The planner knows the real cost of a leg
> The planner has road maps with true distances, so the estimate of the rest is easy and the bound is cheap. A program has to invent the estimate, and it has to prove it is safe.
>
> | The planner says | The program must also know |
> |---|---|
> | the cheapest remaining legs are on the map | the estimate is something you design; there is no map |
> | a leg that is too costly is dropped | a cut is valid only when the estimate is on the optimistic side |
> | a good trip is found by experience | `best` starts empty or huge, and the search must find its first good answer |
> | the trip planner wants one cheapest trip | counting all solutions allows no cut against `best` at all |

### Mistakes and misconceptions

> [!watch] A pessimistic bound loses the answer
> If the estimate of the remaining cost is too big, a branch that holds the optimum is cut and the program prints something larger than the truth. Test every bound on small inputs against a brute-force search.

> [!watch] `<` where `<=` is needed, or the reverse
> For a minimisation, `cost + bound > best` keeps branches that can only tie. The program is correct but slow. And `>=` is wrong when you must report how many optimal solutions exist: ties must be kept then.

> [!watch] Bounding a counting problem
> The task is "how many plans cost at most 10?". You copy the search for the cheapest plan, with its cut "stop if the cost reaches `best`". After the first plan of cost 5, all plans of cost 6 to 10 are cut off, and the count is far too small. For counting, cut only branches that contain **no** valid plan.

> [!watch] A `best` that survives between test cases
> Global variables keep their values. A second test case starts with the first case's answer as the bound, and its true optimum is cut. Reset `best` at the start of each case.

> [!watch] A bound that costs more than it saves
> If computing the estimate takes as long as the subtree it cuts, the search gets slower. Update the estimate incrementally: subtract the part that was used in the last step instead of recomputing the whole sum.

> [!watch] Not finding a good answer early
> With `best` still at infinity nothing is cut. Try the most promising choice first (see [[SRC-07.02]]), or start from a quick greedy answer.

> [!watch] Leaving the loop with `break` although the list is not sorted
> You add numbers and want the sum 5 from `9 2 3`. The line `if (sum + a[i] > 5) break;` stops at the 9 and never tries 2 and 3. `break` says "all later ones are too large as well", and that is true only in a rising order. Sort first, or use `continue`.

### Check yourself

**When is a branch really dead?** Choose a subset of [8, −3, 4] with sum 5. After taking 8 you are already over the target. Can the search return?

<details class="answer">
<summary>Show the reasoning</summary>

Taking −3 next reaches 5. The shortcut “too large, stop” assumes every remaining choice can only increase the sum or leave it alone. With negative numbers, add all remaining negatives to get the smallest possible total. Here that lower bound is 5. Prune only if even that bound exceeds the target, or if the largest possible total falls short.

</details>

**1. Spot the cut.** In E2 with `M = 10`, `k = 4` and the first number 5, the sum still needed is 20 for three more numbers. Is the branch cut?

<details class="answer">
<summary>Show answer</summary>

The next number is 6 and three numbers remain. The smallest sum is `6 + 7 + 8 = 21`. The need of 20 is below 21, so the branch is cut. Using the formula: `3 · 6 + 3 · 2 / 2 = 18 + 3 = 21`.

</details>

**2. Safe or not.** A search for the cheapest tour cuts a branch when `cost + (number of unvisited towns) >= best`. All road costs are at least 3. Is the cut safe?

<details class="answer">
<summary>Show answer</summary>

Yes. Each remaining leg costs at least 3, so the true remaining cost is at least `3 · (number of unvisited towns)`. The estimate `1 · (number of unvisited towns)` is below that, so it never exceeds the truth and the cut is safe. It is only weaker than it could be: `3 · unvisited` would be safe and sharper.

</details>

**3. Find the flaw.** A student prunes a maximisation with `if (size + candidates >= best) return;`. The programme gives wrong answers. Why?

<details class="answer">
<summary>Show answer</summary>

The comparison points the wrong way. Branches that can still beat the best have `size + candidates > best`, and those must continue. The test with `>=` stops exactly the promising branches. The right cut is `size + candidates <= best`.

</details>

**4. Predict.** For the sum problem with `M = 5`, `k = 2`, `S = 20`, how many calls are made?

<details class="answer">
<summary>Show answer</summary>

One. At the first call the largest sum of two numbers from 1..5 is `5 + 4 = 9`. The need of 20 is above it, so the function returns 0 at once.

</details>

**5. Design.** You want the number of ways to write `S` as a sum of exactly `k` distinct numbers from `1..30`, for `10^5` different values of `S`. Which tool do you use?

<details class="answer">
<summary>Show answer</summary>

The table of ways: build it once in `O(M · k · S_max)` steps, then each query is a lookup. A search for each query would be far too slow. The table is the contest version of E2.

</details>

**6. Spot the bug.** A programme reads 50 test cases, each a minimisation with a bound against a global `best`. Case 2 prints the answer of case 1. Why?

<details class="answer">
<summary>Show answer</summary>

`best` was not reset. Case 2 starts with the answer of case 1 as the bound. If case 2's true optimum is larger, every branch is cut and the programme leaves the old answer. Set `best` to infinity at the start of every case.

</details>

### Variants and extensions

- **Cut by symmetry.** If the board has a mirror symmetry, search only half of the first moves and double the count. The source of a classic speed-up for counting paths.
- **Stronger bounds.** A sharper estimate for a clique is a colouring of the candidates: if they can be coloured with `c` colours, at most `c` of them can be in one group. This is stronger than the plain count of candidates.
- **Good first answers.** Run a greedy heuristic first, store its cost in `best`, then start the exact search. The search then cuts from the first call.
- **Limits on time.** Some problems accept the best answer found within a node limit. Branch and bound can be stopped at any time and still has a valid (if not optimal) answer.
- **Memoisation.** If the same state can be reached by different paths, a table of results replaces the search with a dynamic programme. See [[DP-01]].

### What to practise next

- Continue with [[SRC-07.02]]: the order in which choices are tried changes how early the cuts happen.
- Add a call counter to a search you have already written and measure what each cut removes, as the tables here do.
- Try the clique search with the people numbered in a different order and compare the counts.

### Quick recap

- A cut is feasibility (cannot finish), bound (cannot beat the best) or symmetry (already seen).
- The bound must be optimistic: never above the truth for a minimisation, never below for a maximisation.
- Cut early and find a good answer early.
- For minimisation, cut when the lower bound is at least the best value already found. For maximisation, cut when the upper bound is at most the best value. Keep ties if they can change the required count or the tie-break.
- Cache a count only if the state determines every remaining choice. The same current total can leave different choices when different numbers have already been used.
