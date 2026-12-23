---
id: REF-13.001
title: "Looking for a Challenge? The 27 tasks in our scan"
level: L6
book: LFC1
pages: [1, 1]
---

This book gathers favourite tasks of people from the University of Warsaw, most from the Polish Olympiad and from Algorithmic Engagements. Our copy is a **scan of the second half**: it starts on printed page 214. The first half is missing, so we list only what we can read. The page numbers below are the printed ones.

> [!picture] A shelf after a flood
> Half the books survived, and the list on the door names all of them.
>
> | The shelf | This scan |
> |---|---|
> | The books still there | The 27 tasks from page 216 on |
> | The list on the door | The task index near the end of the book |
> | Titles without a book | Tasks before page 214, such as Termites or Monkeys |

### Tasks with solutions

**Hashing, last page only (p. 209).** Find two different words with the same hash value. The scan shows only the end of the solution. Topics: [[PRB-03.04]] · [[GR-07.07]]

<details class="spoiler">
<summary>Idea for Hashing, last page only</summary>

Follow a rule "word gives hash gives next word". After about `√n` steps a value repeats (birthday paradox). Two pointers at different speeds find the start of the cycle without storing anything. The two words just before that point collide.

</details>

**Afternoon Tea (p. 216).** The same task as in the 2011 contest. Topics: [[ALG-02.01]]

<details class="spoiler">
<summary>Idea for Afternoon Tea</summary>

See the entry H of 2011 in [[REF-13.002]].

</details>

**Kangaroos (p. 220).** Intervals stand in a row. For each question interval: what is the longest run of neighbours that all meet it? Topics: [[DS-11.04]] · [[DS-06.03]]

<details class="spoiler">
<summary>Idea for Kangaroos</summary>

Sort all end points and give them new numbers `1 … 2n`. Then a question `(c, d)` is a point in the plane, and moving it by one step adds or removes one interval. That is Mo's order. A set of runs with their lengths gives the longest one.

</details>

**Sums (p. 235).** Which numbers are sums of elements of `A`, with repetition? Up to 5,000 elements, questions up to `10⁹`. Topics: [[GR-12.08]] · [[NT-01.02]]

<details class="spoiler">
<summary>Idea for Sums</summary>

Let `a` be the smallest element. If `x` is possible, so is `x + a`. So find for each remainder modulo `a` the smallest possible sum. That is a shortest path on `a ≤ 50,000` vertices. A question then needs one comparison.

</details>

**Superknight (p. 240).** A knight has a list of allowed moves. Can it reach every square of the infinite board? Topics: [[NT-04.01]] · [[GEO-03.06]]

<details class="spoiler">
<summary>Idea for Superknight</summary>

Two conditions. The moves must not all lie in one half-plane, or the knight can never return. And they must generate the whole grid: the gcd of all `2 × 2` determinants must be 1.

</details>

**Ice Skates (p. 251).** `k` pairs of each size. A person of size `r` can wear `r … r + d`. After each arrival or departure: is there a pair for everyone? Topics: [[GR-10.06]] · [[DS-10.01]]

<details class="spoiler">
<summary>Idea for Ice Skates</summary>

Hall's theorem, and only runs of neighbouring sizes need a test. For a run of length `L` the condition is: people `≤ k·(L + d)`. Move `k` per size to the left side: the largest sum of `(xᵣ − k)` over any run must be at most `k·d`. A segment tree with best sums answers this.

</details>

**Termites 2 (p. 256).** Tree edges come in a fixed order. In each round a player eats one end of the edge. Who cannot move loses. When does the game end? Topics: [[TR-06.01]] · [[GAM-01.01]]

<details class="spoiler">
<summary>Idea for Termites 2</summary>

In each joined part at most one vertex stays uneaten. For each part and each player keep the set of vertices this player can force to stay. Joining two parts changes these sets in a simple way, and merging small into large makes it fast.

</details>

**Cave (p. 264).** A treasure is hidden in a vertex of a tree. A question names a vertex, and the answer says "here" or which way to go. How many questions in the worst case? Topics: [[TR-08.01]] · [[GRD-03.03]]

<details class="spoiler">
<summary>Idea for Cave</summary>

Give each vertex a level so that between two vertices of equal level there is always one of a higher level. The highest level, counted from 0, is the answer. Go from the leaves up and give each vertex the smallest level that is allowed. A bit mask stores the levels still visible from below. Halving (centroids) shows that `log₂ n` levels are enough.

</details>

**Shuffle (p. 272).** A card shuffle done `l` times gives the permutation `b`. Find the single shuffle. Topics: [[ADH-10.08]] · [[NT-05.07]]

<details class="spoiler">
<summary>Idea for Shuffle</summary>

A cycle of length `c` falls into `gcd(c, l)` cycles of equal length when you repeat it `l` times. So go backwards: for each length collect the cycles and weave a suitable number of them into one. If the length shares no factor with `l`, one cycle can be undone alone.

</details>

**Game of Tokens (p. 277).** Players take tokens in turn. A player gets the cell `(i, j)` of a table when holding both tokens. Play as well as possible. Topics: [[GRD-01.02]] · [[GAM-01.05]]

<details class="spoiler">
<summary>Idea for Game of Tokens</summary>

Give token `i` the value (row sum + column sum). The doubled lead is the difference of these values. So always take the token with the largest value.

</details>

**Straight Lines (p. 281).** Two lines cut the plane in four. In one given part, find the grid point closest to the crossing. Coordinates up to `2·10⁹`. Topics: [[NT-08.05]] · [[NT-06.06]]

<details class="spoiler">
<summary>Idea for Straight Lines</summary>

The part can be a very thin wedge. Describe it with two grid vectors `u` and `v` that span the grid. Replace `u` by `u + k·v` (or the reverse) to narrow the view, as in the Euclidean algorithm. After a few steps the wedge looks wide, and a handful of candidates is enough.

</details>

**Guilds (p. 293).** Put offices of two guilds in towns, at most one per town. Each town must have, or be next to, an office of each guild. Topics: [[GR-02.06]] · [[GR-02.02]]

<details class="spoiler">
<summary>Idea for Guilds</summary>

A town without roads makes it impossible. Otherwise take a spanning tree of each part and colour it with two colours. Each town has a neighbour of the other colour.

</details>

**Reconstruction of Byteland (p. 302).** Give `n ≤ 100` towns different codes up to `10⁹`. Each pair has a common factor, but no factor is shared by more than half of the towns. Topics: [[ADH-08.02]] · [[NT-02.07]]

<details class="spoiler">
<summary>Idea for Reconstruction of Byteland</summary>

Split the towns into five groups. Each of the 10 pairs of groups gets its own prime from the first ten. A town multiplies the four primes of its group with one private prime. The largest code is at most `29⁴ · 601 = 425,075,881`. For `n = 7` two groups of two make four towns, which is more than half, so use another split there.

</details>

**Army Training (p. 307).** Up to 1,000 points. For each polygon on these points: how many points lie inside? Topics: [[GEO-01.05]] · [[GEO-03.06]]

<details class="spoiler">
<summary>Idea for Army Training</summary>

Prepare an answer for each pair of points: how many points lie under this segment. Sorting by angle round every point gives all of them in `O(n² log n)`. A polygon is then a sum with signs over its edges, like the area formula.

</details>

**Riddle (p. 315).** Choose exactly one capital in each county, so that each road has a capital at one end. Topics: [[GR-11.04]]

<details class="spoiler">
<summary>Idea for Riddle</summary>

This is 2-SAT. The rule "at most one per county" would need too many pairs. Use helper variables "a capital is among the first `j` towns". Then each county needs only a number of rules in proportion to its size. A second capital never hurts the roads, so "at least one" comes for free.

</details>

**Fuel (p. 323).** Walk `m` edges in a tree. How many different vertices can you see at most? Topics: [[TR-02.01]]

<details class="spoiler">
<summary>Idea for Fuel</summary>

With the diameter `d`: if `m ≤ d`, the answer is `m + 1`. Otherwise walk along the diameter once and make side trips. Each new vertex costs two steps: `min(n, ⌊(m + d + 2)/2⌋)`. For the book's example with `n = 7`, `m = 6`, `d = 3` this is 5 ✓.

</details>

**Ploughing (p. 330).** Remove border rows or columns of a rectangle one at a time. The sum of the removed strip must not exceed `k`. Fewest strips? Topics: [[DS-05.01]] · [[SRC-02.02]]

<details class="spoiler">
<summary>Idea for Ploughing</summary>

In the end all rows or all columns are gone. Say all `m` columns are. Fix how many rows may go from the top (`a`) and from the bottom (`b`). Then be greedy: remove whatever is allowed. As `a` grows, the needed `b` does not grow, so two pointers replace the double loop.

</details>

**Canoes (p. 338).** Two people per boat at most, with a weight limit. Fewest boats? Topics: [[GRD-01.04]] · [[SRC-02.01]]

<details class="spoiler">
<summary>Idea for Canoes</summary>

Sort. The heaviest person takes the lightest along if the two fit, otherwise goes alone.

</details>

**Painter's Studio (p. 342).** A pattern of holes of size `2ⁿ`: three quarters repeat, one is empty. Two copies lie shifted by `(x, y)`. How many holes meet? `n` goes to 100. Topics: [[DP-02.06]] · [[ALG-02.01]]

<details class="spoiler">
<summary>Idea for Painter's Studio</summary>

Look at the leading binary digit of the shift. The problem of size `n` splits into problems of size `n − 1` with a few possible shifts only. Remember the results and use big numbers.

</details>

**Triangles (p. 352).** Do every three of the given segments form a triangle? Topics: [[GRD-01.01]]

<details class="spoiler">
<summary>Idea for Triangles</summary>

Only the two shortest and the longest matter: `s₁ + s₂ > s_max`. The lengths are fractions, so multiply out instead of dividing.

</details>

**Triangles 2 (p. 353).** Do some three of the segments form a triangle? Lengths up to `10⁹`. Topics: [[GRD-01.01]] · [[MTH-04.03]]

<details class="spoiler">
<summary>Idea for Triangles 2</summary>

Sort and test neighbours. Or stop early: without a triangle each number is at least the sum of the two before, so the list grows like the Fibonacci numbers. Among 45 lengths up to `10⁹` there is always a triangle, because the 45th Fibonacci number is `1,134,903,170`.

</details>

**Circular Game (p. 360).** White and black pieces on a ring move into free cells without jumping. Who cannot move loses. Topics: [[GAM-02.03]] · [[GAM-01.04]]

<details class="spoiler">
<summary>Idea for Circular Game</summary>

Two neighbours of different colour with a gap are a Nim heap. A player with three pieces in a row of their own and a free cell among them can always move, and never loses. Count such strong groups first, then the ones that can be made in one move. Only if there are none does the XOR of the gaps decide. Single pieces need cases of their own.

</details>

**Byteland (p. 368).** For each road: is it in some cheapest network? Topics: [[GR-05.05]]

<details class="spoiler">
<summary>Idea for Byteland</summary>

Kruskal, one price at a time. Before joining the roads of one price, test each of them: it can be used exactly when its ends are not joined yet.

</details>

**Cakes (p. 374).** For each triangle in a graph add the largest of its three numbers. Topics: [[DS-16.05]]

<details class="spoiler">
<summary>Idea for Cakes</summary>

Direct each edge from the vertex with fewer neighbours to the one with more. Each vertex then has at most about `√(2m)` outgoing edges, and all triangles are found in `O(m·√m)`.

</details>

**Building Blocks (p. 379).** Make `k` neighbouring columns equally high with as few block moves as possible. Topics: [[SRC-08.04]] · [[DS-04.01]]

<details class="spoiler">
<summary>Idea for Building Blocks</summary>

The best height is the median of the window. Slide the window with two ordered sets, one for the lower and one for the upper half, and keep the sum of each.

</details>

**Matching (p. 387).** Find all places in a sequence that have the same order pattern as a given permutation. Topics: [[STR-02.03]]

<details class="spoiler">
<summary>Idea for Matching</summary>

KMP, with a new meaning of "equal". A new number fits if it lies between the right two earlier ones. For each position of the pattern store where the next smaller and the next larger earlier element sit. Then one test takes `O(1)`.

</details>

**Party (p. 395).** A graph contains a group of `2n/3` people who all know each other. Find such a group of `n/3`. Topics: [[GR-10.01]] · [[ADH-08.02]]

<details class="spoiler">
<summary>Idea for Party</summary>

Look for two people who do not know each other, and send both away. At least one of them is outside the big group. So this happens at most `n/3` times, and at least `n/3` people stay. Among them everybody knows everybody.

</details>

**Dice (p. 403).** Probability that `n` dice sum to `k`, in whole percent, rounded down. Topics: [[ALG-01.05]] · [[PRB-01.07]]

<details class="spoiler">
<summary>Idea for Dice</summary>

For many dice each single sum is unlikely: the largest probability falls like `0.23/√n`. The book finds by program that from `n = 546` on it is below 1 percent. So print 0 there and use a table for smaller `n`.

</details>

**Two Parties (p. 409).** Split the people into two parties so that as many as possible have an even number of friends at their own party. Topics: [[ALG-06.02]] · [[ALG-03.09]]

<details class="spoiler">
<summary>Idea for Two Parties</summary>

Everybody can be satisfied. Write one equation modulo 2 per person. The system always has a solution, and elimination with bit rows finds it.

</details>

**Guesswork (p. 416).** Nine random numbers come one at a time. Say at once which rank each will have in the end. Win as often as you can. Topics: [[PRB-01.07]] · [[PRB-01.03]]

<details class="spoiler">
<summary>Idea for Guesswork</summary>

A first guess "rank `i`" splits the rest into two independent smaller games. So compute the best chance for games of size 0, 1, 2, … and for each size the limits at which the best guess changes from `i` to `i + 1`. Choosing the most likely rank is good, but not best: the chance to win the rest counts as well.

</details>

> [!watch] Looking for the first tasks
> Titles such as Termites, Rooks or Leonardo Numbers stand in the task index, but their pages are not in our scan. No entry here pretends to know them.
