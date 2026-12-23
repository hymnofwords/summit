---
id: REF-13.002
title: "Looking for a Challenge? 2: all 44 tasks with their ideas"
level: L4
book: LFC2
pages: [1, 10]
---

This book collects the tasks of four Polish student team contests, 2011 to 2014. Each year has eleven tasks, lettered A to K. Below you find every one: what it asks, which Learn topics it needs, and the idea behind a fold.

In our copy only the 2011 tasks come with a printed solution. For 2012 to 2014 the book says "Translation in progress". The ideas for those years are ours. We checked the surprising ones against a slow program on small inputs, and we say so where it applies. The ideas for Demonstrations, Speed Cameras, Genetic Engineering, The Cave and The Captain passed such a check too. For Formula One the rule comes from a full search on small cases: it never failed there, but we give a reason and not a complete proof.

The letter F after a name is the book's difficulty: F is easy, FFFF is very hard.

> [!picture] A climbing wall with marked routes
> Each task is a route. The number of Fs is the grade on the sign.
>
> | On the wall | In this list |
> |---|---|
> | You read the grade before you start | The number of Fs |
> | You try the route before you ask | You think for 30 minutes before you open the fold |
> | A friend calls out only the next hold | You read only the first sentence of the idea |
> | You climb the route again next week | You code the task again without help |

### How to work with this list

1. Pick a year and read all eleven tasks, as a team would. Sort them by how hard they look **to you**. Then compare with the Fs. Judging difficulty is a skill of its own.
2. Work on one task for 30 minutes with paper. Use the ladder from [[ADH-01.07]] when stuck.
3. Open the fold, read one sentence, close it, and go on.
4. Write the code and compare it with a slow version on small inputs ([[SRC-01.07]]).

### 2011

**A Arithmetic Rectangle (FFF).** In a grid of numbers, find the largest rectangle in which every row and every column is an arithmetic sequence. Topics: [[DS-12.02]] · [[DS-03.05]]

<details class="spoiler">
<summary>Idea for A Arithmetic Rectangle</summary>

Three neighbours in a row fit when `a − 2b + c = 0`. Mark each cell that fits with its two left neighbours, and do the same for columns. Now the question is about a rectangle full of marks, which the histogram method finds in `O(n·m)`. Rectangles with a side of length 1 or 2 need their own care, because three cells in a line do not exist there.

</details>

**B Bytean Road Race (FFFF).** Streets on a grid lead only right or down. Answer many questions: can a runner get from crossing `p` to crossing `q`? Topics: [[TR-03.01]] · [[GEO-01.02]]

<details class="spoiler">
<summary>Idea for B Bytean Road Race</summary>

From `p` follow the path that turns left whenever it can, and the path that turns right whenever it can. They are the two borders of everything reachable. The target is reachable exactly when it lies between them (or on them) at its height. Each vertex has one "leftmost next" vertex, so the left paths form a tree, and binary lifting jumps to the right height in `O(log n)`.

</details>

**C Will It Stop? (F).** A loop halves `n` when it is even and sets `n = 3n + 3` when it is odd, until `n ≤ 1`. For which start does it stop? Topics: [[ADH-04.03]] · [[MTH-02.07]]

<details class="spoiler">
<summary>Idea for C Will It Stop?</summary>

Only powers of two stop. After one odd step the number is a multiple of 3. Halving keeps the factor 3, and `3n + 3` keeps it too, so `n` can never become 1. Test with `(n & (n − 1)) == 0`.

</details>

**D Ants (FFFF).** Two ants walk round a huge tree from opposite sides with different speeds up and down. They turn when they meet. When do they meet for the second time? The tree does not fit in memory. Topics: [[CPX-01.05]] · [[DS-03.04]]

<details class="spoiler">
<summary>Idea for D Ants</summary>

Read the description once, as a stream of "up" and "down". While reading, simulate the left ant until the first meeting: its position fixes how far the right ant has to come. After the turn both walk home, and you go on reading to simulate the right ant. No tree is ever stored.

</details>

**E Gophers (FF).** Players stand on a line and each covers holes within distance `l`. After each move of one player, how many holes hear music? Topics: [[LNG-18.01]] · [[DS-04.04]]

<details class="spoiler">
<summary>Idea for E Gophers</summary>

Keep the players in an ordered set. All ranges have the same length, so inserting or removing one player only changes the gap between its left and right neighbour. Count the holes in that gap with two binary searches. Each move costs `O(log n)`.

</details>

**F Laundry (FF).** Person `i` needs `5dᵢ` pegs of one colour, or `2dᵢ` of one and `3dᵢ` of another. No colour serves two people. Use as few colours as possible. Topics: [[GRD-01.06]] · [[GRD-03.01]]

<details class="spoiler">
<summary>Idea for F Laundry</summary>

Serve the people with the most laundry first. If a colour with at least `5d` pegs exists, take the smallest such colour. Otherwise take the smallest that has `2d` and the smallest other that has `3d`. An exchange argument shows that swapping towards this choice never hurts.

</details>

**G Bits Generator (FFFF).** A generator has a state `z < m`, a fixed rule for the next state, and prints one bit per step. How many start states give the seen bits? Topics: [[GR-07.05]] · [[STR-02.03]] · [[TR-03.06]]

<details class="spoiler">
<summary>Idea for G Bits Generator</summary>

Each state has one next state: a functional graph with a bit on each vertex. You count the paths that spell the pattern. Doubling gives equal numbers to equal blocks of length `2^k`. A faster way runs the KMP automaton along the reversed trees, and goes round each cycle long enough.

</details>

**H Afternoon Tea (F).** A cup starts half tea, half milk. Each letter H or M means: drink half, refill with tea or milk. Of which did you drink more? Topics: [[ALG-02.01]] · [[LNG-19.10]]

<details class="spoiler">
<summary>Idea for H Afternoon Tea</summary>

Look at what **stays** in the cup. With a cup of size `2^(n+1)`, the refill of step `i` leaves exactly `2^i` behind. What you drank is what was poured minus what stayed. Compare exactly with powers of two instead of decimals. We compared the formula with a direct fraction simulation for all words up to length 10: no difference.

</details>

**I Intelligence Quotient (FFF).** Two groups; inside a group all know each other, between groups only listed pairs do. Choose a team where all know each other, with the largest total weight. Topics: [[GR-13.05]] · [[GR-10.03]]

<details class="spoiler">
<summary>Idea for I Intelligence Quotient</summary>

Turn it round: draw an edge for each pair that does **not** know each other. You want the heaviest set with no such edge. In a bipartite graph this is the total weight minus the lightest vertex cover, and that is a minimum cut.

</details>

**J Cave (FFF).** For which `k` can a tree be cut into connected parts of exactly `k` vertices? Topics: [[TR-01.04]] · [[NT-02.06]]

<details class="spoiler">
<summary>Idea for J Cave</summary>

`k` must divide `n`. Root the tree. A cut above `v` is right exactly when the size of the subtree of `v` is a multiple of `k`. So `k` works exactly when `n/k` vertices have such a size (the root counts). Count the sizes once, then add up over the multiples of each `k`.

</details>

**K Cross Spider (FF).** Do `n` points in space lie in one plane? Topics: [[GEO-03.08]] · [[LNG-01]]

<details class="spoiler">
<summary>Idea for K Cross Spider</summary>

Find a point that is not on the line through the first two. The cross product gives a normal vector. Every other point must have dot product 0 with it. If no such point exists, all lie on a line and the answer is yes. Check how large the products get before you choose the type.

</details>

### 2012

**A Vending Machine (FFF).** Buying snack `i` also drops one of each lower type that is still there. With `k` coins, which total value can you get? At most 40 types, 40 pieces each. Topics: [[DP-02.01]] · [[DP-02.06]]

<details class="spoiler">
<summary>Idea for A Vending Machine</summary>

Buy low types first. Then you get `min(lⱼ, purchases of type j or higher)` pieces of type `j`. Go from the highest type down with the state (purchases so far, money spent). More than 40 purchases never matter. We checked this against a full search on 1,500 random machines. A first version that bought the high types first failed that check.

</details>

**B Bus Trip (FFF).** Visit attractions in rising order of attractiveness. Earn 1 per kilometre (city distance) plus a bonus per attraction. Largest profit? Topics: [[GEO-01.06]] · [[DP-02.03]]

<details class="spoiler">
<summary>Idea for B Bus Trip</summary>

Sort by attractiveness. The city distance `|dx| + |dy|` is the largest of the four sums `±dx ± dy`. So keep four running maxima of `best ± x ± y`. Handle equal attractiveness as a block: first compute all, then add all to the maxima.

</details>

**C Sequence (FF).** Change as few numbers as possible so that every window of length `k` has an even sum. Topics: [[NT-01.01]] · [[DS-05.03]]

<details class="spoiler">
<summary>Idea for C Sequence</summary>

Neighbouring windows differ by `aᵢ` and `aᵢ₊ₖ`, so these have the same parity. There are `k` classes. Each class becomes all even or all odd. Take the cheaper option for each. If the number of odd classes comes out odd, switch the class where switching costs least.

</details>

**D DNA (FF).** For a given word over A, C, G, T find a word of the same length with the shortest longest common subsequence. Topics: [[DP-02.03]] · [[ADH-04.05]]

<details class="spoiler">
<summary>Idea for D DNA</summary>

Write only the letter that occurs least. The answer is its count `m`. It cannot be lower. Any word has a letter that fills at least a quarter of it, while `m` is at most a quarter, so at least `m` copies of that letter match. A search over all words up to length 6 agrees.

</details>

**E Evaluation of an Expression (FFFF).** Each variable occurs once in an expression with `+`, `·` and fixed powers. How many assignments modulo the prime `p` give 0? Topics: [[ADH-07.01]] · [[NT-07.03]] · [[ALG-04.06]]

<details class="spoiler">
<summary>Idea for E Evaluation of an Expression</summary>

Because no variable repeats, the two sides of each operation are independent. So compute, for each subexpression, how many assignments give each value `0 … p − 1`. A sum is a cyclic convolution. A product becomes a convolution as well, if you write non-zero values as powers of a primitive root and treat 0 on its own. A power only moves counts.

</details>

**F Formula One (FFFF).** Cars start in a row. Car `i` must overtake exactly `aᵢ` times. Is such a race possible? Topics: [[ADH-04.05]] · [[GRD-03.01]]

<details class="spoiler">
<summary>Idea for F Formula One</summary>

Ask one question per car: how often can car `i` find somebody in front of it? Three sources add up.

- The `i − 1` cars that start in front: once each.
- Those cars may come back past car `i`. That gives at most the sum of their own `a`.
- A car `j` behind must first reach car `i`. Some cars on the way are used up and cannot come back. Call their number `z`. Each costs car `j` one overtake, so only `aⱼ − z` are left for passing car `i`.

Walk through `j = i + 1, i + 2, …` with `z = 0`. If `aⱼ ≤ z`, car `j` never reaches car `i` with a move to spare. It becomes one more blocker: `z` grows by 1. Otherwise add `aⱼ − z`. The race is possible exactly when `aᵢ` is at most the total, for every car `i`.

Look at `(1, 0, 1)`. For car 1 nobody starts in front. Car 2 has 0, so `z = 1`. Car 3 has `1 ≤ 1`, so it is a blocker too. The total is 0, but car 1 needs 1: impossible.

Which cars need the walk? Only those with `aᵢ > (i − 1) + (sum of all a before i)`. After such a car the sum before the next one has more than doubled, so with values up to `10⁹` there are at most about 30 of them. The whole test takes about `30·n` steps.

We compared the rule with a search over all races: all rows of 3 cars with sum up to 40, of 4 cars up to 26, of 5 cars up to 18, of 8 cars up to 9. No difference in about 98,000 rows.

</details>

**G Save the Dinosaurs (FFFF).** A region is protected if it lies inside the hull of the soldiers. For each possible new soldier: how large is the area with this soldier added? Topics: [[GEO-02.01]] · [[GEO-03.02]] · [[DS-02.01]]

<details class="spoiler">
<summary>Idea for G Save the Dinosaurs</summary>

Build the hull once. A new point inside changes nothing. For an outside point find the two tangents by binary search. The hull corners between them disappear. Prefix sums of the cross products give the removed area in `O(1)`, so each question costs `O(log n)`.

</details>

**H Hydra (FF).** Killing head `i` costs `zᵢ`. Cutting it costs `uᵢ`, but a list of new heads grows. Cheapest way to win? Topics: [[GR-04.01]] · [[GR-12.01]]

<details class="spoiler">
<summary>Idea for H Hydra</summary>

`f(i) = min(zᵢ, uᵢ + sum of f over the new heads)`. There may be cycles, so plain recursion fails. Work like Dijkstra: the head with the smallest `zᵢ` is final. When all children of a head are final, its cut price is known and enters the queue.

</details>

**I Inversions (F).** Join `i` and `j` whenever they form an inversion. Print the connected components. Topics: [[DS-07.03]] · [[DS-02.01]]

<details class="spoiler">
<summary>Idea for I Inversions</summary>

The components are blocks of neighbouring positions. A block ends after position `i` exactly when the largest of the first `i` numbers is `i`. One pass is enough. No edge is ever built.

</details>

**J Do It Tomorrow (F).** Task `i` takes `dᵢ` days and must be done by day `tᵢ`. How long can you be idle at the start? Topics: [[GRD-02.02]]

<details class="spoiler">
<summary>Idea for J Do It Tomorrow</summary>

Sort by deadline and go backwards. With `s` as the start of the later tasks, the new start is `min(s, tᵢ) − dᵢ`. The final `s` is the answer.

</details>

**K Rabbits (FFF).** Beds in a circle. A shot at a bed removes its rabbits, and the rabbits next door jump one bed further away. At most `k` shots. Remove as many as possible. Topics: [[DP-01.08]] · [[DP-02.02]]

<details class="spoiler">
<summary>Idea for K Rabbits</summary>

Choose a set of beds to shoot. A bed is emptied if it is chosen, or if both its neighbours are chosen, because shots at `i, i + 2, i + 4, …` push the rabbits ahead. So the value depends only on the set. A table over position, shots and the last two choices takes `O(n·k)`. For the circle, try the choices for the first two beds. A full search on 150 random circles agrees.

</details>

### 2013

**A The Motorway (FFF).** Entries `x₁ < … < xₙ` are given. Place `n + 1` toll points at equal distance `l` so that one entry lies between each pair. Smallest and largest `l`? Topics: [[SRC-05.04]] · [[GR-12.07]]

<details class="spoiler">
<summary>Idea for A The Motorway</summary>

The condition is `b + (i − 1)·l ≤ xᵢ ≤ b + i·l`. Subtract two of them to remove `b`: for `i < j` you get `(j − i − 1)·l ≤ xⱼ − xᵢ ≤ (j − i + 1)·l`. The right side gives lower bounds for `l`, the left side upper bounds. For a fixed `l`, one pass with a running maximum tests each side, so binary search works.

</details>

**B Bytehattan (FFF).** Streets of a grid close one by one. After each closure: can you still get from one end to the other? The next closure depends on your answer. Topics: [[DS-06.01]] · [[GEO-04.05]]

<details class="spoiler">
<summary>Idea for B Bytehattan</summary>

Look at the blocks between the streets instead of the crossings. Closing a street joins the two blocks beside it. If they were already joined, the closed streets form a ring, and the ends are cut off. That is one DSU step per closure. The outside of the grid is one block too.

</details>

**C The Carpenter (FFFF).** Cut two triangles from a coloured board and glue them to the largest possible chessboard. Topics: [[DS-12.02]] · [[DP-01.07]] · [[SRC-05.01]]

<details class="spoiler">
<summary>Idea for C The Carpenter</summary>

Two triangles make a square only when the cut runs along a diagonal. So each piece is half a chessboard, and the cells on its long side are cut in half. All cells on a diagonal of a chessboard have the same colour. The two pieces fit exactly when that long-side colour is the same. Turning a piece changes nothing.

1. For each cell and each of the four directions, find the largest alternating triangle with its right angle in that cell. It is 1 plus the smaller value of the next cell along each short side. A neighbour with the wrong colour counts as 0.
2. Test a size `K`. Every triangle of size at least `K` with that right angle holds one of size exactly `K` there. Sort them by long-side colour.
3. Do two triangles of one colour lie apart? Two convex shapes without overlap can always be separated by a line along a side of one of them. Only four directions exist here: level, upright and the two diagonals. For each direction keep the smallest "far end" and the largest "near end" of all triangles. If the smallest far end is at most the largest near end, you have a pair.
4. If size `K` works, size `K − 1` works too: shorten each piece at one sharp corner. The colour of the long side stays. So binary search finds the best `K`.

One test costs `O(n·m)`, and the search needs about ten of them. A slow program that compares all pairs of triangles gave the same answer on 5,826 small boards.

</details>

**D Demonstrations (FF).** Cancel two of `n` time intervals so that the rest covers as little time as possible. Topics: [[SRC-10.02]] · [[DS-14.01]]

<details class="spoiler">
<summary>Idea for D Demonstrations</summary>

Sweep over time and keep the set of running intervals. Time covered by exactly one belongs to that interval alone. Time covered by exactly two belongs to that pair. The gain of a pair is `alone(i) + alone(j) + both(i, j)`. Only pairs with `both > 0` need a look, and the two largest `alone` values.

</details>

**E The Exam (F).** Order `1 … n` so that neighbours differ by at least `k`. Topics: [[ADH-03.05]]

<details class="spoiler">
<summary>Idea for E The Exam</summary>

Possible exactly when `k ≤ ⌊n/2⌋`, for `n ≥ 2`. With `m = ⌊n/2⌋` and even `n`, write `m, 2m, m − 1, 2m − 1, …, 1, m + 1`. For odd `n`: `m + 1, 1, m + 2, 2, …, 2m, m, 2m + 1`. The middle number has no partner further away than `m`, so more is impossible. Checked against all orders up to `n = 7`.

</details>

**F Speed Cameras (FF).** Put cameras on as many vertices of a tree as you can. No simple path may see more than `k`. Topics: [[TR-02.01]] · [[GR-06.01]]

<details class="spoiler">
<summary>Idea for F Speed Cameras</summary>

Peel the tree. Take all leaves, remove them, and repeat, `⌊k/2⌋` rounds in total. A path enters and leaves each layer at most once, so it sees at most two per round. If `k` is odd and something is left, take one more vertex.

</details>

**G Marbles (FFFF).** Split marbles with digits 0 to 9 into two hands of equal size. Can the products be equal? There are up to `10¹⁵` marbles of each digit. Topics: [[NT-02.07]] · [[NT-01.01]]

<details class="spoiler">
<summary>Idea for G Marbles</summary>

Two zeros: yes, one in each hand. One zero: no. Without zeros the counts of 5 and of 7 must be even. For the others the exponents of 2 and of 3 and the number of marbles must balance. Large counts add nothing new: replace each count above 6 by 5 or 6, whichever has the same parity, and then try everything. Two equal marbles more can always go one to each hand, so parity is all that matters for the rest.

Is 6 enough? Yes. A computer listed every balanced split that cannot be made smaller by giving pairs back, one to each hand. There are 37 of them, and none needs more than 6 marbles of one digit. And 4 is **not** enough: `6·6·6·6·6·6 = 1·8·8·9·9·9 = 46656` is a draw, but with only four sixes the rest cannot balance.

</details>

**H The Hero (FFF).** Travel by ship from island 1 to `n` as fast as possible. Islands are deadly during given time spans. Waiting is allowed. Topics: [[GR-12.05]] · [[GR-14.01]]

<details class="spoiler">
<summary>Idea for H The Hero</summary>

On each island the free time falls into gaps between the traps. The state is (island, gap), and only the earliest arrival in each gap matters. Run Dijkstra. From a gap you can reach every gap of the next island that overlaps with your possible arrival times.

</details>

**I Genetic Engineering (FF).** Delete as few numbers as possible so that the rest splits into blocks of `k` equal numbers. If several answers are best, print the first in dictionary order. Topics: [[DP-02.02]] · [[DS-01.04]]

<details class="spoiler">
<summary>Idea for I Genetic Engineering</summary>

From position `i`, a block with the value `aᵢ` is best closed at the `k`-th copy of `aᵢ` from there on. So `f(i) = max(f(i + 1), 1 + f(end + 1))` from right to left. Then walk from the left and take, among the starts that still allow the best count, the smallest value.

</details>

**J Janosik (F).** Caskets hold `1, 2, …, n` bags. An odd casket gives one bag to the pocket, an even one is halved into two. How many bags end up in the pocket? Topics: [[LNG-19.10]] · [[NT-01.03]]

<details class="spoiler">
<summary>Idea for J Janosik</summary>

A casket with `m` bags gives `m` minus the highest power of two in `m`. The reason: `f(2m) = 2f(m)` and `f(2m + 1) = 2f(m) + 1` with `f(1) = 0`, so the leading binary digit is dropped. Add over all `m ≤ n` by blocks between powers of two. For `n = 10` there are 55 bags, and the pocket gets `55 − (1 + 2·2 + 4·4 + 3·8) = 10`.

</details>

**K Blankets (FFF).** `n` equal rectangles, sides parallel to the axes. Average overlap area over all pairs? Topics: [[DS-07.02]] · [[DS-14.01]]

<details class="spoiler">
<summary>Idea for K Blankets</summary>

Two rectangles `a × b` overlap in `(a − |dx|)·(b − |dy|)` if both brackets are positive. Sort by `x` and slide a window of width `a`. Four Fenwick trees over `y` store the count and the sums of `x`, `y` and `x·y`. Multiply out the brackets and read each part as a range sum.

</details>

### 2014

**A The Lawyer (F).** For each day, find two meetings that do not overlap. Topics: [[GRD-02.01]]

<details class="spoiler">
<summary>Idea for A The Lawyer</summary>

Compare the meeting that ends first with the meeting that starts last. If even these two overlap, all do.

</details>

**B Petrol (FFF).** Can a lorry with tank size `b` get from station `x` to station `y`? It may refuel at each station. Many questions. Topics: [[GR-05.07]] · [[GR-05.01]]

<details class="spoiler">
<summary>Idea for B Petrol</summary>

Run Dijkstra from all stations at once. Each vertex knows its nearest station and the distance `d`. A road `u–v` of length `w` now joins two stations at price `d(u) + w + d(v)`. Sort these roads and the questions by size, and join with a DSU.

</details>

**C The Prices (FF).** Buy `m ≤ 16` products from up to 100 shops. Each shop has a trip price and its own product prices. Topics: [[DP-04.01]]

<details class="spoiler">
<summary>Idea for C The Prices</summary>

Go shop by shop with `best[mask]`. Copy the table and add the trip price. In the copy you may add products one at a time. Then take the smaller of old and new. Cost: `n · 2^m · m`, about `10⁸` small steps.

</details>

**D Divisors (F).** Count ordered pairs `(i, j)`, `i ≠ j`, where `aᵢ` divides `aⱼ`. Topics: [[NT-02.06]] · [[DS-01.01]]

<details class="spoiler">
<summary>Idea for D Divisors</summary>

Count each value. For each value `d` add up the counts of its multiples, times the count of `d`. Subtract `n` for the pairs `i = j`. The loop over multiples costs about `M ln M` steps.

</details>

**E Euclidean Nim (FF).** Euclid takes a multiple of `p` stones, or adds `p` if fewer are there. Pythagoras does the same with `q`. Who empties the heap? Topics: [[GAM-01.01]] · [[NT-01.04]]

<details class="spoiler">
<summary>Idea for E Euclidean Nim</summary>

If `p` divides `n`, Euclid wins at once. Otherwise, if `p = q` or `gcd(p, q)` does not divide `n`, nobody ever wins. In all other cases call the smaller step `s` and the larger `b`. The player with `s` wins, with one exception: the player with `b` can leave a rest `r < s` that is a multiple of `b − s`. For Euclid that rest is `n mod p` (if `n > p`); for Pythagoras it is `n` (if `n < p`). We compared this rule with a complete game analysis for all `p, q ≤ 12` and `n < 50`: no difference.

</details>

**F Pillars (FFFF).** Lay one closed pipe through every free cell of an even board. Some `2 × 2` blocks, far apart, are pillars. Topics: [[ADH-10.07]] · [[ADH-08.07]]

<details class="spoiler">
<summary>Idea for F Pillars</summary>

Start with a closed snake for the empty board: up and down in the columns, and back along one edge. Each pillar disturbs only the few cells around it. Because pillars are at least 6 apart, the repairs do not touch each other. So draw a small detour for each possible position of a pillar relative to the snake. The two kinds of column and row parity give the cases.

</details>

**G Global Warming (FFF).** Find the longest time span whose lowest value and whose highest value each occur exactly once in it. Topics: [[SRC-10.01]] · [[DS-12.01]]

<details class="spoiler">
<summary>Idea for G Global Warming</summary>

Two pointers fail: a part of a good span can be bad. Divide and conquer works. Cut in the middle. For spans over the middle, the lowest and the highest each lie left or right. In each of the four cases, prefix information from the middle tells you how far the other end may go. Cost: `O(n log n)`.

</details>

**H Hit of the Season (FFFF).** Print a striped wallpaper with one stamp. Stamps may overlap. Stripes with a fixed colour must stay pure, up to 19 stripes are free. Shortest stamp? Topics: [[STR-02.05]] · [[STR-02.06]]

<details class="spoiler">
<summary>Idea for H Hit of the Season</summary>

The stamp must match the start of the wallpaper. So its fixed letters are known, and only the free stripes inside it are open: at most 19 bits of choice in each place. For a chosen stamp, collect all places where it fits. Two neighbouring places may be at most one stamp length apart, and the last must reach the end. The art lies in sharing work between similar stamps.

</details>

**I The Staging (FFFF).** Each gangster aims at another; nobody is aimed at twice. Gangster `i` shoots at time `tᵢ` if still alive. Times change. How many survive after each change? Topics: [[GR-07.05]] · [[DS-10.01]]

<details class="spoiler">
<summary>Idea for I The Staging</summary>

The aims form cycles. Whoever shoots before the person aiming at them does so for certain. From there follow the aims as long as the times grow: shots and deaths alternate. A run of length `L` has `⌈L/2⌉` shots. A new time changes only the runs around two places, so an ordered set of run starts is enough. Checked on 3,000 random cases.

</details>

**J The Cave (FFF).** Researcher `i` walks from `aᵢ` to `bᵢ` in a tree with at most `dᵢ` steps. Is there a room that all can visit? Topics: [[TR-03.04]] · [[TR-03.02]]

<details class="spoiler">
<summary>Idea for J The Cave</summary>

Researcher `i` can reach a vertex if it lies at most `(dᵢ − dist(aᵢ, bᵢ))/2` away from the path. Root the tree. Each researcher has a highest reachable vertex. Take the one whose highest vertex is deepest. If any common room exists, that vertex is one. Test it with `n + m` distances.

</details>

**K The Captain (FF).** Going from `(x₁, y₁)` to `(x₂, y₂)` costs `min(|dx|, |dy|)`. Cheapest way from island 1 to island `n`? Topics: [[GR-04.01]] · [[GR-12.01]]

<details class="spoiler">
<summary>Idea for K The Captain</summary>

Only neighbours in the order by `x`, and neighbours in the order by `y`, need an edge. A longer jump costs the same as the small steps between. That leaves fewer than `2n` edges for Dijkstra.

</details>

### One idea in slow motion: Janosik with n = 6

> [!picture] The pocket for each casket
> Drop the leading binary digit and you have the pocket.
>
> | Casket in binary | Bags in the pocket |
> |---|---|
> | `1` | 0 |
> | `10` | 0 |
> | `11` | 1 |
> | `100` | 0 |
> | `101` | 1 |
> | `110` | 2 |

Together 4 bags. By the formula: `21 − (1 + 2 + 2 + 4 + 4 + 4) = 4` ✓. By hand for 6: halve it to 3 and 3. Each 3 puts one bag in the pocket and becomes 2, which splits into two single bags. So 2 bags in the pocket ✓.

> [!watch] Reading all folds in one evening
> It feels productive and teaches little. One task that you fought with for an hour stays with you longer than ten ideas you nodded at.

> [!watch] Trusting an idea because it is printed
> Two of our first ideas for this list (Vending Machine and Formula One) failed the check against a slow program. For Formula One that program then showed the way to the right rule. Test before you code the fast version.
