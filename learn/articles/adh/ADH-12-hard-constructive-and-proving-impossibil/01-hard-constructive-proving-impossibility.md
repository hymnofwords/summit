---
id: ADH-12.01
title: "Hard constructive, proving impossibility"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["prove impossibility", "invariant", "colouring argument", "necessary and sufficient condition", "constructive with proof", "output -1 if impossible"]
---

> [!story] The contractor and the courtyard
> A contractor is asked to pave a square courtyard with rectangular slabs, each covering two tiles. Two drain covers occupy two tiles. On Monday the job is easy. On Tuesday the covers are moved to opposite corners, and the contractor spends the whole day rearranging slabs and always ends with two separate gaps.
>
> Trying harder will never work, and the contractor needs a reason, not another attempt. Paint the courtyard like a chessboard. Every slab covers one dark and one light tile. Opposite corners have the same colour, so the free tiles are unbalanced. That single sentence closes the question for every one of the millions of possible layouts.

A **hard constructive problem** asks for two things that pull in opposite directions: when an answer is impossible, a **proof** that no method can exist, and when it is possible, a **method** that always builds one. At the top level neither half is given to you. You must guess the exact boundary and then defend it from both sides.

### The picture: two walls that must meet

> [!picture] Squeezing the answer
> One wall says which inputs can never be solved. The other says which inputs you know how to solve. You are done only when no input lies between them.
>
> | On the courtyard | In the mathematics |
> |---|---|
> | slab | a legal move or piece |
> | paint colours | a labelling of the board |
> | balance of colours | an invariant |
> | a laying method | a construction |
> | covers that block it | the obstruction |
> | no gap between the two | necessary and sufficient |

![The condition sits between all solvable inputs and the construction](img/sandwich.svg)

### The idea in plain words

First look for something that cannot change. Whatever survives every move splits the states into classes, and you can never leave your class. Then show that within a class you can always reach the goal, by a method that reduces the problem a little at each step. If your method gets stuck on some input that the invariant allows, either the method is weak or there is a second invariant you have not seen.

### A tiny example by hand

Take a 4 by 4 board and remove two tiles. Colour tile (r, c) dark when r + c is even.

> [!pause] Before the table: predict
> Which of these three pairs of holes can be paved: the two tiles (0,0) and (0,1), the two corners (0,0) and (3,3), or (1,0) with (2,2)?

{{trace: ADH-12/domino.trace.md}}

The second pair has two dark holes, leaving 6 dark and 8 light tiles. No layout exists. The other two pairs are balanced, and the next section shows why balance is enough here.

### The precise version

**Board theorem.** Let n and m be at least 2 and remove two different tiles from an n by m board. The rest can be covered by dominoes exactly when n times m is even and the two removed tiles have different colours.

{{code: ADH-12/domino.teach.cpp region=solve}}

**Necessity** is counting. A domino covers two tiles, so the number left must be even, and it covers one of each colour, so the colour counts left must be equal.

**Sufficiency** is Gomory's idea. When one side is even there is a closed loop that visits every tile once, moving between neighbours. Colours alternate along the loop. Cut the loop at the two holes. It falls into two paths. Because the holes have different colours, each path has an even number of tiles, and a path of even length is paved by taking its tiles two at a time.

![A loop through all tiles, cut at one dark and one light hole](img/domino.svg)

### Why it works

**In one breath.** The colouring forbids everything unbalanced, and the loop constructs everything balanced, so nothing is left undecided.

**In more detail.** Along the loop, positions 0, 1, 2 and so on alternate in colour. Two holes of different colours sit at positions of different parity, so their distance along the loop is odd. The tiles strictly between them therefore number one less than an odd number, which is even. The other arc has total minus 2 minus that even number, also even. Each arc is a chain of neighbours, so consecutive pairs are dominoes.

**Check on the tiny example.** Holes (1,0) and (2,2) are light and dark. In the loop drawn above, cutting there leaves two arcs of even length, so seven dominoes fit.

> [!pause] Would the proof survive a third and fourth hole?
> Suppose two dark and two light tiles are removed. Is balance still enough?

<details class="answer">
<summary>Then check</summary>

No. Removing (0,1) and (1,0) isolates the dark corner (0,0), which then has no neighbour, even though the colours balance. The loop argument needs the holes to alternate in colour along the loop, and with four holes they might not. Balance is necessary for any number of holes and sufficient only for two.

</details>

Rules to remember:

1. **Search for the obstruction before the construction.** It tells you what the construction is allowed to assume.
2. **A condition is finished only when both directions are proved.**
3. **When the construction stalls on a legal input, suspect a second invariant.**
4. **Confirm the boundary by exhaustive search on small sizes.**

### Where invariants come from

Five sources cover most contest problems.

**Totals and remainders.** If every move adds 2 to a sum, the sum's parity is fixed. If it adds 3, the remainder mod 3 is fixed.

**Weighted sums.** Choose a weight for each position so that every move adds zero to the weighted total. When a move adds 1 to two neighbours, the weights 1, -1, 1, -1 do it.

**Colourings.** A colouring is a weighted sum on a grid. Two colours handle dominoes. Three colours along diagonals handle straight pieces of length 3. Four colours or row stripes handle L-shaped pieces.

**Permutation parity.** Every swap flips it. A cycle of odd length is an even permutation, so rotations of three elements can never turn an even arrangement into an odd one.

**Monotone quantities.** Something that only goes down cannot return, which proves that a process terminates or that a state is never revisited.

### Example problem E1: heaps, an invariant and a formula together

> **Problem.** You may choose two neighbouring heaps and add one stone to each. Make all heaps equal with the fewest operations, or report -1.
>
> Limits: n between 2 and 200000 in a real setting; the tests use n up to 5.
>
> Example: heaps 4 0 0 4 need 4 operations.

**Plan.** Let T be the final height and x(i) the number of times pair i is used. The first heap forces x(1) = T - a(1). The second forces x(2) = T - a(2) - x(1), and so on. Every x is therefore either a constant or T plus a constant, and the last heap gives one equation.

For an even number of heaps that equation does not contain T at all. It reads as a plain statement about the input: the alternating sum must be zero. This is the invariant, found by solving rather than by inspiration. For an odd number of heaps the equation fixes T.

{{trace: ADH-12/stones.trace.md}}

{{code: ADH-12/stones.teach.cpp region=solve}}

**Why the answer is minimal.** With T fixed, every x is forced, so there is no choice to optimise. With T free, the total grows with T, so the smallest T that keeps every x non-negative is best.

### Example problem E2: permutations with a given number of inversions

> **Problem.** Print the lexicographically smallest permutation of 1 to n with exactly k inversions, or -1.
>
> Limits: n up to 7 in the tests.
>
> Example: n = 5, k = 4 gives 1 3 5 4 2.

**Plan.** The obstruction is immediate: there are only n(n-1)/2 pairs, so larger k is impossible. The construction shows that every smaller k is reachable. To stay lexicographically small, keep a long increasing prefix and spend all k inversions in the shortest possible tail. A tail of length r holds at most r(r-1)/2.

{{trace: ADH-12/permk.trace.md}}

{{code: ADH-12/permk.teach.cpp region=solve}}

**Why it is smallest.** The prefix is forced to be 1 to n - r: any larger value placed earlier would push the answer up, and a shorter tail cannot hold k. Inside the tail, the first element must create at least k minus the capacity of the remaining r - 1 elements. Taking exactly that many smaller values gives the smallest legal first element, and the rest must then be fully reversed.

### Example problem E3: score lists, a condition on every prefix

A round robin has one game between each pair and no draws. When can the list of win counts occur? The total must equal the number of games. That alone is not enough, because any group of k players has already played k(k-1)/2 games among themselves and must own at least that many wins. Sorting the list, it is enough to test the k weakest for every k.

{{trace: ADH-12/landau.trace.md}}

{{code: ADH-12/landau.teach.cpp region=solve}}

Sufficiency is an exchange argument. Start from the tournament where stronger numbers always beat weaker ones, whose list is 0, 1, 2 and so on. If the target differs, some player needs more wins and a later one needs fewer. Reversing one or two games moves a single win between them while keeping everything else. Each step reduces the total difference, so the process ends at the target. The prefix condition is exactly what guarantees that such a pair exists.

This shape, a family of counting inequalities that turns out to be sufficient, appears again in degree sequences of graphs, in Hall's theorem for matchings and in cut conditions for flows.

### Sliding tiles: two parities that move together

An n by m tray holds numbered tiles and one hole. A move slides a neighbour into the hole. Count the hole as the largest tile. Each move is one swap, so the parity of the permutation flips. The hole moves one step, so the parity of its distance to the bottom right corner flips too. Their agreement is therefore invariant, and in the goal both are even.

{{trace: ADH-12/slide.trace.md}}

{{code: ADH-12/slide.teach.cpp region=solve}}

The converse, that agreeing parities are always solvable when both sides are at least 2, is proved by placing tiles one at a time and showing that the last 2 by 3 block can realise every even rearrangement. In a contest you would trust it only after a breadth-first search on small trays agrees, which is exactly what the stress test here does.

### Splitting numbers: the construction that explains the condition

> **Problem.** Split 1 to n into two groups with equal totals. Print the size of the smallest group that works, or -1.
>
> Limits: n up to 18 in the tests.
>
> Example: n = 7 gives 3.

The obstruction is parity: the total n(n+1)/2 must be even. For sufficiency, note that among groups of exactly k numbers the reachable totals form an unbroken range, from the k smallest to the k largest: raising one chosen number by one raises the total by one, and you can always do that until the group is the top k. So the smallest k whose top k numbers reach half is achievable.

{{trace: ADH-12/split.trace.md}}

{{code: ADH-12/split.teach.cpp region=solve}}

Notice the structure of that proof: **a connectedness argument**. If you can move between the smallest and largest configuration in steps of one, every value between them exists. It settles many existence questions without building the object explicitly.

### A working method under contest pressure

**Step 1: get data.** Write an exhaustive search for tiny inputs and print which are solvable. Ten minutes here often reveals the rule by eye.

**Step 2: name the failures.** Group the impossible inputs. If they are all the ones with an odd total, you have a parity. If they are all the ones where one element exceeds the sum of the others, you have an inequality. If there is a short list of small exceptions, expect to hard-code them.

**Step 3: prove necessity in one sentence.** If you cannot, the rule is probably a coincidence of small sizes.

**Step 4: build by reduction.** Find an operation that turns an instance of size n into a smaller instance that still satisfies the condition. The second clause is where most attempts fail. Removing the largest element, peeling the outer row of a grid or deleting a leaf of a tree are the usual candidates.

**Step 5: separate the bases.** The reduction needs a floor. Small sizes often behave differently and are best solved by the search from step 1.

**Step 6: verify the output.** A tester that checks the constructed object is short. Run it on every input up to a few hundred.

> [!pause] Which step is being skipped?
> A solution prints -1 when k is odd, because every example with odd k had no answer. It passes the samples. What is missing?

<details class="answer">
<summary>Then check</summary>

Step 3. There is no argument that odd k forbids an answer, only a pattern in a few samples. A necessary condition must be proved or at least confirmed exhaustively well past the sample sizes.

</details>

### Minimisation is impossibility in disguise

Asking for the fewest moves is again two claims. The upper bound is a method using that many moves. The lower bound says that no method uses fewer, which is an impossibility statement and is proved with the same tools. Find a number that measures distance from the goal and bound how much one move can improve it. For sorting by adjacent swaps the number of inversions drops by at most one per swap, and bubble sort achieves exactly that rate, so the two meet. For swaps of any two elements the count of cycles rises by at most one, giving n minus the number of cycles. If your greedy and your bound differ on some small input, one of them is wrong, and the exhaustive search will tell you which.

### A worked induction: pairing the odd vertices

Here is a second construction pattern, on graphs, with no board in sight. Claim: in a connected graph you can choose a set of edges so that exactly a given set of vertices ends up with odd degree in the chosen set, provided that set has even size.

**Necessity.** Every chosen edge adds one to the degree of two vertices, so the sum of chosen degrees is even. An even sum can contain only an even number of odd terms. A wanted set of odd size is therefore impossible, whatever the graph looks like.

**Construction.** Keep any spanning tree and ignore the other edges. Root it and process vertices from the leaves upward. When you reach a vertex, all edges to its children are already decided, so its parity so far is known. If it disagrees with what is wanted, take the edge to its parent, otherwise leave that edge out. Every vertex below the root is now correct by choice. The root is correct automatically: the total number of odd vertices in any edge set is even, the wanted number is even, and all the others already match.

That last sentence is worth studying. The construction has one degree of freedom fewer than the number of requirements, and the invariant that proved necessity is exactly what satisfies the leftover requirement. When a greedy construction leaves one final element you cannot control, look at whether the necessary condition forces it to be right.

The same leaf-to-root idea switches lamps with edge toggles, balances loads by sending flow along tree edges and assigns signs so that each vertex reaches a target remainder. In each case the statement often mentions a general connected graph, and the first move is to discard everything except a tree.

### What it costs

The finished programs are cheap. The work is in the reasoning.

| Problem | Time | Note |
|:---|:---|:---|
| board with two holes | constant | the construction, if printed, is linear |
| heaps | linear | 64-bit totals |
| inversions | linear in n | k needs 64 bits |
| score list | n log n | sorting |
| sliding tray | linear in cells | cycle sorting |
| splitting | linear, or logarithmic | binary search on k |

**Contest version.** The snippets are already minimal; here is the heaps solution as you would paste it.

{{code: ADH-12/stones.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The courtyard is unusually kind
> One invariant and one construction met exactly. Harder problems are less tidy.
>
> | The picture says | What to remember |
> |---|---|
> | one colouring decides | several invariants may be needed |
> | balance is enough | only for two holes |
> | answers are yes or no | minimising moves needs a matching lower bound |
> | the board is large enough | strips and tiny boards are exceptions |
> | a proof exists nearby | some conditions, such as general tiling with holes, need a matching algorithm |

When holes are arbitrary, stop looking for a formula. Coverage by dominoes is bipartite matching between dark and light tiles, and Hall's theorem says precisely when it succeeds.

### Mistakes and misconceptions

> [!watch] Stopping at the necessary condition
> The smallest failure is the score list 0, 0, 3, 3: the total is right and the list is impossible. Prove both directions or test exhaustively.

> [!watch] Proving impossibility from failed attempts
> Trying a few tilings and failing is not a proof. Name a quantity that every legal move preserves and that differs between start and goal.

> [!watch] Forgetting the degenerate sizes
> On a 1 by 4 strip, removing squares 2 and 3 leaves dark and light in balance yet the two survivors are not adjacent. The domino theorem needs both sides at least 2.

> [!watch] Counting the hole as an ordinary tile in one place only
> On the 2 by 2 tray the board 0 1 3 2 flips the verdict if the hole is left out of the permutation but its distance is still added.

> [!watch] Using a parity when the value itself is invariant
> For two heaps 1 and 2 the difference never changes. Checking only that the difference is even would accept 1 and 3.

> [!watch] Printing the construction without a test
> The list should have exactly 7 inversions and has 6, because the last part is one element too short. Nothing in the program notices it. Count them with a double loop for all small cases, or test with an `assert`.

> [!watch] Overflow in the obstruction test
> With n of 200000 the value n(n-1)/2 does not fit in 32 bits, so a valid k is reported impossible.

> [!watch] Assuming the minimum is unique in the shape you expect
> For heaps 0 0 the answer is zero operations. A loop that always raises the target by one prints a positive count.

### Check yourself

**1. Predict.** A 5 by 5 board has one dark square removed, dark being the colour of the corners. Can dominoes cover the rest?

<details class="answer">
<summary>Count colours</summary>

There are 13 dark and 12 light squares, so removing a dark one leaves 12 and 12. Counting allows it, and it can be done: cut the remaining board into rectangles with an even side.

</details>

**2. True or false.** If an invariant matches between start and goal, the goal is reachable.

<details class="answer">
<summary>One direction</summary>

False. A matching invariant only fails to forbid. You still need a construction or a proof of sufficiency.

</details>

**3. Find the bug.** A solution answers YES for score lists exactly when the total equals the number of games.

<details class="answer">
<summary>Small case</summary>

The list 0, 0, 3, 3 has the right total of 6, but the two weakest players played each other, so one of them has a win.

</details>

**4. What changes if....** Heaps may have 1 added to three neighbours at once. What would you look for?

<details class="answer">
<summary>Weights</summary>

Weights that sum to zero on every window of three, for example 1, -1, 0 repeated. Each such weighted sum is invariant, so there are now two conditions.

</details>

**5. Compute by hand.** What is the smallest permutation of 1 to 4 with 3 inversions?

<details class="answer">
<summary>Tail of 3</summary>

A reversed tail of length 3 holds exactly 3 inversions, so the answer is 1, 4, 3, 2.

</details>

**6. Explain it back.** Why does a legal slide keep the two parities equal to each other?

<details class="answer">
<summary>One move</summary>

A move is one swap with the hole, so the permutation parity flips. The hole moves one cell, so its distance to the target corner changes by one and flips parity too.

</details>

**7. Cost.** The limit is n up to 10^9 for splitting 1 to n. Is the greedy loop fast enough?

<details class="answer">
<summary>How many terms</summary>

It takes about 0.3 n terms, which is 3 * 10^8 simple steps. Binary search on k with the closed formula for the top k numbers makes it logarithmic.

</details>

**8. Design.** You suspect a condition but cannot prove sufficiency in the contest. What is the cheapest check?

<details class="answer">
<summary>Computer</summary>

Write a search over all states for small sizes and compare its verdict with your condition on every input. One disagreement is a counterexample to study.

</details>

### Change one thing

Replace dominoes by straight pieces covering 3 tiles on an 8 by 8 board with one tile removed. Predict which holes can work. Colour by (r + c) mod 3: each piece covers one tile of each colour, and the counts on the full board are unequal, so the hole must be of the surplus colour. Repeating with (r - c) mod 3 cuts the candidates down to four symmetric tiles, each of which can in fact be tiled around.

### Variants and extensions

When you meet a new variant, restate it as the two claims before touching the keyboard: which inputs you believe are hopeless and the quantity that proves it, then the step by which every other input becomes a smaller one. If either sentence will not come, the small-case search is the next thing to write, not the solution.

- **Lower bounds for minimisation.** A potential that each move lowers by at most 2 proves that at least half the initial potential moves are needed; match it with a greedy.
- **Games.** An invariant held by the second player, such as symmetry, is a winning strategy.
- **Graph conditions.** Degree sequences, Euler circuits and bipartiteness all come as exact conditions with constructions.
- **Probabilistic existence.** Showing that a random object works with positive chance proves existence without exhibiting one.

### What to practise next

- For each problem you solve, write the necessary condition and the construction as two separate paragraphs.
- Break your own condition with an exhaustive search before trusting it.
- Revisit the sliding puzzle and prove the converse for the 2 by 3 tray by listing its states.

### Quick recap

- Find what cannot change.
- Build whenever it permits.
- Close the gap from both sides.
- Small cases are evidence, proofs are the answer.
