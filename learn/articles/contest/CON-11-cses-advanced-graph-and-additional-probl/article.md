## The 60-second version

Blocks 135 to 138 cover days 1356 to 1397: the last CSES advanced graph problems, the CSES additional problems, and Codeforces practice rated 2100 to 2500, partly with tags hidden.

- **Draw the second map.** Say what one state is and what one move is before you pick an algorithm.
- **Turn the question around.** If a guessed answer is easy to check and the check is monotone, search on the answer.
- **Attack your own idea** with a tiny case before writing code.
- **Count the states.** The limits decide which drawing you can afford.

The full lesson is [[CON-11.01]].

## Use this when

- You are on Ladder days 1356 to 1397.
- A statement is plainly about a graph, yet the obvious search gives wrong answers.
- You are practising Div. 1 problems without tags.
- You want one worked example of searching on the answer with a graph check.
- You are planning a day around two hard problems.

**Not this article:**

- The sweep method and the Ladder's notes such as redo and stretch: [[CON-06.01]].
- Recognising a problem with no label: [[CON-10.01]].
- Individual graph algorithms: [[GR-03]], [[GR-04]], [[GR-07]] and [[GR-10]].

## When you're stuck on a problem like this

Walk down the list and stop at the first line that helps.

1. **Have you written what one state is?** If the future depends on more than the place, add it.
2. **Have you written when a move is allowed and what it costs?**
3. **Multiply states and moves.** If the product is too large, find which part of the state can be dropped or compressed.
4. **Is the goal a smallest largest value or a largest smallest value?** Try a threshold.
5. **Do things disappear over time?** Read the list backwards.
6. **Are there many questions about one map?** Look for something computed once.
7. **Has the box run out?** One hint, fifteen more minutes, then the editorial, closed before you code.

### A map of the graph tools

The table says where to read again when a kind of question stalls you. Open it only after your own first attempt.

| Question in the statement | Read first | Later or deeper |
|:---|:---|:---|
| fewest moves | [[GR-02]] | [[GR-03]] |
| cheapest route with weights | [[GR-04]] | [[GR-12]] |
| joining and splitting over time | [[DS-06]] | [[DS-14]] |
| order with prerequisites or one-way loops | [[GR-06]] | [[GR-07]] |
| what one road or town failing breaks | [[GR-08]] | [[GR-14]] |
| assigning one thing to another | [[GR-10]] | [[GR-13]] |

### A script for one hard graph problem

Spend the first five minutes on the statement and the limits. Spend the next ten drawing two or three tiny maps, including one with a self loop, one with two roads between the same towns and one where the goal cannot be reached. Write your state and move in one line each. Name the candidate and find a map that could defeat it. Only then write code.

While coding, keep the check in its own function. It can be tested alone, and most bugs live there. After the sample passes, run your program against a brute force on random maps with at most seven towns. Small maps are enough: nearly every wrong idea fails on one of them.

### What to write in the log

One line is enough if it is the right line. Record the state you should have chosen and the words in the statement that pointed to it. "The last road colour matters, because the rule mentions consecutive roads" helps next month. "Hard graph problem" does not.

### If the block falls behind

Do not carry a long problem into the next day. Give it a date, keep the order of the list and use the review days. When choosing what to return to, take the marked redos first, then the problems whose state you failed to name. A problem lost to a typing slip needs less attention than one where the second map never appeared.

### Planning a day of two problems

Here is one plan, offered as an example. Read both statements first and write the limits of each. Start with the one whose limits say more. Give it one box. If it is not moving, leave a note about where you are and start the second. A short walk between the two often supplies the missing idea for the first. Keep the last half hour for the log and for rebuilding any solution that needed help.

### A second look before submitting

Run through four cases that graph programs often miss: a single town, a goal that cannot be reached, a road from a town to itself, and two roads between the same pair. Check that sums of lengths use a 64-bit type and that every array is sized by the number of states, not the number of towns.

## Cheat card

- **Blocks:** 135 to 138, days 1356 to 1397.
- **Calendar:** 25 study days, 6 contests, 5 review days, 5 checkpoint days, 1 rest day.
- **Named work:** 45 CSES problems and 19 Codeforces problems.
- **Box:** 60 to 75 minutes in this phase.
- **Order:** state, move, size, goal, guess and check, small breaking case, code, brute force, log.
- **Three common bugs:** too small a state; binary search on a test that is not monotone; choosing a route before using a bonus.

![Two routes run from town 1 to town 4, one with prices 5 and 6 and one with prices 2 and 9.](img/toll.svg)

### Practice assignment · Three programs

Each task uses one skill from the lesson: adding to the state, turning time around, and searching on the answer. All three are original. Try task 01 first. The other two are folded so that you do not see them early.

#### 01 · Never the same colour twice

Towns are joined by one-way roads, each coloured `R` or `B`. You may never walk two roads of the same colour in a row. Print the smallest number of roads from town 1 to town `n`, or `-1`.

**Input.** `n` and `m`, then `m` lines `a b c`.

**Limits.** `1 ≤ n ≤ 200 000`, `0 ≤ m ≤ 200 000`.

**Sample**

```input
4 4
1 2 R
2 4 R
2 3 B
3 4 R
```

```output
3
```

The short route uses two red roads in a row, so it is not allowed.

<details>
<summary>Hint</summary>

The town alone does not tell you which roads you may take next.

</details>

<details>
<summary>Check yourself on the edges</summary>

Already at the goal:

```input
1 0
```

```output
0
```

No way through:

```input
3 2
1 2 R
2 3 R
```

```output
-1
```

</details>

<details>
<summary>Task 02 · The closing order</summary>

Two-way roads close one at a time. Print the number of the closure after which town 1 and town `n` are first cut off, or `0` if they were never connected.

**Input.** `n` and `m`, then `m` roads `a b`, then the numbers of the roads in closing order.

**Limits.** `2 ≤ n ≤ 200 000`, `0 ≤ m ≤ 200 000`.

**Sample**

```input
3 3
1 2
2 3
1 3
3 1 2
```

```output
2
```

After the first closure town 1 still reaches town 3 through town 2. The second closure cuts it off.

<details>
<summary>Hint</summary>

Removing is awkward. What does the list look like from the end?

</details>

<details>
<summary>Check yourself on the edges</summary>

Never connected:

```input
3 1
1 2
1
```

```output
0
```

</details>

</details>

<details>
<summary>Task 03 · Widest first, then shortest</summary>

Each one-way road has a width and a length. A route's width is its narrowest road. Take the greatest possible width from town 1 to town `n`, and among routes of that width the smallest total length. Print both, or `-1`.

**Input.** `n` and `m`, then `m` lines `a b width length`.

**Limits.** `2 ≤ n ≤ 100 000`, `0 ≤ m ≤ 200 000`, widths and lengths from 1 to `10^9`.

**Sample**

```input
3 3
1 2 5 10
2 3 5 10
1 3 4 1
```

```output
5 20
```

The widest route has width 5. The shorter road to town 3 is too narrow.

<details>
<summary>Hint</summary>

One search that tries to do both at once throws away routes it needs later. Settle the width first.

</details>

<details>
<summary>Check yourself on the edges</summary>

A route that is widest at the start but narrow later:

```input
4 4
1 2 9 1
2 4 2 1
1 3 5 7
3 4 5 7
```

```output
5 14
```

</details>

</details>

### Where to return if you get stuck

- Adding to the state, for task 01: [[CON-11.01]].
- Joining in reverse order, for task 02: [[DS-06]].
- Searching on the answer, for task 03: [[CON-11.01]] and [[SRC-05]].
