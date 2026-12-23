## The 60-second version

A **stack** removes the newest item. A **queue** removes the oldest. Push `1, 2, 3` in that order. The stack gives you `3` first, while the queue gives you `1`. Choose by asking which item your next step needs.

- **LIFO and FIFO** ([[DS-03.01]]). A stack has `push`, `top`, `pop`, `empty`. A queue has `push`, `front`, `pop`, `empty`. A deque works at both ends. In C++ `pop()` returns nothing, so read `top()` or `front()` first, and check `empty()` before every read. A queue in an array is a ring: the next free cell is `(head + size) % capacity`.
- **Bracket matching** ([[DS-03.02]]). Push openers. On a closer, the stack must be non-empty and its top must be the same kind; then pop. At the end the stack must be empty. Push positions to learn partners; the largest stack size is the nesting depth. A postfix calculator pushes numbers and, on an operator, pops the right operand first and then the left.
- **Undo** ([[DS-03.03]]). Keep a stack of records that say what was done and carry enough to reverse it (an erased letter must be stored). Undo moves a record to a second stack, redo moves it back, and any new real change clears the redo stack. Do not record a change that did nothing.
- **Processing in order** ([[DS-03.04]]). Queue the customers who have arrived, jump the clock when nobody waits, serve the front. Round robin: run the front job for one slice and push it to the back if not finished. Search by layers: mark a value when you push it, and the first visit is the fewest steps.
- **Monotonic stack** ([[DS-03.05]]). Keep positions still waiting for a bigger value, with values that never increase. A new value pops everything smaller, and each popped position has found its answer. Each position is pushed once and popped at most once, so the scan is `O(n)`. Pop on `>=` or `>` according to how ties count.
- **A stack with a max** ([[DS-03.06]]). Store with each item the maximum at or below it. A queue with a minimum uses two such stacks: push to one, pop from the other, and move everything over only when the second is empty. Each item moves once, so the cost is `O(1)` amortised.

## Use this when

**You are on Ladder days 165 to 169.** These days are the stacks and queues block. Use the four tasks below on day 169, and for each one write down which idea it needs before you code.

**A statement says "nested", "matching", "balanced", "innermost" or "the most recent one that is still open".** Use a stack ([[DS-03.02]]).

**A statement has "undo", "go back", "previous page" or "take the last action back".** Use two stacks of records ([[DS-03.03]]).

**A statement says "in the order of arrival", "first come first served" or "take turns".** Use a queue ([[DS-03.04]]).

**A statement asks, for each element, about the nearest larger or smaller one on a side, or about the widest stretch where an element is the biggest.** Use a monotonic stack ([[DS-03.05]]).

**A statement asks for the maximum or minimum of a structure that changes at one end, or of the items in a queue.** Store the answer with each item ([[DS-03.06]]).

**Not this article:**
- Picking the largest or smallest of a changing set with removals from anywhere: heaps and ordered sets ([[DS-04]], [[DS-15]]).
- Searching a graph by layers: [[GR-02]].
- The full monotonic stack and queue topic, with a deque for windows: [[DS-12]].
- Prefix sums and range queries: [[DS-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is the order newest first or oldest first?** Write three items on paper and decide which comes out first ([[DS-03.01]]).
2. **Do you read before you pop?** `pop()` returns nothing, and `top()` on an empty stack is undefined ([[DS-03.01]]).
3. **Is the empty case checked in the same condition?** Test `empty()` before looking at the top ([[DS-03.02]]).
4. **After the loop, did you look at what is still on the stack?** Leftover openers or leftover positions are answers too ([[DS-03.02]], [[DS-03.05]]).
5. **Does a new change clear the redo stack, and does a change that did nothing leave no record?** ([[DS-03.03]]).
6. **Does the clock jump when the queue is empty?** An idle moment is the usual missing step ([[DS-03.04]]).
7. **Do ties pop or stay?** Test the smallest input with two equal values ([[DS-03.05]]).
8. **Is every sum, area and time a 64-bit number?** Use `long long`. Area is height times width, and it passes `2 · 10^9` quickly ([[DS-03.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| a stack of ints | `stack<int> s; s.push(x); int t = s.top(); s.pop();` |
| a queue of ints | `queue<int> q; q.push(x); int f = q.front(); q.pop();` |
| a deque | `deque<int> d; d.push_front(x); d.push_back(x); d.pop_front(); d.pop_back();` |
| a stack as a vector | `v.push_back(x); v.back(); v.pop_back();` |
| next cell of a ring | `(head + size) % capacity` |
| closer matches top | `open.find(top) == close.find(c)` |
| next greater to the right | `while (!st.empty() && a[st.back()] < a[i]) { next[st.back()] = i; st.pop_back(); }` then `st.push_back(i);` |
| width when a bar is popped | `i - (st.empty() ? 0 : st.back() + 1)` |
| stack with max | `push({x, max(x, top.second)})`, read `top.second` |
| queue from two stacks | push `in`; if `out` is empty move all of `in`; pop `out` |

**Sizes to remember.** A stack of `2 · 10^5` values uses under 2 MB. A scan with a monotonic stack makes at most `2n` stack operations. A deque is `O(1)` at both ends but has a bigger constant than a vector.

**The three most common mistakes.** Reading the top of an empty stack. Forgetting what is left on the stack after the loop. Leaving the redo stack alone after a new change.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise bracket matching with the position of the first problem (01), a monotonic stack for the largest rectangle (02), undo and redo with two stacks (03), and a queue that can report its smallest value (04). Plan about an hour and a half for all four. Before you write code, say in a comment which idea you use and why it is fast enough.

**Run your code locally.** Open `learn/work/DS-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Bracket check

Read one line with `n` characters (`1 ≤ n ≤ 2 · 10^5`), each one of `(`, `)`, `[`, `]`, `{`, `}`. Call a prefix hopeless if no characters added after it could make the whole line balanced. If the line is balanced, print `OK`. Otherwise print `BAD i`, where `i` is the length of the shortest hopeless prefix, or `n + 1` if no prefix is hopeless but the line is not balanced (some openers are never closed).

**Sample input**

```input
([)]
```

**Sample output**

```output
BAD 3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Scan from the left with a stack of the openers still waiting ([[DS-03.02]]). A closer is hopeless at once if the stack is empty or its top is a different kind, and then `i` is that position. If the scan ends without that, the line is balanced exactly when the stack is empty; otherwise print `n + 1`. Check `empty()` before reading the top. In the sample, `(` and `[` are pushed, and the `)` at position 3 meets `[` on top, so the answer is `BAD 3`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A balanced line with all three kinds

```input
{[()()]}
```

```output
OK
```

**Test 2** — A closer first

```input
)(
```

```output
BAD 1
```

**Test 3** — Openers left at the end

```input
(()
```

```output
BAD 4
```

**Test 4** — Wrong kind of closer

```input
((]
```

```output
BAD 3
```

</details>

#### 02 · Skyline

Read `n` (`1 ≤ n ≤ 2 · 10^5`), then `n` heights `h_i` (`1 ≤ h_i ≤ 10^9`). There are `n` bars of width 1 side by side. Print the area of the largest rectangle that fits completely under the bars, with its sides along the baseline and a vertical line.

**Sample input**

```input
6
2 1 5 6 2 3
```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 02</summary>

A bar can be the lowest bar of a rectangle spanning from the first lower bar on its left to the first lower bar on its right ([[DS-03.05]]). Keep a stack of positions with increasing heights. When a bar arrives that is not taller than the top, pop the top: the new bar is its right limit and the bar now on top is its left limit (or the start if the stack is empty), so the width is `i − (left limit + 1)`. Add a bar of height 0 at the end so that everything is popped. The area can reach `2 · 10^14`, so use `long long`. In the sample, bars 5 and 6 give width 2 at height 5, which is 10.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One bar of the largest height

```input
1
1000000000
```

```output
1000000000
```

**Test 2** — All bars equal

```input
5
3 3 3 3 3
```

```output
15
```

**Test 3** — Rising bars

```input
5
1 2 3 4 5
```

```output
9
```

**Test 4** — Falling bars

```input
5
5 4 3 2 1
```

```output
9
```

</details>

#### 03 · Notepad

Read `q` (`1 ≤ q ≤ 2 · 10^5`), then `q` commands, one per line. `T c` types the lowercase letter `c` at the end of the text. `B` deletes the last letter (nothing happens when the text is empty). `U` undoes the latest change that is still in effect. `R` redoes the latest change that was undone. Typing or deleting a letter cancels everything that could be redone. `U` with nothing to undo and `R` with nothing to redo do nothing. Print the final text, or `-` if it is empty.

**Sample input**

```input
8
T a
T b
T c
B
U
U
R
T x
```

**Sample output**

```output
abcx
```

<details class="spoiler">
<summary>Hint for 03</summary>

Keep the text and two stacks of records ([[DS-03.03]]). A record says whether a letter was typed or erased, and which letter. Undo pops a record, reverses it (remove the typed letter, or put the erased letter back) and pushes it on the redo stack. Redo does the opposite. Typing, or deleting from a non-empty text, pushes a record and clears the redo stack. Deleting from an empty text records nothing. In the sample, the `c` is typed, erased, brought back by an undo, removed by a second undo, redone, and the final `x` is typed, which clears the redo stack: the text is `abcx`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Backspace and undo on an empty text

```input
3
B
U
T x
```

```output
x
```

**Test 2** — Undo, then redo

```input
3
T a
U
R
```

```output
a
```

**Test 3** — A new letter cancels the redo

```input
5
T a
T b
U
T c
R
```

```output
ac
```

**Test 4** — Undo all the way back to empty

```input
6
T a
T b
B
U
U
U
```

```output
-
```

</details>

#### 04 · Queue minimum

Read `q` (`1 ≤ q ≤ 4 · 10^4`), then `q` commands. `1 x` adds the number `x` (`1 ≤ x ≤ 10^9`) at the back of a queue. `2` removes the number at the front (nothing happens if the queue is empty). `3` asks for the smallest number in the queue: print it, or print `-1` if the queue is empty. Every command `3` prints one line, in order.

**Sample input**

```input
8
1 5
1 2
1 8
3
2
3
1 1
3
```

**Sample output**

```output
2
2
1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Build the queue from two stacks, each item carrying the smallest value at or below it ([[DS-03.06]]). Push to the `in` stack. To remove, if the `out` stack is empty, move every item of `in` over, one by one, and then pop `out`. The answer to a `3` command is the smaller of the two top stickers (skip a stack that is empty). Each item moves once, so the whole run is linear. Another way is a deque of candidates in non-decreasing order. In the sample, after 5, 2 and 8 the smallest is 2, after the front 5 leaves it is still 2, and after 1 arrives it is 1.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Asking an empty queue

```input
1
3
```

```output
-1
```

**Test 2** — Emptied by a removal

```input
3
1 4
2
3
```

```output
-1
```

**Test 3** — Equal values

```input
5
1 7
1 7
2
3
2
```

```output
7
```

**Test 4** — The smallest leaves

```input
6
1 3
1 1
2
3
2
3
```

```output
1
-1
```

</details>
