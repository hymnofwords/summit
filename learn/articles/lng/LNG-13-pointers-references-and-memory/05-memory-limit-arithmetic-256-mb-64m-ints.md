---
id: LNG-13.05
title: "Memory-limit arithmetic (256 MB ≈ 64M ints)"
level: L1
hard: false
prereqs: [LNG-13.04, LNG-04.01, CON-01.04]
cues: ["memory-limit arithmetic (256 MB ≈ 64M ints)", "memory limit exceeded", "MLE", "256 MB", "bytes per int", "rolling array", "struct padding", "bitset", "sparse table of cells", "how big an array"]
---

### Ten seconds that save an hour

You have a plan: a table with one row and one column for each of the `10 000` cities, holding distances as `int`. It is easy to code. Will it fit into 256 MB?

Multiply before you type. The table has `10 000 · 10 000 = 10^8` cells. Each `int` has 4 bytes, which makes `4 · 10^8` bytes, about 382 MB. It does not fit. You learned that in ten seconds, without writing a loop.

With `short`, which has 2 bytes, the same table needs about 191 MB, and it fits if the distances are small enough. With `5000` cities it needs 96 MB, and there is no problem at all.

This section turns that calculation into a habit. Then it shows what to do when the answer is "too big". There are only a handful of standard remedies, and each is short.

> [!picture]
> **Everyday picture: a suitcase with a weight limit.** The airline allows 23 kilograms. You do not pack and hope. You multiply: ten shirts at 200 grams are two kilograms. If the sum is too high, you have a few options. Take lighter versions, take fewer things, leave out what you can buy there, or wash the same shirt in place of packing seven.
>
> | The suitcase | Your program |
> |---|---|
> | The weight limit, 23 kg | The memory limit, for example 256 MB |
> | Number of shirts × weight of one | Number of elements × bytes per element |
> | The empty suitcase also weighs something | The program and its libraries, a few MB |
> | Lighter shirts | Smaller types: `short`, `char`, one bit |
> | Washing the same shirt every evening | Reusing one row of a table |
> | Buying it there | Recomputing a value when you need it |
> | Packing only what you will wear | Storing only the non-empty cells |
> | Too heavy at the desk | Verdict: Memory limit exceeded |

![Bars for common arrays against a 256 MB line: ten thousand squared ints cross it at 382 MB](img/memory-budget.svg)

### The idea in plain words

Memory needed is the number of elements times the bytes of one element. Compute that for every big array and add the results. Compare with the limit. Leave a little room for the rest of the program.

One number is worth knowing by heart: **256 MB is room for about 64 million** `int` **values.** Everything else follows. For `long long` it is half of that. For `char` it is four times as many.

### The precise version

Judges usually count `1 MB` as `1024 · 1024 = 1 048 576` bytes. So:

- `256 MB = 268 435 456` bytes.
- `268 435 456 / 4 = 67 108 864` values of type `int`.
- `268 435 456 / 8 = 33 554 432` values of type `long long` or `double`.

Where does "64 million" come from? `256 / 4 = 64`, counted in units of `1 048 576`. For a rough check, treat a megabyte as a million bytes. The error is under 5 percent, and it is on the safe side: a plan that fits with the rough number also fits with the exact one.

The two directions of the calculation as code:

{{code: LNG-13/snippets.cpp region=memory-cost}}

`bytes + MB - 1` before the division rounds up, the same trick as in [[LNG-05]]. The parameters are `long long`, because a table of `10^5 × 10^5` cells already has `10^10` of them.

### Bytes per element

| Type | Bytes | Values in 256 MB |
|---|---:|---:|
| `bool`, `char` | 1 | 268 million |
| `short` | 2 | 134 million |
| `int`, `float` | 4 | 67 million |
| `long long`, `double`, a pointer | 8 | 33 million |
| `pair<int,int>` | 8 | 33 million |
| `pair<int,long long>` | 16 | 16 million |
| `string` (the handle alone) | 32 | 8 million |

The last three lines hold for the compilers used here. When in doubt, print `sizeof`.

### Example 1: seven plans against one limit

This table was printed by a program, with sizes as you would declare them in a contest.

{{trace: LNG-13/budget.trace.md}}

Two lines deserve a second look. A table of `10^4 × 10^4` fits or fails depending on the type alone. And a table of `10^5 × 10^5` fails even with one **bit** per cell. So when `n` is `10^5`, every idea with an `n × n` table is finished, and you can stop thinking about it.

### Reading the limit backwards

The constraints tell you what the author expects. For `n` elements and 256 MB:

| `n` up to | What you can store |
|---:|---|
| `500` | a three-dimensional table `n³` of `short`, 239 MB, or of `char` |
| `5 000` | a full `n × n` table of `int`, 96 MB |
| `10 000` | an `n × n` table of `short` or `char` only |
| `10^5` | several arrays of size `n`, or `n · 17` values for doubling tables |
| `10^6` | several arrays of size `n` |
| `10^7` | a few arrays of size `n`, chosen with care |
| `10^9` | nothing of size `n` |

The time limit asks its own questions ([[CPX-01]]). A plan must pass both checks.

### When it does not fit: five remedies

**1. A smaller type.** Check both ends of the range. On this platform a 16-bit signed `short` holds −32,768 through 32,767, and an 8-bit `unsigned char` holds 0 through 255. Plain `char` can be signed or unsigned. Include temporary values and special markers such as −1 when deciding whether a smaller type works.

**2. One bit per flag.** A `bool` takes a whole byte. `vector<bool>` and `bitset` pack eight flags into each byte.

{{code: LNG-13/snippets.cpp region=bit-flags}}

A million flags need `125 000` bytes in this form. Flags for all numbers up to `10^9` need 120 MB, which is close to the edge but possible.

**3. Keep only the rows you still need.** Many tables are filled row by row, and each row depends only on the one before it. Then one row is enough.

**4. Store only the cells that exist.** If a huge table is almost empty, keep a list of the filled cells.

**5. Recompute.** If a value can be worked out quickly from its position, do not store it. A multiplication table needs no table.

### Example 2: one row in place of a whole table

How many ways lead from the top left to the bottom right of a grid, moving only right and down? The number for a cell is the number from above plus the number from the left. A table of `5000 × 5000` values of type `long long` needs 191 MB. But while filling row `r`, only row `r − 1` is read.

{{code: LNG-13/snippets.cpp region=rolling-row}}

Before the update, `row[c]` still holds the value from the row above. `row[c - 1]` has already been updated, so it is the value from the left. Their sum is the new value, written over the old one. For `4` rows and `5` columns:

{{trace: LNG-13/rolling.trace.md}}

The answer `35` is in the last cell. Memory went from 191 MB to 40 kilobytes, and the running time did not grow. The price is that earlier rows are gone. If you need to reconstruct the path, one row is not enough.

> [!why]
> **Why overwriting the row is safe.** Claim: when column `c` of row `r` is computed, `row[c]` holds the value of cell `(r − 1, c)` and `row[c − 1]` holds the value of cell `(r, c − 1)`. The inner loop goes from left to right and writes each position once per row. Position `c` has not been written yet in this row, so it still has last row's value. Position `c − 1` was written one step ago, so it has this row's value. For `c = 1`, position `0` is always `1`, because there is one way along the edge. So the sum uses exactly the two numbers that the full table would use. If the recurrence needed `(r − 1, c − 1)`, this argument would fail, because that value is already gone. Then you keep two rows, or save the old value in a variable before overwriting it.

### Example 3: a nearly empty table

A map has `100 000 × 100 000` squares and `200 000` trees. A full table is impossible. A list of trees is tiny. To answer "is there a tree at `(r, c)`, and which one?", group the trees by row:

{{code: LNG-13/snippets.cpp region=sparse-points}}

`start[r]` says where row `r` begins in the two long arrays, and `start[r + 1]` says where it ends. An empty row has both equal. A lookup scans one row, which is short when the trees are spread out. If one row may hold many trees, sort each row by column and use binary search.

The memory is `rows + 1` values for `start` and two values per tree. For the map above, that is about `500 000` values of type `int`, 2 MB in place of about 38,000 MB. The same layout stores the edges of a graph, and you will meet it again in [[GR-01]].

### Structs and padding

Put members of different sizes into a struct and it may be larger than their sum. The compiler inserts unused bytes so that each member starts at a suitable address.

{{code: LNG-13/snippets.cpp region=padding}}

Both structs hold 10 bytes of data. In `Loose`, the `long long` must start at a multiple of 8, so 7 bytes after `tag` are wasted, and 7 more after `flag`. `Tight` puts the large member first, and only 6 bytes are wasted at the end. Ordering members from large to small is a good habit. For ten million elements, the difference here is 76 MB.

### Vectors can hold more than you asked for

A vector that grows through `push_back` reserves spare space. With this library the reserved size doubles. During a move, the old and the new block exist at the same time. A vector that grows to 40 million `int` values can need, for a moment, the old block plus a block twice as large.

If you know the size, create the vector with it, or call `reserve(n)`. Then there is one block of the right size ([[LNG-10.02]]).

Containers made of nodes cost far more than their data. A `set<int>` stores about 40 bytes per element, plus the heap's own records. Ten million elements in a `set` do not fit into 256 MB, although ten million `int` values need only 39 MB.

### Example problem: last common table

Two strings have lengths up to `20 000`, and you must find the length of their longest common subsequence. The standard table has `20 001 × 20 001` entries. As `int` that is 1,526 MB, as `short` 763 MB. Both fail at 256 MB.

Each row needs only the row above it. Two rows of `20 001` values of type `int` take 160 kilobytes. The time is `4 · 10^8` light steps, which is tight but often accepted in two to four seconds. So here memory is solved, and time becomes the real question. The method itself belongs to [[DP-01]].

### What it costs

The check costs a few seconds in your head. The remedies have different prices. Smaller types cost attention to overflow. Bits cost a little extra work per access, but whole-`bitset` operations are faster. One row costs you the history. A list of cells costs a search per lookup. Recomputing costs time.

Smaller data is often faster as well, because more of it fits into the cache. So saving memory and saving time frequently go together.

### Where the picture breaks

A suitcase is weighed once, at the desk. A program is watched while it runs, and the **largest** moment counts. Freeing an array at the end does not help if two big arrays existed together in the middle.

The scale at an airport also treats everyone alike. Judges differ. Some count reserved memory that you never touched, others count only touched pages. Some count the stack. When a plan is at 90 percent of the limit, look for a better plan.

### Common mistakes

> [!watch]
> **Computing the product in** `int`. The expression `100000 * 100000 * 4` overflows a 32-bit signed integer at the first multiplication. Start with `100000LL * 100000 * 4` to obtain 40,000,000,000 bytes. Assigning the original expression to a `long long` would widen too late.

> [!watch]
> **Forgetting the size of the element.** Symptom: "`10^8` is under 256 million, so it fits", followed by Memory limit exceeded. Cause: elements were counted, not bytes. Fix: always multiply by `sizeof`.

> [!watch] Checking each array on its own
> Three tables of 100 MB each are below 256 MB. Together they need 300. The limit applies to the whole program, including input and stack. Write the sizes below each other and add them up.

> [!watch]
> **Checking only the maximum.** A table whose entries range from −50,000 to 100 has a small maximum, but its minimum is below the limit of a signed 16-bit `short`. Verify both extremes before narrowing the storage type.

> [!watch]
> **Overwriting a row in the wrong direction.** Symptom: results too large or too small after you removed the table. Cause: a value was replaced before it was read. Fix: write down which old values the formula needs, then choose the loop direction or keep two rows.

> [!watch]
> **Using** `set` **or** `map` **for tens of millions of keys.** Symptom: Memory limit exceeded, although the numbers alone would fit. Cause: each element has a node of 40 bytes or more. Fix: a sorted `vector`, or an array indexed by value.

> [!watch] **Dividing before multiplying in the head.** Symptom: "256 MB is about 256 thousand numbers". Cause: a mix-up of kilo and mega. One MB is a million bytes, so 256 MB are 256 million bytes, and with 4 bytes each that is 64 million `int`s. Fix: learn this one number, 64 million, and compare everything with it.


### Check yourself

1. **Q1:** How many MB does an array of `3 · 10^7` values of type `double` need, roughly?

<details class="answer">
<summary>Show answer</summary>

`3 · 10^7 · 8 = 2.4 · 10^8` bytes, about 229 MB. It is under 256 MB, but leaves little for anything else.

</details>

2. **Q2:** The limit is 64 MB. What is the largest `n` for an `n × n` table of `int`?

<details class="answer">
<summary>Show answer</summary>

`64 · 1 048 576 / 4 = 16 777 216` values. The square root is `4096`. With some room for the program, plan for `n` up to about `4000`.

</details>

3. **Q3:** You need flags for a grid of `30 000 × 30 000`. Does `bool` fit into 256 MB? Do bits?

<details class="answer">
<summary>Show answer</summary>

There are `9 · 10^8` cells. As `bool` that is 859 MB, which fails. As bits it is `1.125 · 10^8` bytes, about 108 MB, which fits.

</details>

4. **Q4:** A struct has the members `int a; long long b; int c;`. How large is it here, and how large after reordering?

<details class="answer">
<summary>Show answer</summary>

With the alignment used here, the first `int` takes bytes 0–3. Four padding bytes put the `long long` at offset 8. The last `int` takes bytes 16–19, followed by four padding bytes so the next record is aligned. That gives 24 bytes. Placing the `long long` first gives `8 + 4 + 4 = 16` bytes. Confirm with `sizeof` on the target platform.

</details>

5. **Q5:** A recurrence uses the cells `(r − 1, c)` and `(r − 2, c)`. How many rows must you keep?

<details class="answer">
<summary>Show answer</summary>

Rows `r − 1` and `r − 2`, and space for the new row `r`. Three rows, used in rotation, are enough. With care, two are enough, because `r` can overwrite `r − 2` column by column.

</details>

**6.** 6. **Q6:** Two arrays of `10^7` `long long` and one of `10^7` `int`: how much memory is that, and does it fit into 256 MB?

<details class="answer">
<summary>Answer</summary>

`2 · 80 + 40 = 200` MB. It fits, but only about 56 MB are left for the input, the stack and everything else.

</details>

### Variants and extensions

- **Measuring.** Most judges show the peak memory of a submission. Compare it with your estimate and learn from the difference.
- **Triangular tables.** If `d(i, j) = d(j, i)`, store only the pairs with `j < i`. That halves the memory.
- **Offline processing.** Sometimes you can read all queries first, sort them, and keep one row at a time.
- **Streams.** If each input value is needed once, do not store the input at all.

### What to practise next

- **Drill 1:** for your last five solutions, estimate the memory, then compare with the judge's number.
- **Drill 2:** solve practice problem 02, "Will the table fit?".
- **Drill 3:** write the path-counting program with a full table and with one row. Check that both agree for `10 × 10`.

### Quick recap

- Memory is the number of elements times the bytes per element, added over all arrays.
- 256 MB is about 64 million `int` values or 32 million `long long` values.
- An `n × n` table of `int` fits up to about `n = 8000`. For `n = 10^5` it never fits.
- Remedies: smaller types, bits, keeping only the needed rows, storing only filled cells, recomputing.
- Reserve vectors when the size is known, and avoid node-based containers for huge counts.
