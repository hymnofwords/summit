## The 60-second version

- **When a set is the state.** With about 20 items or fewer, store one value for each subset.
- **Whose turn** is often the number of bits set.
- **Order matters through the last item:** `dp[mask][last]` gives the travelling salesman.
- **Pairing:** always match the lowest free item.
- **Groups:** loop `g = (g - 1) & mask`, total `3^n`.
- **All submask sums:** one bit per pass, `n 2^n`.
- **Grids with a narrow side:** sweep cell by cell and keep the frontier in a mask.

## Use this when

- The limit says `n ≤ 20`, or a grid has width about 12 or less.
- The future depends on which items are used, not on the order.
- You would otherwise try all orders or all groupings.
- A few special items inside a large graph can be turned into a small problem first.

It is the wrong tool when `n` is large, when items repeat many times, or when a polynomial greedy or matching method fits.

## When you're stuck on a problem like this

1. Look at the limits. A tiny number is the hint: which number is it?
2. Ask what the future needs to know. A set? A set and a position?
3. Decide the order in which items are placed, so that no case is counted twice.
4. Check the size: `2^n` times the work per state.
5. Write a brute force over orders and compare on tiny inputs.

## Cheat card

| task | state | move | cost |
|:---|:---|:---|:---|
| assignment | used jobs | next person takes a free job | `2^n n` |
| salesman | set and last | step to a new town | `2^n n^2` |
| lift rides | set, value is a pair | add a person last | `2^n n` |
| pairing | paired set | lowest free takes a partner | `2^n n` |
| grouping | set | carve off a submask | `3^n` |
| submask sums | mask, one bit a time | add the half without the bit | `n 2^n` |
| set cover | covered set | union with a candidate | `2^m n` |
| tiling | frontier mask | cover one cell | `h w 2^w` |

Numbers to keep: `2^20` is about a million, `3^16` about 43 million, `20 x 2^20` about 21 million.

Three bugs to check first: a bit test without brackets, a sentinel that overflows when added to, and a submask loop whose condition never stops.

### Practice assignment · Six problems

Work in order. Open `learn/work/DP-04/Practice`, write your solution in `01.cpp` through `06.cpp`, and run `node check.mjs 01` from that folder. Test on the samples, then on your own cases, before opening any hint.

#### Task 01 · Seating plan

Each of `n` people must get a different seat, and each person accepts only some seats. Count the complete seating plans modulo `1,000,000,007`.

**Input.** The first line has `n` (`1 ≤ n ≤ 20`). Then `n` lines of `n` characters follow. Character `j` of line `i` is `1` if person `i` accepts seat `j`, and `0` if not.

**Output.** The number of plans modulo `1,000,000,007`.

**Sample input**

```input
3
110
011
101

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint</summary>

The person who chooses next is the number of seats already taken. A table over sets of seats counts the ways.

</details>

<details class="spoiler">
<summary>More test cases</summary>

Try one person, a table of all ones, a person who accepts nothing, and `n = 20` with all ones, where the count is `20!` modulo the prime.

**Test 1** — One person, one seat refused

```input
1
0

```

```output
0
```

**Test 2** — Everyone accepts everything

```input
2
11
11

```

```output
2
```

**Test 3** — One person accepts seat 1 only

```input
3
100
100
111

```

```output
0
```

**Test 4** — Each refuses one seat

```input
4
0111
1011
1101
1110

```

```output
9
```

**Test 5** — Eight flexible people

```input
8
11111111
11111111
11111111
11111111
11111111
11111111
11111111
11111111

```

```output
40320
```

</details>

<details class="spoiler">
<summary>Task 02 · One before the other</summary>

A courier starts at town `0` and must visit every town exactly once. The trip ends at the last town visited, without returning. Town `a` must be visited before town `b`. Find the length of the shortest such trip.

**Input.** The first line has `n`, `a` and `b` (`3 ≤ n ≤ 16`, `1 ≤ a, b < n`, `a ≠ b`). Then `n` lines of `n` distances follow; the number in row `i`, column `j` is the length from `i` to `j`, between `1` and `10^9`, and `0` on the diagonal.

**Output.** The shortest length.

**Sample input**

```input
4 1 2
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0

```

**Sample output**

```output
65
```

<details class="spoiler">
<summary>Hint</summary>

The state is the visited set and the current town. The rule "a before b" is one test when you try to step into `b`.

</details>

<details class="spoiler">
<summary>More test cases</summary>

Try swapping `a` and `b`; the answer can change. Try distances near `10^9`, where 32-bit integers overflow.

**Test 1** — Same towns, order reversed

```input
4 2 1
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0

```

```output
70
```

**Test 2** — Five towns

```input
5 3 4
0 6 9 1 8
4 0 1 3 2
6 8 0 4 7
9 2 4 0 1
4 7 5 3 0

```

```output
10
```

**Test 3** — Seven towns

```input
7 4 2
0 98 10 18 80 80 57
17 0 17 1 1 27 100
28 22 0 22 38 41 26
70 87 81 0 27 24 89
26 50 39 3 0 47 54
22 19 34 9 43 0 39
78 76 1 77 87 91 0

```

```output
117
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Fair shares</summary>

`n` parcels with weights `w` are shared among `k` drivers. A driver may get any set of parcels, including none. Make the load of the busiest driver as small as possible.

**Input.** The first line has `n` and `k` (`1 ≤ n ≤ 15`, `1 ≤ k ≤ 15`). The second line has `n` weights from `1` to `10^9`.

**Output.** The smallest possible largest load.

**Sample input**

```input
5 2
3 3 2 2 2

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint</summary>

First find the weight of every subset. Then add drivers one at a time: the new driver takes a submask.

</details>

<details class="spoiler">
<summary>More test cases</summary>

Try `k = 1`, `k` larger than `n`, and weights where the heaviest-first rule fails, such as `3 3 2 2 2` with two drivers.

**Test 1** — One parcel, many drivers

```input
1 3
7

```

```output
7
```

**Test 2** — As many drivers as parcels

```input
4 4
5 9 2 6

```

```output
9
```

**Test 3** — One driver

```input
6 1
1 2 3 4 5 6

```

```output
21
```

**Test 4** — Where greedy fails

```input
7 3
8 7 6 5 4 3 2

```

```output
12
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Meeting in pairs</summary>

`n` people stand on a street grid. They split into pairs, and each pair meets by walking, using the sum of the horizontal and vertical distance between them. Find the smallest total walking distance.

**Input.** The first line has `n`, which is even (`2 ≤ n ≤ 20`). Then `n` lines each hold `x` and `y` with `-10^9 ≤ x, y ≤ 10^9`.

**Output.** The smallest total.

**Sample input**

```input
4
0 0
0 3
4 0
4 3

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint</summary>

Always pair the lowest person who is still alone. A table over sets of paired people is enough.

</details>

<details class="spoiler">
<summary>More test cases</summary>

Try four points where the closest pair is the wrong first choice, such as `0, 10, 11, 21` on a line.

**Test 1** — Two people

```input
2
-5 -5
5 5

```

```output
20
```

**Test 2** — The closest pair is a trap

```input
4
0 0
10 0
11 0
21 0

```

```output
20
```

**Test 3** — Six people

```input
6
0 -3
1 1
4 5
3 0
2 -3
-3 4

```

```output
13
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · No common feature</summary>

Each of `n` devices has a set of features, written as a number whose bits are the features. Count the pairs of devices that share no feature.

**Input.** The first line has `n` (`1 ≤ n ≤ 100,000`). The second line has `n` numbers from `0` to `1,048,575`.

**Output.** The number of pairs `i < j` with `v_i AND v_j = 0`.

**Sample input**

```input
4
1 2 3 4

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint</summary>

For a device `v`, its partners are the devices whose features lie inside the complement of `v`. Sum over subsets gives that count for every mask.

</details>

<details class="spoiler">
<summary>More test cases</summary>

Try many zeros: every pair of zeros counts, and the answer can exceed 32 bits. Try one device.

**Test 1** — One device

```input
1
0

```

```output
0
```

**Test 2** — All without features

```input
3
0 0 0

```

```output
3
```

**Test 3** — A device with every feature

```input
5
1048575 0 5 10 15

```

```output
5
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Tiles and squares</summary>

A floor has free cells `.` and blocked cells `#`. Cover every free cell exactly once, using `1 by 2` tiles in either direction and `1 by 1` squares. Count the ways modulo `1,000,000,007`.

**Input.** The first line has `h` and `w` (`1 ≤ h ≤ 100`, `1 ≤ w ≤ 12`). Then `h` lines of `w` characters.

**Output.** The number of ways modulo `1,000,000,007`.

**Sample input**

```input
2 2
..
..

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint</summary>

Go cell by cell with a mask of the frontier. Besides the two tile moves there is now a third: leave a square on this cell.

</details>

<details class="spoiler">
<summary>More test cases</summary>

Try a single cell, a `2 by 2` floor (7 ways), a floor with all cells blocked (1 way) and width 12.

**Test 1** — A single cell

```input
1 1
.

```

```output
1
```

**Test 2** — Two rows of three

```input
2 3
...
...

```

```output
22
```

**Test 3** — A blocked centre

```input
3 3
...
.#.
...

```

```output
47
```

**Test 4** — Four by four

```input
4 4
....
....
....
....

```

```output
10012
```

</details>

</details>

### Where to return if you get stuck

| task | lesson |
|:---|:---|
| 1 | [[DP-04.01]] |
| 2 | [[DP-04.02]] |
| 3 | [[DP-04.06]] |
| 4 | [[DP-04.04]] |
| 5 | [[DP-04.07]] |
| 6 | [[DP-04.09]] |

Lessons [[DP-04.03]], [[DP-04.05]] and [[DP-04.08]] cover the pair value, Hamiltonian paths and set cover. Rebuild each of those from memory once: write the state, the start, one move and the cost on paper before opening the code.

Before moving on, say aloud what the state of each task is and why the past beyond that state cannot matter. If you can do that for all six, you have the idea of this topic, and the code is the easy part.

After a wrong answer, do not stare at the whole program. Print the table for the smallest input that fails and compare it with a table filled by hand. In a bitmask program the first wrong entry is nearly always in a small mask, with two or three items, where hand work takes a minute. Check the start value, then one move, then the line that reads the answer. Most errors live in one of those three places.

A second habit helps: print masks in binary with `bitset`, so that you can see which items each state holds. A list of decimal numbers hides the mistake; a column of bits shows it.
