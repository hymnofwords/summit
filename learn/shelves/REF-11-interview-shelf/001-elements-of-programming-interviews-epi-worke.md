---
id: REF-11.001
title: "Interview problems: 18 short classics and how to talk about them"
level: L2
book: EPI
pages: [1, 105]
---

*Elements of Programming Interviews* trains a different skill from a contest: solve a small problem **while someone watches**. Speed counts less. Clear speech, clean code and good questions count more. Here are the book's sample problems in our own words.

> [!picture] Cooking with a guest in the kitchen
> The meal matters, and so does what you say while cooking.
>
> | Kitchen | Interview |
> |---|---|
> | "Does anyone have an allergy?" | "Can the array be empty? Are there negative numbers?" |
> | You say why you add salt | You say why you choose a hash map |
> | You taste before serving | You run a small example through your code |
> | Silence makes guests nervous | Silence tells the interviewer nothing |

### Five steps that always fit

1. **Ask.** Size of the input, special values, may you change the input?
2. **Give an example** and the expected result.
3. **Say the slow way first**, with its cost. Then improve it.
4. **Write** short functions with speaking names.
5. **Test aloud**: normal case, empty case, one element, all equal.

### Bits and numbers

**Parity.** Is the number of 1-bits in a 64-bit word odd? Topics: [[LNG-19.10]]

<details class="spoiler">
<summary>Idea for Parity</summary>

Fold the word: `x ^= x >> 32`, then 16, 8, 4, 2, 1. The last bit is the answer. Each fold keeps the parity, because XOR of two bits is their sum modulo 2. For `1011`: fold by 2 gives `10 ⊕ 11 = 01`, fold by 1 gives `0 ⊕ 1 = 1`. Three ones: odd ✓.

</details>

**String to integer and back.** Without library functions, with a minus sign. Topics: [[LNG-11.03]]

<details class="spoiler">
<summary>Idea for String to integer and back</summary>

Reading: `value = value · 10 + (c − '0')`. Writing: take `x % 10` again and again, and reverse at the end. The trap is the smallest `int`, −2147483648: its positive twin does not fit. Collect digits from the negative number instead.

</details>

**Base conversion.** Turn `"615"` in base 7 into base 13. Topics: [[NT-01.03]]

<details class="spoiler">
<summary>Idea for Base conversion</summary>

Go through a normal number: `6·49 + 1·7 + 5 = 306`. Then `306 = 1·169 + 10·13 + 7`, so `"1A7"`.

</details>

### Arrays and strings

**Dutch flag.** Sort an array into smaller, equal, larger than a pivot, in one pass and in place. Topics: [[SRT-01.08]]

<details class="spoiler">
<summary>Idea for Dutch flag</summary>

Three markers cut the array into four zones: smaller, equal, unknown, larger. Look at the first unknown element and swap it into its zone. When you swap with the back, do **not** move on: the element that came back is still unknown.

</details>

**Three numbers with a given sum.** May numbers be used twice? Ask. Topics: [[SRC-02.04]]

<details class="spoiler">
<summary>Idea for Three numbers with a given sum</summary>

Sort. For each first number run two pointers from both ends: `O(n²)`.

</details>

**Paint a region.** Recolour all connected cells of the same colour. Topics: [[GR-02.03]]

<details class="spoiler">
<summary>Idea for Paint a region</summary>

BFS or DFS. Change the colour **when you put the cell in the queue**, otherwise a cell enters several times. If the new colour equals the old one, stop at once, or it never ends.

</details>

**Ways through a grid.** From top left to bottom right, only right and down. Topics: [[DP-01.07]] · [[CMB-01.03]]

<details class="spoiler">
<summary>Idea for Ways through a grid</summary>

`ways[r][c] = ways[r − 1][c] + ways[r][c − 1]`, one row of memory is enough. Or `C(r + c, r)` for `r` steps down and `c` right: 5 × 5 cells give `C(8, 4) = 70`.

</details>

**Letter from a magazine.** Can you cut the text of a letter out of a magazine? Topics: [[LNG-10.04]]

<details class="spoiler">
<summary>Idea for Letter from a magazine</summary>

Count the letters of the letter, then subtract while reading the magazine. Stop as soon as nothing is missing.

</details>

### Lists, stacks, trees

**Cycle in a linked list.** Is there one, and where does it begin? Topics: [[GR-07.07]]

<details class="spoiler">
<summary>Idea for Cycle in a linked list</summary>

A slow and a fast pointer. If they meet, put one back at the start and move both by one step. They meet at the entry.

</details>

**Stack with maximum.** Push, pop and max, each in `O(1)`. Topics: [[DS-03.06]]

<details class="spoiler">
<summary>Idea for Stack with maximum</summary>

Store with each element the largest value up to there.

</details>

**Print a tree level by level.** One line per depth. Topics: [[TR-01.06]] · [[GR-02.04]]

<details class="spoiler">
<summary>Idea for Print a tree level by level</summary>

BFS. At the start of a round note the size of the queue. That many vertices belong to this line.

</details>

**Is a binary tree balanced?.** At every vertex the heights of both sides differ by at most 1. Topics: [[TR-01.06]]

<details class="spoiler">
<summary>Idea for Is a binary tree balanced?</summary>

One function returns the height, or −1 for "not balanced below". So each vertex is visited once, instead of computing heights again at each level.

</details>

**Is it a search tree?.** Check the order of the keys. Topics: [[DS-04.03]]

<details class="spoiler">
<summary>Idea for Is it a search tree?</summary>

Comparing parent and child is not enough. Hand down an allowed range: left of 19 all must be below 19, at every depth. Or walk in order and check that the keys rise.

</details>

### Searching and merging

**Merge many sorted files.** 500 files that do not fit in memory together. Topics: [[DS-04.01]] · [[SRC-02.03]]

<details class="spoiler">
<summary>Idea for Merge many sorted files</summary>

A heap with the front element of each file. Take the smallest, load the next from the same file. Cost: `O(n log k)` with `k = 500`, and only `k` elements in memory.

</details>

**First occurrence.** First position of `x` in a sorted array. Topics: [[SRC-03.02]]

<details class="spoiler">
<summary>Idea for First occurrence</summary>

`lower_bound`, then check that the element there is really `x`.

</details>

**Common elements of two sorted arrays.** Each once. Topics: [[SRC-02.03]]

<details class="spoiler">
<summary>Idea for Common elements of two sorted arrays</summary>

Two pointers. If one array is much shorter, search each of its elements in the longer one.

</details>

**Busy calendar.** What is the largest number of events at the same time? Topics: [[SRT-02.05]]

<details class="spoiler">
<summary>Idea for Busy calendar</summary>

Starts and ends as `+1` and `−1`, sorted by time. Decide what happens at equal times: does an event that ends at 3 overlap one that starts at 3? Ask.

</details>

**All subsets.** Print the power set. Topics: [[SRC-01.04]]

<details class="spoiler">
<summary>Idea for All subsets</summary>

Bitmask from 0 to `2ⁿ − 1`, or recursion with "take or leave". Say aloud that the output alone has `2ⁿ` sets, so nothing can be faster.

</details>

> [!pause] What would you ask first?
> "Write a function that finds the most frequent word in a file."
>
> <details class="answer">
> <summary>Answer</summary>
>
> What counts as a word (capitals, punctuation)? How large is the file, does it fit in memory? What about a tie? Only then: a hash map with counts, and one pass for the maximum.
>
> </details>

> [!watch] Going silent
> You think for five minutes and present a perfect solution. The other person could not see any of your thinking. Say half-finished thoughts as well: "A hash map would give me counts, but then I lose the order."

> [!watch] Coding before agreeing
> You write 40 lines for `n = 10⁹`, and then hear that `n` is at most 100. Settle the limits first.
