---
id: CPX-02.03
title: "Dynamic arrays"
level: L4
hard: false
prereqs: [CPX-02.02]
cues: ["dynamic array", "vector push_back cost", "capacity doubling", "growth factor", "reserve", "shrink at one quarter", "table resizing", "hash table rehash"]
---

> [!story] The bookshop move
> A bookshop fills its shelf. The owner can buy a shelf one slot longer and carry every book across, or a shelf twice as long. With the first habit, the thousandth book costs a thousand carries, and filling up costs about half a million. With the second, filling to a thousand costs about a thousand carries in total.
>
> A C++ `vector` is the second bookshop. This section shows why the growth must be by a factor, what happens with removals, and how to use `reserve`.

An array has a fixed size. A dynamic array hides that: when it is full it gets a bigger block and copies the elements across. The question is how much bigger.

### The picture: moving to a bigger flat

> [!picture] Move rarely, and go big
> You move to a flat twice as large whenever yours is full. Moves are expensive and rare. Each move is paid for by all the things you acquired since the last one.
>
> | At home | In the program |
> |---|---|
> | the flat | the block of memory |
> | its size | capacity |
> | your belongings | the elements, `size` |
> | moving day | reallocation and copy |
> | acquiring one item | `push_back` |

![Rows of cells for capacities 1, 2, 4, 8 and 16, with the copied cells shaded.](img/doubling.svg)

### The idea in plain words

**Make each copy pay for itself.** After doubling to capacity `2c`, the array is half full. Another `c` pushes must happen before the next copy of `2c` elements. So each of those pushes needs to set aside two units to cover it. A constant charge per push is enough.

### A tiny example by hand

> [!pause] Before the table: predict
> Nine pushes, starting with capacity 1. Which pushes copy, and how many elements in total?

{{trace: CPX-02/vec.trace.md}}

Pushes 2, 3, 5 and 9 copy 1, 2, 4 and 8 elements. The total is 15, below `2 x 9`.

One copy looks expensive on its own: push 9 alone moves 8 elements. But look around it. Pushes 6, 7 and 8 copied nothing, and after push 9 the next seven pushes will copy nothing either. The cheap pushes pay for the big one.

The copy sizes 1, 2, 4, 8 double each time. Their sum is always one less than the next power of two, here `16 - 1 = 15`.

### The precise version

**Growth by doubling.** When `size == capacity`, allocate `2 * capacity`, copy, then insert. Over `n` pushes from capacity 1, the copies are `1 + 2 + 4 + ... < 2n`.

**Potential.** `P = 2 * size - capacity`, taken as zero before the first allocation. A plain push raises `P` by 2: amortised cost 3. A push that doubles from capacity `c` copies `c`, and `P` changes from `c` to `2`: amortised `c + 1 + 2 - c = 3`.

**Shrinking.** When `size` falls to a **quarter** of capacity, halve the capacity.

{{code: CPX-02/vec.teach.cpp region=solve}}

Rules to remember:

1. **Grow by a factor, never by a fixed step.** A fixed step of `k` costs about `n^2 / (2k)` copies.
2. **Shrink at a quarter, not at a half.** Halving at half full allows a push and a pop to resize on every step.
3. **Reallocation invalidates pointers and iterators** into the array.
4. `reserve(n)` **removes all copies** when you know the size.

### Why it works

**In one breath.** Copy sizes form a geometric series whose sum is below twice the last term.

**Proof for growth.** Copies happen at capacities `1, 2, 4, ..., 2^k` with `2^k < n`. Their sum is `2^(k+1) - 1 < 2n`. Adding the `n` insertions, the total work is below `3n`.

**Proof that any factor works.** With factor `g > 1`, the capacities are `1, g, g^2, ...`, and the sum of copies below `n` is at most `n * g / (g - 1)`. A factor of 2 gives `2n`; a factor of 1.5 gives `3n`. Smaller factors waste less memory and copy more.

**Why the quarter rule.** After any resize, the array is about half full. To trigger the next one, the size must either double or halve, which takes a number of operations proportional to the capacity. So each resize is paid for by the operations since the previous one.

**Check on the tiny example.** `1 + 2 + 4 + 8 = 15`, and `P` at size 9, capacity 16, is `2`. ✓

### What it costs

`push` and `pop` are `O(1)` amortised and `O(n)` in the worst single call. Capacity is at most four times the size with shrinking. A `std::vector` grows by a factor, but never shrinks on its own; `shrink_to_fit` is a request. The exact factor is not fixed by the standard: common implementations use 2 or 1.5.

### Example problem E1: the shelf log

> **Problem.** A string of `+` and `-` describes pushes and pops on an array that starts with capacity 1, doubles when full and halves when the size falls to a quarter. Report the elements copied, the final size and the final capacity.
>
> Limits: up to `10^6` characters. A pop on an empty array does nothing.
>
> Example: `+++++` gives `7 5 8`.

**Plan.** Simulate only the three numbers `size`, `capacity`, `copies`. No real array is needed.

**Testing.** The counter version was compared with a real implementation using raw memory, which counts each element it copies.

**Contest version.**

{{code: CPX-02/vec.contest.cpp region=snippet}}

### Using this in real code

**Reserve when you know.** For `n` values read from input, `vector<int> a(n)` or `a.reserve(n)` avoids reallocations. It helps speed a little and, more importantly, keeps references valid.

**The dangling reference.** `int& first = a[0]; a.push_back(5); first = 1;` may write to freed memory, if the push reallocated. Use indices when the vector can grow.

**Memory spikes.** During a reallocation the old and new blocks both exist, so the peak is three times the old size. On a tight memory limit this matters; `reserve` or a fixed array avoids it.

**Strings behave the same way.** `s += c` is amortised `O(1)`, while `s = s + c` builds a new string each time and costs `O(n)` per step, `O(n^2)` in total.

**Hash tables** resize in the same way when their load passes a limit: all entries are re-inserted into a bigger table, amortised `O(1)` per insert, with an occasional long pause.

### Worked example: paying for the way down

Pushes save up for doubling. What saves up for **shrinking**? Follow an array of capacity 16 that holds 8 elements, and pop.

| size after the pop | 8 | 7 | 6 | 5 | 4 |
|:---|:---:|:---:|:---:|:---:|:---:|
| savings `capacity / 2 - size` | 0 | 1 | 2 | 3 | 4 |

At size 4 the array is a quarter full. It moves into a block of capacity 8, which copies 4 elements. Exactly 4 coins have been saved. After the move size 4 is half of 8, so the savings are 0 again, and both directions start afresh.

So the full potential has two branches: `2 * size - capacity` above half, and `capacity / 2 - size` below. In the middle both are 0. That gap between "half" and "quarter" is the whole secret. If you shrank at one half, the array would arrive with empty pockets, and a pop followed by a push could each copy everything.

### Worked example: a million tiny arrays

You store the neighbours of `10^6` vertices in `vector<vector<int>>`. Suppose each has only 2 neighbours. The payload is 8 bytes per vertex. But each inner vector has a header of 24 bytes, and each allocation costs 32 bytes in a typical allocator. Together 56 bytes for 8 useful ones, and a jump in memory for every vertex.

The amortised time is still fine. The constant is not. Count the degrees first, then place all neighbours in **one** array with start positions. That needs 8 bytes of payload and 4 bytes of start position per vertex.

### Where the picture breaks

> [!picture] Where the flat stops helping
> Real memory has more going on than counting copies.
>
> | The picture says | What to remember |
> |---|---|
> | each copy costs one unit | copying a large object may cost much more; moving is cheaper |
> | only totals matter | a game loop or a trading system may not tolerate one long pause |
> | the new block is always elsewhere | some allocators can extend in place; do not rely on it |
> | doubling wastes little | the unused part can be as large as the used part |

### Mistakes and misconceptions

> [!watch] Growing by one
> `resize(size + 1)` on a hand-written array copies `n(n-1)/2` elements: half a million for 1000 pushes.

> [!watch] Shrinking at half
> With capacity 8 and size 4, a pop halves to 4; the next push doubles to 8. An alternating sequence copies on every step.

> [!watch] Holding pointers across push_back
> `int* p = &v[0]; v.push_back(7); cout << *p;` works while there is spare room. With 4 elements and a capacity of 4, the vector moves to a new place, and `p` points to freed memory. Small tests often pass by luck. Store the **index**, or call `reserve` before.

> [!watch] reserve confused with resize
> `reserve(n)` changes capacity only; `a[0]` is still out of range. `resize(n)` creates elements.

> [!watch] Calling a single `push_back` constant
> The call that finds the array full copies everything: at size 1,048,576 that is over a million steps at once. Only the average over all calls is constant. For the total time that is enough. In a program that must react to every single call quickly, reserve the space before.

> [!watch] Expecting memory back after clear
> A vector held a million numbers. After `clear()`, `size()` is 0, but `capacity()` is still a million, and the memory stays in use. That is useful if you fill it again. If you need the memory, write `vector<int>().swap(v);`. In a loop over tests, `clear()` is usually what you want.

> [!watch] Reserving one more place before each push
> `v.reserve(v.size() + 1)` looks careful, but the common libraries then give exactly this size. The next push copies again, and 1,000 pushes make 499,500 copies instead of 1,023. Reserve once with the final size, or not at all.

### Check yourself

**1. Predict.** How many copies for 17 pushes from capacity 1?

<details class="answer">
<summary>Add the capacities that filled up</summary>

31 copied elements: `1 + 2 + 4 + 8 + 16`, at the pushes 2, 3, 5, 9 and 17.

</details>

**2. True or false.** Growing by 10 slots each time is `O(1)` amortised.

<details class="answer">
<summary>How many resizes?</summary>

False. With steps of 10 there are `n/10` moves, and each one copies more than the last: about `n^2/20` copies.

</details>

**3. Find the bug.** `if (size < capacity / 2) capacity /= 2;` after each pop.

<details class="answer">
<summary>Try alternating operations</summary>

The thresholds for growing and shrinking are too close, so pop and push can resize every time. Use a quarter.

</details>

**4. What changes if...** the factor were 1.5?

<details class="answer">
<summary>Use g/(g-1)</summary>

At most about `3n` copies instead of `2n`, because the vector grows more often. In return, less memory stays unused.

</details>

**5. Compute by hand.** Capacity after `+++++-----`.

<details class="answer">
<summary>Apply the quarter rule</summary>

After five pushes capacity is 8. Pops to size 2 halve it to 4, then size 1 halves to 2, and size 0 halves to 1.

</details>

**6. Explain it back.** Which pushes pay for a doubling?

<details class="answer">
<summary>Since the last resize</summary>

The `c/2` pushes that filled the upper half since the array last grew.

</details>

### Worked example: the potential, push by push

Take `P = 2 * size - capacity`, and call it zero before anything is stored. Follow the nine pushes.

| push | size | capacity | copies | P | copies + 1 + change in P |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 2 | 2 | 2 | 1 | 2 | 1 + 1 + 1 = 3 |
| 3 | 3 | 4 | 2 | 2 | 2 + 1 + 0 = 3 |
| 4 | 4 | 4 | 0 | 4 | 0 + 1 + 2 = 3 |
| 5 | 5 | 8 | 4 | 2 | 4 + 1 - 2 = 3 |
| 6 | 6 | 8 | 0 | 4 | 3 |
| 7 | 7 | 8 | 0 | 6 | 3 |
| 8 | 8 | 8 | 0 | 8 | 3 |
| 9 | 9 | 16 | 8 | 2 | 8 + 1 - 6 = 3 |

The potential climbs steadily between resizes and drops when a resize happens. Every row costs exactly 3 once the accounts are included. That is what a well chosen potential looks like.

With shrinking, `P` must also grow as the array empties. Use `2 * size - capacity` while at least half full, and `capacity / 2 - size` below half. Both are zero at exactly half full, and each reaches the number of elements to be copied at its own threshold.

### Worked example: a fixed step, added up

Suppose an array grows by 100 slots at a time and receives `10^6` pushes. Resizes happen at sizes `100, 200, ..., 999900`. The copies are `100 (1 + 2 + ... + 9999)`, which is about `5 x 10^9`. Doubling copies about one million in total. The first program times out and the second finishes at once, although they differ in one line.

A fixed step still looks fine in small tests. With `n = 1000` it copies 4500 elements, which nobody would notice. This is why the habit must be right before the input is large.

### Choosing the factor

| factor `g` | copies bound `n g/(g-1)` | unused space just after growing |
|:---:|:---:|:---|
| 1.25 | 5n | a fifth of the block |
| 1.5 | 3n | a third |
| 2 | 2n | a half |
| 4 | 1.33n | three quarters |

There is no best value. A larger factor trades memory for fewer copies.

### Change one thing

Make each resize cost the **new** capacity instead of the number of copied elements, as when memory must be cleared. Predict the total for `n` pushes. New capacities are `2, 4, 8, ...` up to about `2n`, summing to below `4n`. Still linear: any cost proportional to the capacity is paid for.

### Variants and extensions

- **Two-ended arrays** (`deque`) use blocks instead of one big copy.
- **Incremental resizing** moves a few elements per operation to avoid pauses.
- **Heaps and stacks** built on vectors inherit the amortised bound.
- **Sliding windows** come next.

### What to practise next

- Print `capacity()` after each push in your compiler and note the factor.
- Write the potential for shrinking: `capacity/2 - size` when less than half full.
- Continue with two pointers.

### Quick recap

- Multiply the capacity; copies stay below `2n`.
- Shrink at a quarter.
- Reallocation breaks references.
- `reserve` when the size is known.
