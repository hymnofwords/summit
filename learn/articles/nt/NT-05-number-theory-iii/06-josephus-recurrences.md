---
id: NT-05.06
title: "Josephus recurrences"
level: L5
hard: false
prereqs: [NT-05.05]
cues: ["Josephus problem", "every k-th person leaves", "circle elimination", "last survivor", "counting out game", "n up to 10^18 with k small", "recurrence after removal"]
---

> [!story] The counting-out game
> Seven children stand in a circle. Starting from the first, they count "one, two, three", and the third child steps out. Counting continues from the next child. Who is left at the end?
>
> Playing it out is easy for seven. For a circle of a billion billion, the answer must come from arithmetic.

This is the **Josephus problem**. The trick is to see that after one removal, the game is the same game on a smaller circle, merely **renumbered**.

### The picture: renaming the chairs

> [!picture] After someone leaves, start the counting over
> When a child leaves, give the next child number 0 and continue around. The survivor's number in the small circle plus the shift gives the number in the big circle.
>
> | In the game | In the recurrence |
> |---|---|
> | `n` children | circle size |
> | every `k`-th leaves | step `k` |
> | after one leaves, restart at the next | shift by `k` |
> | survivor's chair in the smaller game | `J(n-1)` |
> | survivor's chair in the bigger one | `(J(n-1) + k) mod n` |

![Seven children in a circle with the order in which they leave; child 4 remains.](img/josephus.svg)

### The idea in plain words

**Count from 0.** With one child the survivor is chair 0. With `n` children, the first to leave is chair `(k-1) mod n`. The remaining `n-1` children form a smaller game starting at chair `k mod n`. So map the small answer back by adding `k` modulo `n`.

### A tiny example by hand

> [!pause] Before the table: predict
> With two children and `k = 3`, who survives?

{{trace: NT-05/josephus.trace.md}}

With two, the count "one, two, three" goes first, second, first: child 1 leaves and child 2 survives. The table carries on to 7 children, where child 4 survives.

### The precise version

**Basic recurrence.** `w(1) = 0`; `w(n) = (w(n-1) + k) mod n`. The survivor is `w(n) + 1`. It costs `O(n)`.

**The case** `k = 2`**.** Write `n = 2^a + l` with `0 <= l < 2^a`. The survivor is `2 l + 1`.

**Large** `n`**, small** `k`**.** Remove `n / k` people in one full sweep and recurse on `n - n/k`, then renumber. It costs `O(k log n)`.

{{code: NT-05/josephus.teach.cpp region=solve}}

Rules to remember:

1. **Work 0-based** inside and add 1 at the end.
2. **Guard** `k = 1`**:** the last child survives.
3. **Use** `long long` for `w + k`.
4. **The sweep needs** `n > k`**;** fall back for small `n`.

### Why it works

**In one breath.** After the first removal, renaming the chairs starting at the next one turns the problem into the same problem of size `n - 1`.

**Proof of the basic recurrence.** The first removed chair is `c = (k - 1) mod n`. Rename chair `(c + 1 + j) mod n` as `j`, for `j = 0 .. n-2`. The counting continues from renamed chair 0, so the remaining game is a `(n-1, k)` game, whose survivor is renamed chair `w(n-1)`. Its real chair is `(c + 1 + w(n-1)) mod n = (w(n-1) + k) mod n`.

**The** `k = 2` **form.** For `n = 2^a`, one sweep removes every even number, leaving `2^(a-1)` people with the first still starting, so the survivor is 1. For `n = 2^a + l`, after `l` removals there are `2^a` people and the next to start is chair `2 l + 1`, which therefore wins.

**The sweep.** In one pass, chairs `k, 2k, ..., (n/k) k` leave. The rest form a smaller circle beginning just after the last removed one; `n mod k` chairs remain at the end of the circle. Mapping back: subtract `n mod k`, wrap if negative, else skip the removed chairs by adding one for every `k - 1` survivors.

**Check on the tiny example.** `w(7) = (w(6) + 3) mod 7` with `w(6) = 0` gives 3, child 4. ✓

### What it costs

| method | time | good for |
|:---|:---|:---|
| simulate with a list | `O(n k)` or `O(n^2)` | tiny `n`, full order |
| recurrence | `O(n)` | `n <= 10^7` |
| `k = 2` formula | `O(log n)` | any `n` |
| sweep recurrence | `O(k log n)` | huge `n`, small `k` |

The recursion depth of the sweep is about `k ln(n/k)`, for `k = 100` and `n = 10^18` near 4,000, which is fine.

### Example problem E1: the children

> **Problem.** `n` children, every `k`-th leaves, counting from child 1. Print the survivor.
>
> Limits: `1 ≤ n, k`, with `n ≤ 10^18` when `k` is small, otherwise `n ≤ 10^7`.
>
> Example: `n = 7, k = 3` gives `4`; `n = 41, k = 3` gives `31`.

**Plan.** Choose the method by size.

**Testing.** The program was compared with a list simulation up to 200 children and large steps.

**Contest version.**

{{code: NT-05/josephus.contest.cpp region=snippet}}

### When the whole order is wanted

The recurrence gives only the survivor. For the full order, keep the children in a structure that can find and remove the `t`-th remaining one: a Fenwick tree with a binary descent does each step in `O(log n)`. With `k = 2`, simulating with a queue is linear. For 7 children the order is `3, 6, 2, 7, 5, 1`, then 4 remains.

### Worked example: the k = 2 bit trick

For `k = 2`, the survivor is found by moving the highest bit of `n` to the end. `n = 41 = 101001` in binary; rotate the leading 1 to the right: `010011 = 19`. Check with the formula: `41 = 32 + 9`, so `2 * 9 + 1 = 19`. ✓

### A variant: who leaves at step m?

The `m`-th child to leave comes from the same recurrence started at size `n - m + 1`: at that moment the removed chair is `(k-1) mod (n-m+1)`, and it is mapped up by adding `k` for each larger size. For `n = 7, k = 3, m = 2`: size 6 removes chair 2; map to size 7: `(2 + 3) mod 7 = 5`, child 6. That matches the order above.

### Worked example: who leaves fifth?

Seven children, `k = 3`. The full order of leaving is `3, 6, 2, 7, 5, 1, 4`. Suppose you want only the fifth, without the rest.

When the fifth is about to leave, three children are still in the circle. Among them it is chair `(3 - 1) mod 3 = 2`, counted from 0. Now go back in time. With each step one more child was in the circle, and the renaming is undone by adding `k`:

| children in the circle | chair |
|:---:|:---|
| 3 | 2 |
| 4 | `(2 + 3) mod 4 = 1` |
| 5 | `(1 + 3) mod 5 = 4` |
| 6 | `(4 + 3) mod 6 = 1` |
| 7 | `(1 + 3) mod 7 = 4` |

Chair 4 counted from 0 is child 5. ✓ In general: start with size `n - m + 1` and chair `(k - 1) mod (n - m + 1)`, then climb to size `n`. For `m = n` this is the survivor formula, since size 1 gives chair 0.

### A number line in place of a circle

*Concrete Mathematics* shows another view. Do not remove anyone. Give each child a **new number** whenever it is passed over. Child 1 becomes `n + 1`, child 2 becomes `n + 2`, child 3 leaves, child 4 becomes `n + 3`, and so on. Then exactly the numbers `k, 2k, 3k, …` leave, and the last one to go has the number `k·n`. Calculate back from there to the original number.

Going back leads to a neat rule for any `k`: start with `D = 1`, and repeat `D = ceil(k·D / (k-1))` as long as `D ≤ (k-1)·n`. The survivor is `k·n + 1 - D`.

For `k = 3`, `D` runs through `1, 2, 3, 5, 8, 12, 18, 27, …`

- `n = 7`: the first `D` above 14 is 18. Survivor `21 + 1 - 18 = 4`. ✓
- `n = 10`: the first `D` above 20 is 27. Survivor `30 + 1 - 27 = 4`. ✓

`D` grows by the factor `k/(k-1)` each time. So the number of steps is about `k · ln n`: excellent for small `k` and gigantic `n`, and without recursion. For `k = 2`, `D` takes the powers of two, and out comes the known formula.

### Worked example: finding the order with a tree

If the full order is wanted, keep the children in a Fenwick tree ([[DS-07.04]]) with a 1 for everyone still there. Let `pos` be the place in the ranking of those present, counted from 0. The next to leave has the rank `(pos + k - 1) mod size`.

With 7 children: rank `2`: child 3 leaves. Six remain, `1 2 4 5 6 7`. The next rank is `(2 + 2) mod 6 = 4`: child 6. Five remain, `1 2 4 5 7`. Rank `(4 + 2) mod 5 = 1`: child 2. Four remain, `1 4 5 7`. Rank `(1 + 2) mod 4 = 3`: child 7. So `3, 6, 2, 7`, as above. ✓

Each step costs `O(log n)`, no matter how large `k` is. A queue that passes `k - 1` children from the front to the back costs `n·k` steps instead.

### Where the picture breaks

> [!picture] Where renumbering stops helping
> The recurrence needs identical rules at each size.
>
> | The picture says | What to remember |
> |---|---|
> | the step is constant | a changing `k_i` still works: use `k_i` at size `i` |
> | only one counts | if two people count in opposite directions, the state is bigger |
> | the circle is closed | a line with bouncing counts is a different game |
> | the survivor is enough | the order needs a data structure |

### Mistakes and misconceptions

> [!watch] Adding 1 inside the recurrence
> The rule `w = (w + k) % size` works with chairs from 0. If you add 1 in each round, the errors add up: for `n = 5`, `k = 2` you no longer get 3. Stay with 0-based numbers in the loop, and add 1 once when printing.

> [!watch] Using (w + k - 1)
> The shift is `k`, not `k - 1`, when `w` counts from the chair after the removed one.

> [!watch] A loop over `n = 10^18`
> Even at 10^9 steps per second that takes 30 years. For small `k`, many children leave in one round, so whole rounds can be skipped: about `k · log n` steps. For `k = 2` there is a direct formula.

> [!watch] Sweeping when `n < k`
> One round removes `n / k` children. For `n = 2`, `k = 3` that is 0: the smaller game has the same size, and the recursion never ends. Switch to the simple recurrence as soon as `n < k`.

> [!watch] `k = 1` in the sweep
> The way back divides by `k - 1`, which is 0 here. With `k = 1` the children leave in order and the last one survives: return `n` at once.

> [!watch] Worrying about overflow in the wrong place
> In `2(n - p) + 1`, with `p` the largest power of two up to `n`, the difference is smaller than `p`, so the result is at most `n`. It fits. What does overflow is `p *= 2` in the search for `p` when `n` is close to 2^63. Compare `p <= n / 2`.

> [!watch] Expecting the order from the survivor formula
> The recurrence tells who stays last, not who leaves third. For the full order you need the circle itself: a segment tree or an ordered set that finds "the `k`-th child still present", `n log n` in all.

### Check yourself

**1. Predict.** `k = 1`, `n = 5`.

<details class="answer">
<summary>In order</summary>

Child 5. With `k = 1` they leave in the order 1, 2, 3, 4, and the last one stays.

</details>

**2. True or false.** For `k = 2` and `n` a power of two the survivor is child 1.

<details class="answer">
<summary>Halving</summary>

True. Each round removes every second child and starts again at child 1, and the size halves exactly each time.

</details>

**3. Find the bug.** `w = (w + k) % (n)` inside a loop over `size`.

<details class="answer">
<summary>Modulus</summary>

In the smaller game the circle has `size` chairs, not `n`. Taking the remainder by `n` sends the survivor to a chair that no longer exists.

</details>

**4. What changes if...** counting starts at child `s`?

<details class="answer">
<summary>Rotate</summary>

Shift the result: `((w + s − 1) mod n) + 1`, with `w` counted from 1. The circle is only turned by `s − 1` places; who leaves relative to the start does not change.

</details>

**5. Compute by hand.** `n = 5, k = 2`.

<details class="answer">
<summary>4 + 1</summary>

`3`. They leave in the order 2, 4, 1, 5.

</details>

**6. Explain it back.** Why add `k` modulo `n`?

<details class="answer">
<summary>Renaming</summary>

After the first one has left, counting begins `k` chairs later. In the smaller circle this chair has the number 0. To get the old number, add `k`, and go round if needed.

</details>

### Worked example: the sweep once

Take `n = 10`, `k = 3`. One sweep removes chairs `3, 6, 9`, three people, and counting continues from chair `10`. Seven remain, and the order in the new circle is `10, 1, 2, 4, 5, 7, 8`. The smaller game gives survivor position `3` (0-based) in that order, since `J(7) = 4`: the fourth entry is `4`. Playing the full game confirms that child 4 is the last of ten.

In the code, `n mod k = 1` chair, namely chair 10, sits after the last removed one. A small-circle position below that offset is in the tail; otherwise it is shifted past the removed chairs.

### A table worth memorising

| n | k = 2 | k = 3 |
|:---:|:---:|:---:|
| 1 | 1 | 1 |
| 2 | 1 | 2 |
| 3 | 3 | 2 |
| 4 | 1 | 1 |
| 5 | 3 | 4 |
| 6 | 5 | 1 |
| 7 | 7 | 4 |
| 8 | 1 | 7 |

The column for `k = 2` shows the pattern: it resets at each power of two and then steps by 2.

### Reading the recurrence as DP

The linear recurrence is a one-dimensional DP that keeps one number. It is a good example of compressing a huge state, the whole circle, into the only thing that matters, the survivor's position. The same compression works whenever removing one item leaves an identical, renamed problem.

### Change one thing

Every second child leaves, but the survivor should be child 1. Predict the valid `n`. Exactly the powers of two.

### Variants and extensions

- **A different step each round.** The recurrence `J(n) = (J(n − 1) + k) mod n` also holds if `k` changes. Use the step of the round in which `n` people are left.
- **The order in which people leave.** Keep the living people in a Fenwick tree and ask for the `k`-th one ([[DS-07.04]]).
- **Generalised form** in Concrete Mathematics for other rules.
- **Games on circles** with the same renaming idea.

### What to practise next

- Play `n = 10, k = 2` on paper.
- Implement the Fenwick version.
- Continue with permutation cycles.

### Quick recap

- `w(n) = (w(n-1) + k) mod n`, 0-based.
- `k = 2`: `2l + 1`.
- Huge `n`: sweep, `O(k log n)`.
- Renaming is the whole idea.

