---
id: REF-12.002
title: "The 71 pictures: one everyday image for each idea"
level: L0
---

When an idea has slipped your mind, its picture often comes back first. This page lists the 71 starter pictures, what they stand for, and where each one stops being true. The last column takes you to the topic.

> [!picture] Luggage labels
> A picture is a label on a suitcase, not the suitcase.
>
> | Label | Picture |
> |---|---|
> | Helps you find the case fast | Helps you find the idea fast |
> | Says little about the contents | Leaves out details that matter in code |
> | Two cases with one label cause trouble | So one picture has one meaning on this whole site |

### How to practise with it

Cover everything but the first column. Say the picture and one sentence of explanation. Then cover everything but the second column and name the idea. Look closely at the third column: whoever knows where a picture breaks has understood the idea.

### Data in memory

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| Array and index | numbered lockers | nobody stops you at locker `n` | [[LNG-10.01]] |
| Growing vector | moving to a flat twice as big | after a move, old addresses are wrong | [[LNG-10.02]] |
| Pointer and reference | a card with an address, and the house | a card can name a house that was torn down | [[LNG-13.02]] |
| Call stack | a pile of notes on a cook's desk | the real pile has a fixed height | [[LNG-16.02]] |
| Queue | the line at a shop | nobody jumps the line or leaves it | [[DS-03.01]] |
| Deque | a train that couples at both ends | you may also look inside by index | [[LNG-17.06]] |
| Hash map | a cloakroom with ticket numbers | two coats can land on one hook | [[LNG-17.05]] |
| Bitmask | a row of light switches | only as many switches as the type has bits | [[LNG-19.10]] |
| Floating-point number | a ruler with few marks | the marks get wider apart for large numbers | [[LNG-04.05]] |

### Counting work

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| Big-O | handshakes at a party | it says nothing about the seconds per handshake | [[CPX-01.01]] |
| Amortised cost | a piggy bank | a single call can still be slow | [[CPX-02.02]] |
| Recursion | a clone gets a smaller copy of the job | only one clone works at a time | [[LNG-16.01]] |
| Dynamic programming | a notebook of finished answers | the notebook must record everything that matters | [[DP-01.01]] |
| Backtracking | a maze with chalk | you wipe the chalk off when you step back | [[SRC-04.01]] |
| Meet in the middle | two teams dig one tunnel | the halves must be joined cleverly | [[SRC-09.01]] |
| Stress test | a slow sparring partner who is never wrong | only as good as the random inputs | [[SRC-01.07]] |
| Interactive task | Twenty Questions with the judge | the judge may choose its answer late | [[ADH-05.01]] |

### Searching and scanning

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| Binary search | higher or lower | the data must be sorted | [[SRC-03.01]] |
| Search for the answer | the lowest oven temperature that works | "works" may flip only once | [[SRC-05.01]] |
| Two pointers | a caterpillar on a branch | needs a condition that never turns back | [[SRC-06.04]] |
| Prefix sums | odometer readings | a change in the middle spoils all later ones | [[DS-02.01]] |
| Difference array | "roadworks start" and "end" signs | you read the values only at the end | [[DS-02.03]] |
| Sorting with a comparator | rules for a results table | contradicting rules crash the sort | [[LNG-15.03]] |
| Greedy with exchange | meetings for one room | with different values of meetings it fails | [[GRD-01.06]] |
| Sweep line | a diary read from left to right | same-time entries need an order | [[SRT-02.05]] |

### Graphs and trees

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| Graph | towns and roads | roads need no place on a map | [[GR-01.01]] |
| BFS | ripples in a pond | all edges must have length 1 | [[GR-02.04]] |
| DFS | a cave with a rope | the first way found is rarely the shortest | [[GR-02.01]] |
| Dijkstra | fire along fuses | no fuse burns backwards: no negative edges | [[GR-04.01]] |
| Bellman–Ford | news in rounds | with a negative cycle the news never settles | [[GR-04.03]] |
| Floyd–Warshall | one more transfer airport each time | the airport must be the outer loop | [[GR-04.04]] |
| Union–find | clubs with presidents | clubs merge but do not split | [[DS-06.01]] |
| Kruskal | the cheapest road network | cheap in total, not short between two towns | [[GR-05.01]] |
| Topological order | getting dressed | no order exists if there is a cycle | [[GR-06.01]] |
| Rooted tree | a family tree with one parent each | you may choose the root yourself | [[TR-01.02]] |
| Binary lifting | express lifts for 1, 2, 4, 8 floors | the lifts only go up | [[TR-03.01]] |
| Strong components | districts of one-way streets | between districts there is no way back | [[GR-07.01]] |
| Bridge | the only bridge of a region | a double edge is no bridge | [[GR-08.03]] |
| Flow and cut | water in pipes | whole litres are enough if capacities are whole | [[GR-10.03]] |
| Bipartite matching | pairs of dancers | a pair may be broken up again later | [[GR-10.04]] |
| Heavy-light split | motorways and side roads | "heavy" means many vertices, not weight | [[TR-07.01]] |
| Centroid split | a capital that balances the country | the centroid tree is not the old tree | [[TR-08.02]] |

### Range structures

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| Segment tree | managers who know their team's total | works only for values that can be joined | [[DS-08.01]] |
| Lazy marks | a sticky note "+5 for all" | the manager's own total must be right already | [[DS-09.01]] |
| Fenwick tree | paying with coins 8, 4, 1 | taking away needs subtraction | [[DS-07.02]] |
| Sparse table | two overlapping spotlights | overlap is fine for min, wrong for sums | [[DS-07.01]] |
| Square-root split | chapters of a book | updates need the chapter's summary rebuilt | [[DS-11.01]] |
| Mo's algorithm | a cleaner who plans the rooms | all questions must be known before | [[DS-11.04]] |
| Heap | the queue in an emergency room | only the most urgent case is easy to find | [[DS-04.01]] |
| Monotonic stack | short people behind a tall one | a hidden person must never matter again | [[DS-12.01]] |
| Persistent structure | a version history | old versions cost memory for each change | [[DS-13.01]] |
| Treap | a search tree with lottery tickets | balance is likely, not certain | [[DS-15.01]] |

### Numbers and counting

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| Modular arithmetic | a clock | division does not work on every clock | [[NT-03.01]] |
| Modular inverse | an undo button on the clock | the button exists only if the gcd is 1 | [[NT-03.05]] |
| gcd | the largest square tile | for more than two numbers the picture gets hard | [[MTH-01.06]] |
| Sieve | crossing out on a number sheet | needs memory for the whole sheet | [[NT-02.01]] |
| Pigeonhole | socks in the dark | says that a pair exists, not which | [[CMB-01.07]] |
| Inclusion–exclusion | guests with tea or coffee | with 30 drinks there are `2³⁰` groups | [[CMB-02.03]] |
| Expected value | the average bill | no single bill has to be average | [[PRB-01.06]] |
| Invariant | money in a closed room | someone has to find the right quantity | [[MTH-04.01]] |
| Monovariant | sand in an hourglass | must fall by whole steps, not ever smaller ones | [[ADH-08.01]] |
| Matrix power | one recipe, applied many times | the recipe must be linear | [[ALG-01.01]] |
| Convolution, FFT | sums of two dice | rounding errors, or a special prime | [[ALG-04.02]] |
| Generating function | a clothesline for a sequence | you never put a number in for `x` | [[ALG-05.01]] |

### Strings, shapes and games

| Idea | Picture | Where it breaks | Topic |
| --- | --- | --- | --- |
| String hash | fingerprints | two texts can share a print | [[STR-02.01]] |
| KMP | a stencil that slides on | the pattern is prepared first | [[STR-02.03]] |
| Trie | contact search on a phone | each letter costs memory | [[STR-03.01]] |
| Convex hull | a rubber band round nails | nails lying on the band need a decision | [[GEO-02.01]] |
| Convex hull trick | the cheapest phone tariff | costs must be straight lines | [[DP-08.01]] |
| Nim and lost positions | thinking back from the end | the game must end | [[GAM-01.01]] |
| Grundy value | a disguise as a Nim heap | both players need the same moves | [[GAM-02.01]] |

> [!pause] Test yourself
> Which of these pictures warns you when a sparse table is used for sums?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The two overlapping spotlights. Where they overlap, an actor is lit twice. For a minimum that does no harm; in a sum the element counts twice. For sums use odometer readings (prefix sums).
>
> </details>

> [!watch] Proving with a picture
> "Water flows that way" is no proof. The picture gives you the sentence; the article gives you the reason.
