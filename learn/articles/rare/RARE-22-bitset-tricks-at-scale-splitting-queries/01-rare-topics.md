---
id: RARE-22.01
title: "Bitsets when the table is too big: batches, phases and small/large splits"
level: L8
hard: true
prereqs: [DS-16.03, DS-11.06]
cues: ["bitset memory limit", "answer queries in batches", "common items of two ranges", "small and large queries", "count residue class", "reachability counts in bands"]
---

> [!story] The two weeks at the depot
> A depot writes down the product code of every parcel that passes the door. The log holds 100,000 codes. A clerk asks 100,000 questions of one shape: take these two stretches of the log. How many parcels from the first can be paired with a parcel of the same code from the second?
>
> A code seen 3 times in one stretch and 2 times in the other gives 2 pairs. Counting each stretch afresh costs up to 100,000 steps a question, so 10^10 in all.

You already know the parts. [[DS-16.03]] ORs whole rows of bits. [[DS-11.06]] moves a window one item at a time. Both break down here, for a new reason. The bitsets you want to keep do not fit in memory.

This lesson is about three repairs. Give each bit a meaning that makes AND do the counting. Cut the work into **phases**, so that only a slice of the table exists at once. Split the questions into **small** and **large**, so that each gets the cheaper method.

### First attempts, and where they stop

Mo's order can keep one window and its counts. It cannot compare two windows, because the answer depends on both. A count for each code in each of two windows can be updated, but the sum of the smaller counts then depends on four moving ends. Mo's order handles two ends, and with four it becomes much slower.

A bitset for each window looks better. AND two of them, count the ones, and the work is 1,563 word steps. There are two obstacles. A plain "which codes are present" bitset forgets the copies. And 200,000 windows of 100,000 bits each need 2.5 GB.

### The picture: a coat rack with named pegs

> [!picture] Named pegs
> A club has a rack. Each member owns a block of pegs, as many pegs as that member has coats. Whoever is in the room hangs coats on their own block, always filling it from the left.
>
> Photograph the rack on two evenings and lay one photograph on the other. A peg is covered in both exactly as often as the smaller of the two counts, block by block.
>
> | At the rack | In the program |
> |---|---|
> | a member | a product code (a **kind**) |
> | the member's block | positions `start[v]` to `start[v+1] - 1` |
> | hanging one more coat | `add`: set the first empty position |
> | taking one coat away | `remove`: clear the last filled position |
> | a photograph | a copy of the window's bits |
> | laying one on the other | bitwise AND, then count the ones |

**Where the picture breaks.** Real coats are different from each other. Here the copies of a code are interchangeable. Removing "a coat" clears the last peg, whichever parcel left the window.

### The idea in plain words

Number the kinds. Reserve for each kind one bit per copy in the whole log. A window with c copies of a kind turns on the first c bits of that block. Two blocks that are filled from the left overlap in the shorter of the two lengths. So the AND of two windows has exactly one 1 for each pair you can make.

### A first worked example

The log is `1 2 1 1 3 2 1 2`. Window 1 is positions 1 to 5 and window 2 is positions 4 to 8.

> [!pause] Predict before reading on
> How many pairs can be made? Count each code in each window first.
>
> <details class="answer">
> <summary>Smaller count, code by code</summary>
>
> Code 1 appears 3 and 2 times, code 2 once and twice, code 3 once and once. That gives 2 + 1 + 1 = 4.
>
> </details>

{{trace: RARE-22/01.trace.md}}

![Two rows of reserved positions and their AND. Each block fills from the left, so the AND keeps the shorter prefix.](img/01.svg)

Look at the block of code 2. Window 1 holds `100` and window 2 holds `110`. The AND is `100`: one pair. A bitset with a single bit per code would have counted 3 pairs in total, not 4.

### The precise version

Let the log be a_0 to a_(n-1). Sort the distinct values and call them kinds 0 to K-1. Let `copies of v` be the number of times kind v occurs in the whole log. Set `start[0] = 0` and `start[v+1] = start[v] + copies of v`. The blocks then fill positions 0 to n-1 with no gaps.

{{code: RARE-22/pairs.hpp region=layout}}

The window keeps a counter for every kind and the bitset. Both operations cost O(1).

{{code: RARE-22/pairs.hpp region=window}}

### Why the AND counts pairs

> [!why] In one breath
> Each block of a window is a prefix, and two prefixes of the same block overlap in the shorter one.

**The invariant.** For every kind v with c copies in the current window, the positions `start[v]` to `start[v] + c - 1` are 1, and the rest of the block is 0.

**Start.** The empty window has every counter at 0 and no bit set.

**Adding.** The new copy sets position `start[v] + c`, the first 0 of the block. The counter rises to c + 1. The block is again a prefix of the right length.

**Removing.** The counter falls to c - 1 and position `start[v] + c - 1` is cleared. That was the last 1. The block is a prefix of length c - 1.

**The answer.** Blocks do not overlap. So the ones in `A AND B` can be counted block by block. In the block of v they form a prefix of length `min(c_A, c_B)`. The total is the sum of those minima, which is the number of pairs.

The same layout answers other questions with no new idea. OR gives the sum of the larger counts. XOR gives the sum of the differences. A third window joins the AND and gives the number of triples.

### Phase work: photograph in batches

Now the memory. Each question needs two window bitsets, but never at the same moment as any other question. So take the questions in **batches** of G. For one batch:

1. List its 2G windows and sort them in Mo's order.
2. Walk the window over them. When a question's first window comes up, keep a photograph of the bits.
3. When its second window comes up, AND it with the photograph, store the count and throw the photograph away.

At most G photographs exist at once. The next batch starts with a clean window.

{{code: RARE-22/pairs.hpp region=solve}}

Note that "first" means first in Mo's order, not window 1. AND does not care which side was photographed, so the program never needs to know.

> [!pause] Why not one batch of all the questions?
> <details class="answer">
> <summary>Count the photographs</summary>
>
> With one batch of 100,000 questions, up to 100,000 photographs of 12.5 kB each could be waiting. That is 1.25 GB.
>
> </details>

### What it costs

Take n = q = 100,000 and G = 8192. A bitset is 1,563 words, or 12.5 kB.

- **Memory.** At most 8192 photographs, about 102 MB.
- **Batches.** 13 of them.
- **Window moves.** In one batch, the left end moves about `2G · block` steps. The right end moves about `(n / block) · n` steps. With `block = n / √(2G)` these are equal. Each batch costs about 2.6·10^7 moves, so 3.3·10^8 in all.
- **Photographs.** Two windows a question, 1,563 words each: about 3.1·10^8 word steps.

On the machine used for this lesson, the program above ran full-size random inputs in under 2 seconds. It was built with `-O2`. Treat that as one measurement, not a promise.

The batch size is a dial. Smaller G saves memory and costs more window moves, roughly in proportion to 1/√G. Choose the largest G that fits the limit.

### The second split: small and large

Here is a different depot job. There are N numbered bays, and each is occupied or free. Bays change one at a time. Between changes you are asked: how many occupied bays have a number leaving remainder r when divided by k?

Two honest methods exist. For a large k, visit r, r + k, r + 2k and so on, testing one bit each time: about N / k tests. For a small k, prepare a mask of the positions 0, k, 2k, ... once. At question time, slide it up by r and AND it with the set: about N / 64 word steps.

### The picture: a stencil or a torch

> [!picture] Checking mailboxes
> A wall holds rows of 64 mailboxes. To find the lit ones among every third box, you can cut a cardboard stencil and lay it over each row in turn. To check every 500th box, you walk straight to each with a torch.
>
> | At the wall | In the program |
> |---|---|
> | a row of 64 boxes | a machine word |
> | the lit boxes | the bits of `live` |
> | the stencil for step k | `every[k]` |
> | sliding it r boxes along | shift by r, with the carry |
> | the torch walk | the loop `x += k` |

**Where the picture breaks.** A real stencil slides for free. Here the slide pushes bits across word borders, and the program must carry them into the next word.

![For a small step every word is combined with a mask. For a large step only the words holding wanted numbers are visited.](img/02.svg)

### A second worked example

There are 12 bays and the occupied ones are 0, 1, 4, 5, 6, 8 and 10. The question is k = 3, r = 1.

{{trace: RARE-22/02.trace.md}}

The class is 1, 4, 7, 10. Bay 7 is free, so the count is 3.

{{code: RARE-22/residue.hpp region=residues}}

The carry line is the delicate one. Bits shifted off the top of word w - 1 belong at the bottom of word w. When r is 0 there is nothing to carry, and shifting a 64-bit word by 64 is undefined behaviour, so the program tests r first.

### Why it works, and where the line falls

> [!why] One sentence
> Both branches count the same set, so the threshold changes only the time.

The walk visits exactly the numbers r, r + k, ... below N, each once. For the mask branch, bit x of `every[k]` is 1 when k divides x. After the shift by r, bit x is 1 when x ≥ r and k divides x - r. Since r < k, those are exactly the x below N with remainder r. No mask bit needs r ≥ 64, because the limit is at most 64 and r < k.

On paper the two costs, N / 64 and N / k, meet at k = 64. The constants move that point. With N = 10^6, one mask question took about 60 microseconds with plain `-O2`. The walk took 73 at k = 16 and 31 at k = 32, so the lines crossed near k = 20. With `-mpopcnt` the mask question fell to about 23 microseconds. The walk took 39 at k = 32 and 20 at k = 63, so they crossed near k = 50.

So the threshold follows the two costs, not a habit of choosing √N. Measure on the judge's flags when the limit is tight.

**Memory.** There are 63 masks of N bits: under 1 MB for N = 100,000. Changes cost O(1), because no mask depends on the set.

Compare a counter table, the method of [[DS-11.02]]: keep `cnt[k][r]` for every small k. A question then costs one read, but each change must update every small k. Masks move the cost to the question. Pick by which you have more of.

### Columns in bands

The third repair cuts a table the other way. You have a graph whose edges all go from a lower number to a higher one. For each vertex, how many vertices can it reach? [[DS-16.03]] stores one row of n bits per vertex, which for n = 100,000 is 1.25 GB.

A count does not need the whole row at once. It is a sum of the ones in the first block of columns, plus the ones in the second, and so on. So handle one **band** of target columns, add up, and reuse the memory for the next band.

![The reachability table cut into three bands of columns. One band is in memory, and a running total per vertex is kept.](img/03.svg)

Two facts make each phase cheap. A vertex numbered above the band cannot reach into it, so the sweep starts at the band's last target. A child numbered above the band has an empty row, so it is skipped.

{{code: RARE-22/reach.hpp region=reach}}

### A third worked example

Six vertices, edges 1→3, 2→3, 3→4, 2→5, 5→6 and 4→6. To make the phases visible, the bands here are only 3 targets wide.

{{trace: RARE-22/03.trace.md}}

Vertex 2 reaches 2 and 3 in the first band, and 4, 5 and 6 in the second. The total is 5.

**Why it is correct.** Within one band, the row of v is filled by the same induction as the full table: its own bit plus the OR of its children. An OR in one column never reads another column, so dropping the other columns changes nothing. Every target lies in exactly one band, so the totals count it exactly once.

**Cost.** There are `n / (64W)` bands for a width of W words. Each does one OR of W words per edge at most. The total stays O((n + m) · n / 64) word steps, with only `n · W` words of memory. With n = 100,000, m = 200,000 and W = 64, the rows take 51 MB and a random test ran in 1.3 s. With W = 1 it took 4.1 s: the edge lists were scanned far more often.

### Example problem E1: stock in common

> A shop logs the colour of each shirt sold, up to 100,000 sales. For each question you get two weeks as ranges of the log. Print how many shirts must be **exchanged** in the first week's pile to give it the same colour mix as the second. Both ranges have the same length.

**The reduction.** Keep every shirt you can pair with one from the second week. The rest must be exchanged. So the answer is the length minus the number of pairs.

**The method.** That number of pairs is the AND count from this lesson. Store the length for each question, run the batched solver, and subtract. Nothing else changes.

**Check on the small log.** Positions 1 to 5 against 4 to 8 give 4 pairs, so 5 - 4 = 1 exchange. Window 1 is `1 2 1 1 3` and window 2 is `1 3 2 1 2`. Turning one 1 into a 2 does it.

**What would break it.** If the order of colours mattered, the two piles would not be multisets any more, and no AND of this kind would help. Ask what the question forgets before choosing the layout.

### How to tell which split you need

| What hurts | Repair | Question to ask |
|---|---|---|
| Too many bitsets alive at once | batches of questions | Can each answer be finished and thrown away? |
| One table too wide | bands of columns | Is the answer a sum or OR over columns? |
| One method slow for some inputs | small and large | Which parameter makes each method cheap? |

A repair is only valid if the pieces can be joined. Sums and counts join across bands. A minimum joins too. The third largest does not join from three separate thirds unless each third keeps its three largest.

### Where the picture breaks

The named-peg layout needs the whole log before it can reserve positions. If new codes arrive online, there is no block to hang them on. Batching needs all the questions before the first answer, so a problem that hides the next question until you reply defeats it. Bands need columns that do not talk to each other. A shortest-path table mixes them through every middle vertex, so this cut does not apply without a new idea.

### Mistakes and misconceptions

Each result below comes from running the altered program.

> [!watch] One bit per kind
> On the small log the answer became 3 instead of 4. The bit says "present" and forgets how many.

> [!watch] Clearing before decrementing
> Writing `copies[v]--` clears the first empty position and leaves the last 1. On the log `1 1 1`, the second answer became 2 instead of 1.

> [!watch] Trusting that window 1 is photographed first
> On the log `1 2 1 2`, with windows 3–4 and 1–2, the program printed 0 instead of 2. Mo's order reached window 2 first.

> [!watch] Keeping the window between batches
> The ends restart at the empty window but the bits do not. With batches of 3, the fourth question printed 3 instead of 1.

> [!watch] Losing the carry
> With 70 bays, occupied 1 and 64, and k = 3, r = 1, the count was 1 instead of 2. Bay 64 lives in the second word.

> [!watch] Reusing rows from the last band
> `resize` keeps old values where `assign` clears them. On a path of 130 vertices, vertex 1 printed 192 instead of 130.

> [!watch] Starting each sweep at the band
> Vertices below the band still reach into it. With one edge from 1 to 65, vertex 1 printed 1 instead of 2.

### Check yourself

**1. Compute.** A log holds code 7 five times and code 9 twice. How many positions does the layout use for them?

<details class="answer">
<summary>One per copy</summary>

Seven: a block of five and a block of two.

</details>

**2. Predict.** A block holds `11100` in one window and `11000` in another. What does XOR count here?

<details class="answer">
<summary>Look at where they differ</summary>

One position, the difference between 3 copies and 2 copies.

</details>

**3. True or false.** Doubling the batch size halves the running time.

<details class="answer">
<summary>Only one part shrinks</summary>

False. The time has two parts. The movement of the windows shrinks by about `√2`, and the work on the words of the saved bitsets does not change at all.

</details>

**4. Choose.** There are 10 changes and 10^6 residue questions with k < 64. Masks or counters?

<details class="answer">
<summary>Which side is rare?</summary>

Counters. Each change updates 63 counters, and each question is one read.

</details>

**5. Find the flaw.** Someone sets the limit to 200 so that more k use masks.

<details class="answer">
<summary>Look at the shift</summary>

r could reach 199, and a single word shift by 64 or more is undefined. The masks would also cost more than the walk.

</details>

**6. What changes if** you need the number of pairs across three windows?

<details class="answer">
<summary>One more photograph</summary>

Visit three windows per question and AND all three. The block prefixes give the smallest of the three counts.

</details>

**7. Explain it back.** Why may the reachability columns be processed in any band order?

<details class="answer">
<summary>Independent columns</summary>

No operation reads two different columns, and each target is counted in exactly one band.

</details>

**Change one thing.** Ask, for each vertex, how many **red** vertices it reaches. Give columns only to red vertices. With 1,000 red vertices among 100,000, one band of 16 words covers them all.

### Variants and extensions

- **Larger alphabets of questions.** The first open bay at or after s in a class uses the same masks. Scan words from s, and take the lowest 1 of the AND.
- **Pairs of ranges with updates.** The photographs go stale when a value changes. Mo's order with a time end can carry the window, but the layout must reserve places for every value that will ever appear.
- **Short and long ranges.** If one range of a question is very short, count it directly against the other's bitset. This is the same small-and-large choice applied to a single question.

### The batch size, worked through

Suppose the memory limit leaves 64 MB for photographs and n = q = 100,000. One photograph is 1,563 words of 8 bytes, which is 12,504 bytes. So 64 MB holds a little over 5,000 of them. Take G = 5,000, giving 20 batches.

Inside one batch there are 10,000 windows to visit. With block size B the left end travels at most about B steps between neighbouring windows, so about 10,000 B steps in all. The right end sweeps the log once per block, about (n / B) times n steps. The two are equal when B squared is n squared divided by 10,000, so B = 1,000. Each part is then about 10^7 moves, the batch costs 2 · 10^7, and 20 batches cost 4 · 10^8.

Compare G = 8,192: there are 13 batches, B is about 780, and the total is about 3.3 · 10^8. Cutting the memory by more than a third cost roughly a quarter more window moves. The word work for photographs, 3.1 · 10^8, is the same in both cases, because every question still takes two windows of 1,563 words.

The estimate counts moves, not seconds. A move here reads one code, changes one counter and flips one bit. The log accesses run in order and are cheap. The counter accesses jump around, and with 100,000 kinds they may miss the fastest cache. If the program is too slow, measure the batch loop before changing the algorithm.

### Testing each repair on its own

Each repair hides its bugs at a boundary that small tests never reach unless the boundary is moved.

- **Batching.** Make G a parameter and test with G = 1, 2 and 3. With G = 1 every question is its own batch, which finds state left over between batches. With G = 2 or 3 there are several photographs alive at once, which finds wrong indexing of the photographs.
- **Bands.** Make the width W a parameter and test with W = 1, so that 65 vertices already need two bands. Compare against a plain search from every vertex.
- **Small and large.** Force the threshold to 1, then to 64, and run the same random operations. Both runs must print the same answers, and both must match a direct scan.

For the layout itself, draw codes from a range of four or five values, so that most blocks hold several copies. A test in which every code is distinct passes even when the program records only presence.

### Three questions before choosing a bitset

1. **What is one bit?** A position, a value, a copy of a value or a target vertex. If you cannot say it in a few words, the layout is not yet designed.
2. **Which operation is the answer?** AND for what is shared, OR for what appears in either, XOR for what differs, followed by a count or a search for the lowest one.
3. **How many bitsets exist at once?** Multiply by their size. This number decides whether the plain method is enough or one of the three repairs is needed.

### Book shelf for this lesson

[[book:GCP:128|GCP §8.1 (pp. 115–119)]] introduces bit-parallel work: Hamming distance, counting subgrids and reachability, and it warns that the reachability table uses a great deal of memory. The reserved-position layout, the batching, the bands and the measured threshold are extensions written for this lesson and checked against direct counting.
