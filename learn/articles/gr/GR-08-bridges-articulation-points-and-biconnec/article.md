## The 60-second version

**One depth-first walk and one number per vertex answer every question about single failures.** The walk gives each vertex an entry number. The low value says how high its subtree can reach with one back edge.

- **The tree.** Edges are tree edges or back edges to an ancestor, never anything else ([[GR-08.01]]).
- **Low values.** The minimum of own number, back-edge targets and children's low values ([[GR-08.02]]).
- **Bridges.** Tree edge `p-c` with `low[c] > tin[p]` ([[GR-08.03]]).
- **Cut vertices.** A child with `low[c] >= tin[v]`; the root needs two children ([[GR-08.04]]).
- **Components.** Delete bridges and flood ([[GR-08.05]]); pop a stack of edges for blocks ([[GR-08.06]]).
- **Orientation.** Possible exactly without bridges ([[GR-08.07]]).
- **Even sets.** There are `2^(m - n + c)` of them ([[GR-08.08]]).
- **Block-cut tree.** Vertex failures become tree paths ([[GR-08.09]]).

## Use this when

**A statement asks which single road or town is critical** ([[GR-08.03]], [[GR-08.04]]).

**You must group places that stay connected after any one failure** ([[GR-08.05]], [[GR-08.06]]).

**Many queries ask what every route must pass through** ([[GR-08.09]]).

**Edges must be directed so that everything stays reachable** ([[GR-08.07]]).

**Parity of degrees is the constraint** ([[GR-08.08]]).

**Not this article:**
- Plain connectivity and searching: [[GR-03]].
- Directed graphs: strongly connected components belong to the next graph topic.
- Cutting by more than one failure needs flows.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **Is the graph undirected?** These methods need it.
2. **Does the question remove an edge or a vertex?** Choose the bridge tree or the block-cut tree.
3. **Is it asked once or many times?** Many queries want a tree plus LCA ([[TR-03.03]]).
4. **Do you need sizes of the parts?** Keep subtree sizes in the same walk.
5. **Could there be parallel edges?** Skip the parent edge by id.
6. **Is the graph disconnected?** Start a walk from every unvisited vertex.
7. **Is the depth up to 200,000?** Use an explicit stack.
8. **Does brute-force deletion on tiny graphs agree?** Compare before trusting.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Low value | `low[v] = tin[v]`; back edge `min(tin[to])`; child `min(low[to])` |
| Bridge | `low[to] > tin[v]` |
| Cut vertex | `low[to] >= tin[v]` and not root; root with two children |
| Skip parent | compare edge ids |
| 2-edge components | flood without bridges |
| Blocks | push edges; on `low[to] >= tin[v]` pop to the tree edge |
| Cables to remove bridges | `(leaves + 1) / 2`, zero for one node |
| Strong orientation | walk direction; needs no bridge |
| Even sets | `2^(m - n + c)` |

**Numbers to remember.** The block-cut tree has at most `2n` nodes. A connected graph has `m - n + 1` back edges.

**The three most common bugs.** Skipping the parent vertex, not the parent edge. Forgetting the root rule. Mixing `>` and `>=`.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answers. Vertices are numbered from 1. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GR-08/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The worst closure

A connected road map has `n` towns (`n, m ≤ 10^5`). A bridge is a road whose closure cuts the map. Print the number of bridges, and the largest number of pairs of towns that a single closed road separates (0 if there is no bridge).

The first line holds `n m`; each of the next `m` lines holds an edge `a b`. Edges may repeat; there are no self-loops. 

**Sample input**

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7

```

**Sample output**

```output
2 12
```

<details class="spoiler">
<summary>Hint for 01</summary>

The bridge above a child with `s` vertices in its subtree separates `s (n - s)` pairs.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — case 1

```input
5 4
1 2
2 3
3 4
4 5

```

```output
4 6
```

**Test 2** — case 2

```input
4 4
1 2
1 2
2 3
3 4

```

```output
2 4
```

**Test 3** — case 3

```input
15 19
13 14
11 12
14 15
8 9
1 2
9 13
2 3
4 5
9 7
12 10
3 1
6 4
5 7
10 11
4 10
7 8
5 6
15 13
3 4

```

```output
4 54
```

**Test 4** — case 4

```input
90 119
3 7
4 5
66 64
32 34
84 82
50 51
61 62
26 27
74 75
58 59
66 76
48 46
54 58
71 72
54 52
65 66
27 25
30 43
52 53
36 34
16 17
63 61
89 90
27 52
17 18
32 33
64 65
18 49
43 44
35 36
81 79
17 22
85 86
24 22
28 29
19 20
37 38
41 70
87 85
53 54
6 4
69 67
5 6
57 55
10 13
18 16
78 76
36 55
75 73
23 24
79 80
73 88
4 82
80 81
29 30
33 31
49 50
6 40
73 74
70 71
88 89
6 61
44 45
21 28
72 70
82 83
37 79
60 58
77 78
8 10
86 87
76 77
14 15
59 60
51 49
45 43
20 21
55 56
14 16
42 46
46 47
7 8
68 69
11 12
25 26
15 13
13 14
41 42
2 3
10 31
31 32
10 11
34 35
8 25
46 64
21 19
62 63
56 57
9 7
42 40
1 37
33 67
38 39
47 48
2 4
7 19
22 23
1 2
67 68
9 85
3 1
8 9
39 37
30 28
83 84
90 88
40 41
12 10
30 73

```

```output
29 1881
```

**Test 5** — case 5

```input
120 135
16 28
5 113
100 26
84 113
67 77
81 75
19 49
22 115
40 69
90 89
103 101
84 27
1 92
17 9
84 72
31 90
35 96
31 44
89 51
35 110
60 42
111 105
88 2
58 35
67 63
78 66
24 95
75 43
68 48
19 94
77 106
30 93
101 42
34 100
12 68
120 86
108 83
56 114
71 73
105 44
54 33
62 17
63 116
55 87
80 105
101 20
84 30
72 62
111 18
80 60
29 78
13 93
4 120
99 31
40 97
105 91
7 82
45 39
22 118
46 5
12 74
24 29
91 119
21 7
114 117
18 47
34 52
66 98
101 64
17 23
51 55
19 13
110 27
91 45
32 58
102 40
42 76
39 1
49 11
75 111
89 22
39 88
60 59
110 3
98 107
10 104
119 92
47 12
112 32
65 25
40 61
50 12
65 102
11 14
4 103
27 36
61 81
41 71
87 24
37 6
74 37
1 49
8 53
71 102
42 50
29 70
42 56
28 10
68 112
2 99
102 117
50 19
32 116
104 79
57 69
82 4
93 67
79 84
94 80
26 108
77 54
66 41
59 65
3 28
118 57
85 46
99 73
67 38
82 16
50 15
103 83
112 8
100 21
107 85
12 109

```

```output
35 575
```

</details>

<details class="spoiler">
<summary>Task 02 · Pieces after a closure</summary>

#### 02 · Pieces after a closure

For every vertex `v` of a graph (`n, m ≤ 10^5`), print how many connected components remain after removing `v` and its edges. The graph may be disconnected.

The first line holds `n m`; each of the next `m` lines holds an edge `a b`. Edges may repeat; there are no self-loops. Print `n` numbers on one line.

**Sample input**

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7

```

**Sample output**

```output
1 1 2 2 1 2 1
```

<details class="spoiler">
<summary>Hint for 02</summary>

Count the stranded children of `v`, add one for the parent side if `v` is not a root, then add the other components.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — case 1

```input
5 4
1 2
2 3
3 4
4 5

```

```output
1 2 2 2 1
```

**Test 2** — case 2

```input
4 0

```

```output
3 3 3 3
```

**Test 3** — case 3

```input
15 19
9 7
13 14
8 9
7 8
10 11
3 1
14 15
6 4
5 10
2 3
1 2
11 12
1 7
3 4
7 13
5 6
15 13
12 10
4 5

```

```output
2 1 2 2 2 1 3 1 1 2 1 1 2 1 1
```

**Test 4** — case 4

```input
90 119
3 7
4 5
66 64
32 34
84 82
50 51
61 62
26 27
74 75
58 59
66 76
48 46
54 58
71 72
54 52
65 66
27 25
30 43
52 53
36 34
16 17
63 61
89 90
27 52
17 18
32 33
64 65
18 49
43 44
35 36
81 79
17 22
85 86
24 22
28 29
19 20
37 38
41 70
87 85
53 54
6 4
69 67
5 6
57 55
10 13
18 16
78 76
36 55
75 73
23 24
79 80
73 88
4 82
80 81
29 30
33 31
49 50
6 40
73 74
70 71
88 89
6 61
44 45
21 28
72 70
82 83
37 79
60 58
77 78
8 10
86 87
76 77
14 15
59 60
51 49
45 43
20 21
55 56
14 16
42 46
46 47
7 8
68 69
11 12
25 26
15 13
13 14
41 42
2 3
10 31
31 32
10 11
34 35
8 25
46 64
21 19
62 63
56 57
9 7
42 40
1 37
33 67
38 39
47 48
2 4
7 19
22 23
1 2
67 68
9 85
3 1
8 9
39 37
30 28
83 84
90 88
40 41
12 10
30 73

```

```output
2 2 2 3 1 3 3 3 2 4 1 1 2 2 1 2 2 2 2 1 2 2 1 1 2 1 2 2 1 3 2 2 2 2 1 2 3 1 1 2 2 2 2 1 1 3 1 1 2 1 1 2 1 2 2 1 1 2 1 1 2 1 1 2 1 2 2 1 1 2 1 1 3 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1
```

**Test 5** — case 5

```input
120 130
16 98
96 51
48 99
19 105
6 67
117 60
79 14
98 34
6 82
43 113
69 89
38 4
36 117
32 78
68 52
24 52
10 103
7 98
103 10
77 25
13 2
70 79
42 115
117 81
77 86
109 13
77 40
4 5
21 37
96 100
37 62
62 33
72 119
15 96
92 96
86 39
55 66
44 28
80 7
82 116
73 24
13 34
55 64
48 52
56 98
103 44
84 35
47 68
50 7
28 90
15 27
18 115
98 6
51 74
48 2
64 83
82 90
21 53
71 70
6 109
44 104
93 41
69 10
27 77
119 87
23 108
116 44
118 25
8 18
79 66
98 71
24 10
97 32
104 83
62 14
25 24
116 73
53 59
50 120
102 2
66 54
77 8
10 71
2 99
26 24
33 57
3 15
26 83
108 91
113 111
55 93
49 2
61 22
65 75
85 52
88 60
30 35
13 66
13 42
21 50
52 73
115 41
116 29
110 64
54 37
7 75
97 88
82 57
95 31
33 36
11 103
52 65
104 93
27 93
67 73
51 60
39 61
120 52
13 120
46 56
50 66
21 105
62 19
32 75
47 95
10 98
114 46
37 85
13 75
78 22

```

```output
19 22 20 21 20 20 21 20 19 21 20 19 20 20 21 20 19 20 20 19 21 20 20 20 21 20 20 20 20 20 20 20 20 20 21 20 20 20 20 20 20 20 20 20 19 21 21 20 20 20 21 21 21 20 20 21 20 19 20 20 20 20 19 21 20 20 20 21 21 20 20 20 20 20 20 19 21 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 19 21 22 20 22 20 20 19 20 21 20 20 19 19 21 20 20 20 19 21 20 20 21 21 20 21 20
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · No single point of failure</summary>

#### 03 · No single point of failure

A connected network (`n, m ≤ 10^5`) must keep working after any one link fails. Print the fewest new links that achieve this.

The first line holds `n m`; each of the next `m` lines holds an edge `a b`. Edges may repeat; there are no self-loops. 

**Sample input**

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 03</summary>

Shrink the 2-edge-connected components. The result is a tree; count its leaves.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — case 1

```input
5 4
1 2
2 3
3 4
4 5

```

```output
1
```

**Test 2** — case 2

```input
6 6
1 2
2 3
3 4
4 5
5 6
6 1

```

```output
0
```

**Test 3** — case 3

```input
5 4
1 2
1 3
1 4
1 5

```

```output
2
```

**Test 4** — case 4

```input
90 119
3 7
4 5
66 64
32 34
84 82
50 51
61 62
26 27
74 75
58 59
66 76
48 46
54 58
71 72
54 52
65 66
27 25
30 43
52 53
36 34
16 17
63 61
89 90
27 52
17 18
32 33
64 65
18 49
43 44
35 36
81 79
17 22
85 86
24 22
28 29
19 20
37 38
41 70
87 85
53 54
6 4
69 67
5 6
57 55
10 13
18 16
78 76
36 55
75 73
23 24
79 80
73 88
4 82
80 81
29 30
33 31
49 50
6 40
73 74
70 71
88 89
6 61
44 45
21 28
72 70
82 83
37 79
60 58
77 78
8 10
86 87
76 77
14 15
59 60
51 49
45 43
20 21
55 56
14 16
42 46
46 47
7 8
68 69
11 12
25 26
15 13
13 14
41 42
2 3
10 31
31 32
10 11
34 35
8 25
46 64
21 19
62 63
56 57
9 7
42 40
1 37
33 67
38 39
47 48
2 4
7 19
22 23
1 2
67 68
9 85
3 1
8 9
39 37
30 28
83 84
90 88
40 41
12 10
30 73

```

```output
7
```

**Test 5** — case 5

```input
120 135
16 28
5 113
100 26
84 113
67 77
81 75
19 49
22 115
40 69
90 89
103 101
84 27
1 92
17 9
84 72
31 90
35 96
31 44
89 51
35 110
60 42
111 105
88 2
58 35
67 63
78 66
24 95
75 43
68 48
19 94
77 106
30 93
101 42
34 100
12 68
120 86
108 83
56 114
71 73
105 44
54 33
62 17
63 116
55 87
80 105
101 20
84 30
72 62
111 18
80 60
29 78
13 93
4 120
99 31
40 97
105 91
7 82
45 39
22 118
46 5
12 74
24 29
91 119
21 7
114 117
18 47
34 52
66 98
101 64
17 23
51 55
19 13
110 27
91 45
32 58
102 40
42 76
39 1
49 11
75 111
89 22
39 88
60 59
110 3
98 107
10 104
119 92
47 12
112 32
65 25
40 61
50 12
65 102
11 14
4 103
27 36
61 81
41 71
87 24
37 6
74 37
1 49
8 53
71 102
42 50
29 70
42 56
28 10
68 112
2 99
102 117
50 19
32 116
104 79
57 69
82 4
93 67
79 84
94 80
26 108
77 54
66 41
59 65
3 28
118 57
85 46
99 73
67 38
82 16
50 15
103 83
112 8
100 21
107 85
12 109

```

```output
12
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Unavoidable roads</summary>

#### 04 · Unavoidable roads

In a connected map (`n, m, q ≤ 10^5`), for each query print the number of roads that every route from `a` to `b` must use.

The first line holds `n m`; each of the next `m` lines holds an edge `a b`. Edges may repeat; there are no self-loops. Then `q`, then `q` lines `a b`.

**Sample input**

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7
4
1 7
2 5
4 6
3 3

```

**Sample output**

```output
2
1
0
0
```

<details class="spoiler">
<summary>Hint for 04</summary>

Only bridges are unavoidable. Measure the distance between the two components in the bridge tree.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — case 1

```input
5 4
1 2
2 3
3 4
4 5
2
1 5
2 3

```

```output
4
1
```

**Test 2** — case 2

```input
4 4
1 2
1 2
2 3
3 4
2
1 2
1 4

```

```output
0
2
```

**Test 3** — case 3

```input
15 19
5 6
6 7
13 14
15 13
1 2
3 1
10 11
12 10
2 3
11 12
10 13
2 4
4 5
6 4
7 8
9 7
14 15
8 10
8 9
10
10 7
13 4
12 10
6 13
7 9
3 14
10 10
3 3
2 13
8 15

```

```output
1
3
0
3
0
4
0
0
4
2
```

**Test 4** — case 4

```input
90 119
3 7
4 5
66 64
32 34
84 82
50 51
61 62
26 27
74 75
58 59
66 76
48 46
54 58
71 72
54 52
65 66
27 25
30 43
52 53
36 34
16 17
63 61
89 90
27 52
17 18
32 33
64 65
18 49
43 44
35 36
81 79
17 22
85 86
24 22
28 29
19 20
37 38
41 70
87 85
53 54
6 4
69 67
5 6
57 55
10 13
18 16
78 76
36 55
75 73
23 24
79 80
73 88
4 82
80 81
29 30
33 31
49 50
6 40
73 74
70 71
88 89
6 61
44 45
21 28
72 70
82 83
37 79
60 58
77 78
8 10
86 87
76 77
14 15
59 60
51 49
45 43
20 21
55 56
14 16
42 46
46 47
7 8
68 69
11 12
25 26
15 13
13 14
41 42
2 3
10 31
31 32
10 11
34 35
8 25
46 64
21 19
62 63
56 57
9 7
42 40
1 37
33 67
38 39
47 48
2 4
7 19
22 23
1 2
67 68
9 85
3 1
8 9
39 37
30 28
83 84
90 88
40 41
12 10
30 73
10
37 3
29 67
8 70
21 73
38 3
84 55
9 75
70 40
70 11
43 11

```

```output
1
5
4
2
1
7
3
1
5
4
```

**Test 5** — case 5

```input
120 135
16 28
5 113
100 26
84 113
67 77
81 75
19 49
22 115
40 69
90 89
103 101
84 27
1 92
17 9
84 72
31 90
35 96
31 44
89 51
35 110
60 42
111 105
88 2
58 35
67 63
78 66
24 95
75 43
68 48
19 94
77 106
30 93
101 42
34 100
12 68
120 86
108 83
56 114
71 73
105 44
54 33
62 17
63 116
55 87
80 105
101 20
84 30
72 62
111 18
80 60
29 78
13 93
4 120
99 31
40 97
105 91
7 82
45 39
22 118
46 5
12 74
24 29
91 119
21 7
114 117
18 47
34 52
66 98
101 64
17 23
51 55
19 13
110 27
91 45
32 58
102 40
42 76
39 1
49 11
75 111
89 22
39 88
60 59
110 3
98 107
10 104
119 92
47 12
112 32
65 25
40 61
50 12
65 102
11 14
4 103
27 36
61 81
41 71
87 24
37 6
74 37
1 49
8 53
71 102
42 50
29 70
42 56
28 10
68 112
2 99
102 117
50 19
32 116
104 79
57 69
82 4
93 67
79 84
94 80
26 108
77 54
66 41
59 65
3 28
118 57
85 46
99 73
67 38
82 16
50 15
103 83
112 8
100 21
107 85
12 109
10
36 95
14 116
41 11
4 82
84 19
13 96
105 84
55 32
92 29
63 98

```

```output
2
2
1
0
0
1
0
0
0
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Two separate routes</summary>

#### 05 · Two separate routes

For each query with `a ≠ b` (`n, m, q ≤ 10^5`), print `YES` if there are two routes from `a` to `b` that share no edge and no vertex except `a` and `b`, else `NO`.

The first line holds `n m`; each of the next `m` lines holds an edge `a b`. Edges may repeat; there are no self-loops. Then `q`, then `q` lines `a b`.

**Sample input**

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7
5
1 2
1 5
4 6
6 7
3 4

```

**Sample output**

```output
YES
NO
YES
NO
NO
```

<details class="spoiler">
<summary>Hint for 05</summary>

Both ends must lie in one block that has at least two edges. A single edge is a block that offers only one route.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — case 1

```input
5 4
1 2
2 3
3 4
4 5
2
1 2
1 5

```

```output
NO
NO
```

**Test 2** — case 2

```input
4 4
1 2
1 2
2 3
3 4
3
1 2
2 3
1 3

```

```output
YES
NO
NO
```

**Test 3** — case 3

```input
15 19
13 14
4 5
14 15
11 12
3 1
6 4
12 10
3 4
1 2
9 7
2 3
7 13
8 9
8 10
7 8
5 6
15 13
3 7
10 11
10
15 8
9 11
1 9
6 12
1 13
2 7
15 7
15 3
4 12
3 11

```

```output
NO
NO
NO
NO
NO
NO
NO
NO
NO
NO
```

**Test 4** — case 4

```input
40 60
2 19
19 34
22 3
19 28
7 23
26 39
12 9
28 40
32 11
22 17
9 20
5 38
13 33
39 31
37 12
35 10
36 22
6 5
39 1
3 26
3 35
32 37
10 9
35 33
34 7
6 23
40 18
21 25
4 16
40 11
40 21
34 9
10 17
27 15
26 27
2 18
5 4
13 12
10 2
23 32
6 38
13 6
31 30
7 8
8 36
4 10
18 40
5 35
13 27
1 14
34 35
16 29
29 14
34 14
20 7
4 24
27 34
15 6
31 30
20 2
10
29 25
6 7
10 40
7 9
12 13
26 3
30 38
6 7
15 3
11 8

```

```output
NO
YES
YES
YES
YES
YES
NO
YES
YES
YES
```

**Test 5** — case 5

```input
60 75
34 2
40 1
41 43
21 51
12 39
58 24
9 42
12 51
13 60
45 22
39 10
5 36
48 58
46 54
22 51
40 33
5 30
14 33
9 20
16 31
47 26
37 46
13 22
37 24
50 5
59 27
28 27
17 50
40 45
37 27
36 52
59 17
8 60
10 53
46 11
35 36
35 58
60 56
54 11
37 35
11 59
37 2
7 40
19 44
20 36
14 50
60 13
15 23
3 26
31 22
6 9
22 6
60 43
8 29
13 50
53 28
53 1
34 46
16 49
43 39
45 25
33 10
29 7
36 25
47 9
51 16
30 57
17 22
60 33
53 22
16 58
19 53
20 42
22 59
24 18
10
43 26
16 57
5 59
47 56
43 24
56 35
27 37
52 11
15 42
48 27

```

```output
NO
NO
YES
NO
YES
NO
YES
NO
NO
NO
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Lamp switches</summary>

#### 06 · Lamp switches

Each edge is a switch. A set of pressed switches must give vertex `v` an odd degree exactly when `want_v = 1` (`n, m ≤ 10^5`). Print how many sets do so, modulo `10^9 + 7`.

The first line holds `n m`; each of the next `m` lines holds an edge `a b`. Edges may repeat; there are no self-loops. The last line holds `want_1 ... want_n`.

**Sample input**

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7
1 0 0 0 0 0 1

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 06</summary>

Each component needs an even number of wanted vertices. If all do, the count is `2^(m - n + c)`; otherwise it is zero.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — case 1

```input
7 8
1 2
2 3
3 1
3 4
4 5
5 6
6 4
6 7
1 0 0 0 0 0 0

```

```output
0
```

**Test 2** — case 2

```input
4 2
1 2
3 4
1 0 1 0

```

```output
0
```

**Test 3** — case 3

```input
15 19
7 8
2 3
3 4
1 7
8 9
11 12
9 7
3 1
6 4
13 14
12 10
10 11
2 13
15 13
1 2
2 10
4 5
5 6
14 15
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0

```

```output
32
```

**Test 4** — case 4

```input
90 119
3 7
4 5
66 64
32 34
84 82
50 51
61 62
26 27
74 75
58 59
66 76
48 46
54 58
71 72
54 52
65 66
27 25
30 43
52 53
36 34
16 17
63 61
89 90
27 52
17 18
32 33
64 65
18 49
43 44
35 36
81 79
17 22
85 86
24 22
28 29
19 20
37 38
41 70
87 85
53 54
6 4
69 67
5 6
57 55
10 13
18 16
78 76
36 55
75 73
23 24
79 80
73 88
4 82
80 81
29 30
33 31
49 50
6 40
73 74
70 71
88 89
6 61
44 45
21 28
72 70
82 83
37 79
60 58
77 78
8 10
86 87
76 77
14 15
59 60
51 49
45 43
20 21
55 56
14 16
42 46
46 47
7 8
68 69
11 12
25 26
15 13
13 14
41 42
2 3
10 31
31 32
10 11
34 35
8 25
46 64
21 19
62 63
56 57
9 7
42 40
1 37
33 67
38 39
47 48
2 4
7 19
22 23
1 2
67 68
9 85
3 1
8 9
39 37
30 28
83 84
90 88
40 41
12 10
30 73
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0

```

```output
73741817
```

**Test 5** — case 5

```input
100 220
73 2
52 18
34 12
91 36
55 16
80 3
36 69
85 77
47 96
21 43
40 90
29 21
23 60
20 78
47 40
51 28
9 60
48 45
59 67
16 3
73 39
84 98
49 64
75 84
50 43
5 45
14 3
24 83
70 53
15 23
92 28
24 63
68 100
93 31
45 32
20 94
26 77
19 27
32 21
39 85
75 33
67 24
19 12
28 54
44 73
100 47
3 51
28 99
24 71
7 40
83 32
16 47
50 67
91 40
71 11
86 69
67 1
34 41
50 54
35 14
6 25
27 70
94 79
9 14
55 10
47 4
93 34
81 62
34 98
79 54
76 64
20 62
28 6
60 47
86 16
66 22
79 28
3 20
10 7
40 53
63 73
64 56
79 44
33 16
90 71
28 72
12 30
24 42
31 93
70 51
70 89
52 26
18 67
34 88
12 84
31 67
91 71
1 31
96 6
33 99
34 5
65 57
98 96
12 96
60 98
80 89
28 77
71 64
49 33
89 76
9 52
59 8
86 92
92 58
58 49
47 36
61 93
90 41
46 29
100 48
61 50
92 7
15 58
18 88
80 95
80 19
31 81
4 96
78 25
64 89
39 61
86 49
19 96
37 64
44 79
8 39
77 18
77 17
51 88
21 52
40 61
93 58
89 36
55 6
58 11
51 72
64 31
8 63
3 78
66 51
20 66
35 7
51 64
18 99
58 63
30 38
66 95
41 53
1 31
73 82
97 98
67 86
38 48
42 33
34 45
35 30
27 52
65 35
17 63
44 55
14 38
74 58
92 98
34 86
8 95
81 87
74 91
80 72
49 42
71 31
47 61
91 23
21 62
47 42
90 28
50 5
42 48
55 62
22 45
91 6
61 99
54 60
73 84
5 88
95 34
7 80
41 92
42 50
27 90
10 4
40 64
54 37
51 78
9 36
21 25
29 31
86 9
31 63
49 7
47 8
70 75
17 9
5 27
75 39
53 68
4 10
18 6
10 81
89 43
89 46
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0

```

```output
957494261
```

</details>

</details>

### Where to return if you get stuck

- Task 01: bridges and subtree sizes in [[GR-08.03]].
- Task 02: stranded children in [[GR-08.04]].
- Task 03: the bridge tree in [[GR-08.05]].
- Task 04: paths in the bridge tree in [[GR-08.05]].
- Task 05: blocks in [[GR-08.06]].
- Task 06: parity in [[GR-08.08]].
