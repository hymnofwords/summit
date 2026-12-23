## The 60-second version

A flow network has capacities on directed edges, a source and a sink. A flow respects every capacity and keeps each middle vertex balanced. The residual graph records what can still be sent and what can be taken back. While it has a path from source to sink, push along it. When it has none, the flow is maximum, and the vertices still reachable from the source form a minimum cut of the same size.

Edmonds–Karp takes the shortest such path each time. Dinic groups all shortest paths into phases and is the usual choice. Matching two groups is flow with capacities of one, and König turns the matching into a smallest vertex cover. The hard part of most problems is not the algorithm. It is seeing that a choice can be written as a network.

## Use this when

- Items must be assigned to slots and each has a limit.
- You want the most routes that do not reuse a road or a junction.
- You want the cheapest set of things to remove so that two places are cut off.
- Every object makes a choice between two sides, with penalties for disagreeing.
- Choosing one thing forces others, and values can be negative.
- A grid can be coloured like a chessboard and pieces cover one cell of each colour.
- The limits are a few hundred or a few thousand vertices, far too many for trying subsets.

## When you're stuck on a problem like this

Ask what one unit of flow would stand for. If you can say "one unit is one person taking one job", draw that path from source to sink and put a capacity on each step that names a real limit. If there is no natural unit, ask whether each object is in one of two camps; then write what it costs to be in each, and what it costs when two neighbours differ.

Next, check what the model allows that the statement forbids. A vertex limit needs splitting. A pair limit needs a vertex for the pair. A minimum demand needs lower bounds. A limit that ties three separate choices together usually cannot be expressed as flow, so look for another method.

Finally, test on a tiny case by listing every choice by hand or with a short brute force. A model with one edge reversed gives plausible numbers, and only a comparison exposes it. If the answer is a yes or no with a threshold, such as the smallest time by which all deliveries finish, binary search the threshold and run one flow for each guess. If the problem asks for the assignment itself, keep the edge identifiers so you can read the used edges afterwards.

### Common traps

Most wrong answers come from the model rather than the algorithm. A two-way road needs capacity in both directions. A limit on a junction needs the junction split, while the two ends of the trip must stay unlimited. A requirement edge in a selection problem points from the chosen item to the thing it needs, and its capacity must exceed every finite cut without overflowing when reverse flow is added. Totals of many large capacities need 64-bit numbers.

The next group of errors is in the code. A depth first search that updates a copy of an edge never makes progress. A Dinic search without a current-edge pointer can become exponential on layered graphs. Kuhn's visited array must be cleared for each new start, and not for each neighbour. A minimum cut is found by reachability in the final residual graph, not by listing full edges, and there may be several minimum cuts.

Finally, check the bound on the answer before choosing a method. If at most a few dozen units can ever flow, one search per unit is short to write and fast. If both sides of a matching have a few hundred vertices, Kuhn is enough. Reach for Dinic or Hopcroft–Karp when the limits ask for it. Keep a tiny brute force beside the program while you build the network: listing every subset or every assignment for six or seven objects takes a few lines and exposes a wrong edge at once. When the two disagree, shrink the input until you can draw the whole network on paper and follow one unit of flow through it.

## Cheat card

| Task | Model | Cost |
|:---|:---|:---|
| Maximum flow | Dinic | V squared times E at worst |
| Small answer F | one path per unit | E times F |
| Minimum cut | reachable side after the flow | one search |
| Bipartite matching | Kuhn or Hopcroft–Karp | VE, or E root V |
| Vertex cover, two groups | unreached left plus reached right | V + E |
| Disjoint paths | capacity 1, split vertices | unit-capacity Dinic |
| DAG path cover | V minus matching | closure first if paths may overlap |
| Project selection | gains minus minimum cut | one flow |

### Practice assignment · Six problems

Each program reads standard input and writes standard output. Solve them in order.

#### 01 · Ration convoy

A relief network has n depots and m one-way tracks. Track i goes from u to v and can carry at most c sacks a day. Depot 1 holds the supplies and depot n is the camp. Print the most sacks that can reach the camp in one day. Sacks can be divided among any routes, and no depot stores them.

Limits: 2 ≤ n ≤ 200, 0 ≤ m ≤ 2000, 1 ≤ c ≤ 10^9. Input: `n m`, then m lines `u v c`.

Example input:

```input
4 5
1 2 3
1 3 2
2 3 1
2 4 2
3 4 3

```

Output:

```output
5
```

```input
2 0

```

```output
0
```
```input
4 5
1 2 1
1 3 1
2 3 1
2 4 1
3 4 1

```

```output
2
```
```input
2 2
1 2 1000000000
1 2 1000000000

```

```output
2000000000
```
```input
6 9
1 2 87447
1 3 4271
2 3 78107
2 4 63251
3 4 87885
3 5 1945
4 5 63506
4 6 60632
5 6 82197

```

```output
91718
```
```input
8 9
1 2 1
2 3 1
3 8 1
1 4 1
4 5 1
5 3 1
2 6 1
6 7 1
7 8 1

```

```output
2
```

<details class="spoiler">
<summary>02 and onwards: open after solving 01</summary>

#### 02 · Sealing the valley

A valley has n villages joined by m two-way paths. Blocking path i costs c. Village 1 has an outbreak and village n must be protected. Block paths so that no route joins them, at the lowest total cost. Print that cost, then the smallest possible number of villages that stay connected to village 1.

Limits: 2 ≤ n ≤ 200, 0 ≤ m ≤ 1000, 1 ≤ c ≤ 10^9. Input: `n m`, then m lines `u v c`.

Example input:

```input
4 5
1 2 4
1 3 1
2 3 2
2 4 1
3 4 5

```

Output:

```output
4 2
```

```input
2 0

```

```output
0 1
```
```input
2 1
2 1 7

```

```output
7 1
```
```input
3 2
1 2 5
2 3 5

```

```output
5 1
```
```input
4 3
2 1 10
3 2 10
4 3 10

```

```output
10 1
```
```input
40 77
1 2 942160910
1 3 297985538
2 3 850830392
2 4 870395297
3 4 586022589
3 5 36940559
4 5 779532234
4 6 526225391
5 6 675971688
5 7 81700318
6 7 634215942
6 8 800524666
7 8 693895563
7 9 47842056
8 9 725698488
8 10 923590881
9 10 574458236
9 11 647670987
10 11 690633029
10 12 409746307
11 12 726164384
11 13 304532740
12 13 943910763
12 14 724737988
13 14 640832573
13 15 490518716
14 15 593775557
14 16 736438168
15 16 662728319
15 17 710652077
16 17 694662635
16 18 142784195
17 18 745311577
17 19 824459573
18 19 961735365
18 20 257032625
19 20 736034102
19 21 658554661
20 21 701457048
20 22 47524489
21 22 812958998
21 23 4354178
22 23 626515740
22 24 143851905
23 24 604664759
23 25 976662937
24 25 662597025
24 26 575896238
25 26 696572921
25 27 828988256
26 27 982215439
26 28 257893759
27 28 668772780
27 29 715852881
28 29 794732566
28 30 483852763
29 30 734092338
29 31 504630712
30 31 534893483
30 32 701129498
31 32 813825866
31 33 348631388
32 33 953155502
32 34 538929298
33 34 583976767
33 35 904278644
34 35 620419591
34 36 443316016
35 36 627976070
35 37 39647784
36 37 517043873
36 38 533223945
37 38 661686324
37 39 878302415
38 39 825707349
38 40 706405020
39 40 538673372

```

```output
774721823 22
```

#### 03 · Paving the courtyard

A courtyard is h rows of w cells. A `.` is soil and a `#` is a tree. A slab covers two neighbouring soil cells. Print the most slabs that fit without overlapping.

Limits: 1 ≤ h, w ≤ 50. Input: `h w`, then h strings of length w.

Example input:

```input
2 3
...
...

```

Output:

```output
3
```

```input
1 1
.

```

```output
0
```
```input
3 3
...
.#.
...

```

```output
4
```
```input
3 3
.#.
#.#
.#.

```

```output
0
```
```input
2 4
..#.
....

```

```output
3
```
```input
12 12
..#...#.##..
..##.##.#...
...#...#....
.#....#.....
..#...##.###
............
.##.........
...#....#.#.
.#.####.....
....#...#...
.#.###...#..
.#..........

```

```output
49
```

#### 04 · Sweeping the board

A board has r rows and c columns with k marked squares, possibly listed twice. One move clears a whole row or a whole column. Print the fewest moves that clear every mark.

Limits: 1 ≤ r, c ≤ 200, 0 ≤ k ≤ 600. Input: `r c k`, then k lines `row column`.

Example input:

```input
3 3 4
1 1
2 1
2 2
3 2

```

Output:

```output
2
```

```input
1 1 0

```

```output
0
```
```input
3 3 3
1 1
2 2
3 3

```

```output
3
```
```input
4 4 4
1 1
2 1
3 1
4 1

```

```output
1
```
```input
3 3 5
1 1
1 2
2 1
3 1
1 1

```

```output
2
```
```input
8 8 14
7 3
7 2
5 1
6 6
2 7
6 5
3 4
3 5
2 1
4 2
7 4
8 1
7 4
6 4

```

```output
6
```

#### 05 · Survey drones

There are n sites and m one-way air corridors with no cycles. A drone starts at any site, follows corridors and may fly over sites already surveyed. Print the fewest drones needed so that every site is surveyed.

Limits: 1 ≤ n ≤ 200, 0 ≤ m ≤ 1000. Input: `n m`, then m lines `u v`.

Example input:

```input
4 4
1 3
2 3
3 4
2 4

```

Output:

```output
2
```

```input
3 0

```

```output
3
```
```input
5 4
1 3
2 3
3 4
3 5

```

```output
2
```
```input
4 3
1 2
2 3
3 4

```

```output
1
```
```input
4 3
1 3
1 4
2 3

```

```output
2
```
```input
12 14
7 2
5 6
11 2
1 9
5 1
7 8
12 6
11 5
2 12
12 9
12 6
12 9
2 6
5 8

```

```output
6
```

#### 06 · The festival budget

There are n items. Item i has value p, positive for income and negative for cost. A requirement `a b` means that item a may be chosen only if item b is chosen. Print the largest total value of a valid choice, which may be empty.

Limits: 1 ≤ n ≤ 200, 0 ≤ m ≤ 1000, |p| ≤ 10^9. Input: `n m`, then the n values, then m lines `a b`.

Example input:

```input
4 3
8 7 -5 -20
1 3
2 3
2 4

```

Output:

```output
3
```

```input
1 0
-5

```

```output
0
```
```input
1 0
5

```

```output
5
```
```input
3 2
10 -3 -4
1 2
2 3

```

```output
3
```
```input
3 3
5 5 -8
1 3
2 3
3 1

```

```output
2
```
```input
12 14
22 22 -9 5 2 -1 -6 -18 -24 -3 11 -21
1 3
11 11
4 10
7 6
9 7
1 10
1 3
5 4
1 10
3 2
11 10
6 3
5 1
7 10

```

```output
50
```

</details>

### Where to return if you get stuck

- Problem 01: lessons 1 to 3.
- Problem 02: lesson 3, the part on listing the cut.
- Problem 03: lesson 4, the grid example.
- Problem 04: lesson 6, rows and columns.
- Problem 05: lesson 5, closure and path cover.
- Problem 06: lesson 7.
