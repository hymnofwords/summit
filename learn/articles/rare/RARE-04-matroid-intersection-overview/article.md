## The 60-second version

Sometimes one set of items must obey **two** rules at once. Each rule alone would let you choose greedily. Together they do not: greedy can stop with as little as half of the best set.

Matroid intersection repairs this. It keeps a set both rules accept, and looks for a chain of swaps that adds one more item. The chain alternates: take an item, give one up, take another. When no chain exists, the search hands you a proof that the set is largest.

The classic pairs of rules are "no loop" with "at most one per group", and "at most one per row" with "at most one per column". The second is bipartite matching.

## Use this when

- There is **one** collection of items and **two** separate rules on the chosen set.
- Each rule alone is a matroid: forest, limits per group, independent vectors, or removal that keeps a graph connected.
- You want the largest set, or with the weighted form the most valuable one.
- There are at most a few hundred items, or the rules have structure that speeds up the swaps.

It does not apply to three such rules, or to a rule such as a total budget. If one rule is enough, sort and use greedy. If both rules are "one per group", use matching or flow instead.

### One-minute example

Three cables are on offer: `a` joins 1 and 2 and is red, `b` joins 2 and 3 and is red, `c` joins 1 and 2 and is blue. The chosen cables must form no loop, and each colour may be used once. Choose as many as you can.

Greedy takes `a`. Now `b` is forbidden, because red is used up. And `c` is forbidden, because it closes a loop with `a`. So greedy stops at one cable. Yet `b` and `c` together obey both rules.

The chain of swaps finds this:

1. The loop rule alone would accept `b`. So start there.
2. The colour rule objects to `b`, but only because of `a`. So give up `a`.
3. Without `a`, the loop rule allows `c`. And the colour rule accepted `c` from the start. So the chain ends here.

Take `b`, give up `a`, take `c`: two in, one out. The set has grown by one, and both rules are kept.

### What makes a rule a matroid

Both rules pass one test: **if a small allowed set and a larger allowed set are given, some item of the larger one can always be added to the smaller one.** For loops: the larger forest joins more places, so one of its cables connects two parts that are separate in the smaller one. For colours: the larger set uses more colours, so one of them is still free in the smaller.

A total budget fails. With 10 to spend, the set with one item of price 10 is allowed, and so is the set with two items of price 5. But neither of the two can be added to the first. So test a new rule on such small cases before you rely on this method.

Do not only test the exchange rule in your head. For five or six items a program can go through all pairs of allowed sets in a moment. If it finds a pair where nothing can be added, you hold a counterexample, and you have saved yourself an hour with the wrong method. Keep that little program. It works for every rule, because it only needs the test function that you must write anyway.

Write it before the main routine, not after the first wrong answer.

### Recognition clues

| Statement says | Rule |
|---|---|
| "no cycles", "a spanning tree" | forest |
| "at most two of each kind" | limit per group |
| "no subset has XOR zero" | independent vectors |
| "after removing them the network stays connected" | removable set |

## When you're stuck on a problem like this

Write each restriction as a sentence about the chosen set. For each sentence ask three questions. Is the empty set fine? Is every part of a good set still good? Can a smaller good set always borrow an item from a larger one? Three times yes means that sentence is a matroid.

If exactly two sentences pass, write one test function for each and call the general routine. There is no graph to design. The routine finds the swaps by asking your tests.

If the answer is wrong, compare with every subset on tiny inputs. Then check in this order: which test builds arcs out of chosen items, whether all starts enter the queue, whether the search is breadth first, and whether the whole path is flipped.

## Cheat card

| Idea | Rule |
|---|---|
| Set S | Accepted by both tests, starts empty |
| Arc from chosen y to spare x | Test 1 accepts S with y replaced by x |
| Arc from spare x to chosen y | Test 2 accepts S with y replaced by x |
| Start / finish | Spare x that test 1 / test 2 accepts added to S |
| Step | Shortest path from a start to a finish; flip it |
| Stop | No path; then S is largest |
| Certificate | Reached items B: rank one of the rest plus rank two of B equals the size |
| Cost | $O(r^2 n)$ oracle calls, r the answer size |
| Weighted | Cheapest path, spare $-w$, chosen $+w$, then fewest items |
| Never | Three matroids, or a rule that fails the exchange test |

### Book shelf

No book in the library teaches this topic. The theorem is due to Edmonds, and the weighted form to Frank among others. The lesson proves the unweighted method from the beginning and states the weighted theorem. For the one-matroid case, return to [[GRD-03.04|matroids and greedy]].

### Practice assignment

Each task is a different pair of rules for the same routine. Task 01 changes the first rule. Task 02 changes the limits in the second. Task 03 asks you to find a rule that is not in the lesson.

#### Task 01: Jars with separate flavours

A shop has $n$ jars. Jar $i$ sits on shelf $s_i$ and has flavour code $c_i$. You may take at most one jar from a shelf. A group of jars is **muddy** when the XOR of its codes is 0. Take as many jars as possible with no muddy group among them.

**Constraints.** $1 \le n \le 100$, $0 \le s_i < 100$, $0 \le c_i < 2^{30}$.

**Input.** $n$, then $n$ lines `s c`.

**Sample input**

```input
4
0 1
0 2
1 1
1 3
```

**Sample output**

```output
2
```

Jars with codes 1 and 2 cannot both come from shelf 0, but one of them joins a jar from shelf 1.

<details class="spoiler">
<summary>A hint for task 01</summary>

A set of codes with no muddy group is one you can insert into an XOR basis without any code reducing to zero.

</details>

<details class="spoiler">
<summary>More cases for task 01</summary>

```input
1
0 0
```

```output
0
```

```input
3
0 5
1 5
2 5
```

```output
1
```

```input
5
0 3
0 1
1 2
1 1
2 3
```

```output
2
```

</details>

<details class="spoiler">
<summary>Task 02: Contractor limits</summary>

There are $n$ sites and $m$ offered cables. Cable $i$ joins $u_i$ and $v_i$ and belongs to contractor $g_i$. Contractor $g$ may build at most $\text{limit}_g$ cables. Build as many cables as possible with no loop.

**Constraints.** $1 \le n \le 100$, $0 \le m \le 150$, $1 \le k \le 100$, $0 \le g_i < k$, $0 \le \text{limit}_g \le 150$. A cable with both ends equal is a loop.

**Input.** `n m k`, then $m$ lines `u v g`, then $k$ limits.

**Sample input**

```input
5 6 4
0 2 1
4 0 0
4 2 2
4 1 1
2 1 3
3 1 3
1 1 1 1
```

**Sample output**

```output
4
```

This is the network from the lesson, with a limit of one each.

<details class="spoiler">
<summary>A hint for task 02</summary>

Only one of the two tests depends on the limits. A limit of zero must block every cable of that contractor.

</details>

<details class="spoiler">
<summary>More cases for task 02</summary>

```input
3 3 2
0 1 0
1 2 0
0 2 1
1 0
```

```output
1
```

```input
5 6 4
0 2 1
4 0 0
4 2 2
4 1 1
2 1 3
3 1 3
2 0 1 1
```

```output
3
```

```input
4 5 2
0 1 1
1 2 0
0 1 0
2 3 1
1 3 1
1 2
```

```output
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Cables to remove</summary>

A network already exists. You may remove at most one cable of each contractor. Every two sites that were connected before must stay connected. Remove as many cables as possible.

**Constraints.** $1 \le n \le 100$, $0 \le m \le 100$, $0 \le g_i < 100$. The network need not be connected.

**Input.** `n m`, then $m$ lines `u v g`.

**Sample input**

```input
3 3
0 1 0
1 2 1
2 0 2
```

**Sample output**

```output
1
```

The network is a triangle. Removing any one cable keeps it connected, and removing two does not.

<details class="spoiler">
<summary>A hint for task 03</summary>

Choose the set of **removed** cables. It is allowed when what remains joins as much as before. Is that rule closed under taking fewer removals?

</details>

<details class="spoiler">
<summary>More cases for task 03</summary>

```input
2 4
0 1 0
0 1 1
0 1 2
0 1 3
```

```output
3
```

```input
4 5
0 1 0
1 2 0
2 3 0
3 0 1
0 2 1
```

```output
2
```

```input
3 6
0 1 0
0 1 1
1 2 1
1 2 2
2 0 2
2 0 0
```

```output
3
```

</details>

</details>

### Where to return if you get stuck

For task 01, return to [[RARE-04.01|the lesson]], at "The precise version". For task 02, reread "Two rules, each of them well behaved" and check-yourself question 8. For task 03, reread the table under "When to think of it".
