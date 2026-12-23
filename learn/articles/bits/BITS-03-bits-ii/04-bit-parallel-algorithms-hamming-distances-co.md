---
id: BITS-03.04
title: "Bit-parallel algorithms (Hamming distances, counting subgrids, reachability)"
level: L4
hard: false
prereqs: [BITS-03.03]
cues: ["bit-parallel algorithms (Hamming distances, counting subgrids, r"]
---

> [!story]
> A survey contains a thousand binary responses for each of two thousand people. To identify similar response patterns, you must compare pairs and count the positions where their answers differ. Comparing individual characters for every pair takes nearly two billion character comparisons. A processor can hold many of these responses in one integer word and compare them together using bit operations.

### The picture

> [!picture] A strip of indicator lamps
> Imagine 64 yes-or-no responses packed into one strip. XORing two strips lights exactly the positions where their answers differ. ANDing them lights exactly the positions where both answered yes. A population count tells you how many lights are on.
>
> | In the situation | In the method |
> |---|---|
> | lamp position | bit index |
> | strip | 64-bit word |
> | difference display | XOR |
> | both-on display | AND |
> | number of lights | popcount |

![Two packed masks produce an XOR mask for Hamming distance and an AND mask for common one bits.](img/04.svg)

### The idea in plain words

Bit parallelism packs many independent Boolean values into one machine word. Logical operations on the word implement the same operation simultaneously at every bit. Counting set bits then summarises the result. For longer strings, split into several words.

Another useful operation shifts the whole collection of Boolean states. If bit s indicates that sum s can be achieved, shifting the bitset left by weight w moves those reachable sums to s+w. Combining the old and shifted states with OR implements a subset-sum update.

### A tiny example by hand

Take the responses A=101101 and B=110001.

| Operation | Result | Meaning |
|---|---|---|
| A XOR B | 011100 | Three different responses |
| A AND B | 100001 | Two common yes responses |
| popcount(A XOR B) | 3 | Hamming distance |
| popcount(A AND B) | 2 | Intersection size |

> [!pause] If both strings are equal, what is the XOR result?
> Every corresponding bit matches, so how many disagreement bits remain?

All XOR bits are zero, and the Hamming distance is zero.

For a grid with rows A=101101 and B=110001, the two common set columns are the first and last positions as displayed. They form exactly one all-one rectangle with the two selected rows. If the common-column count were c, choosing any two of those columns gives one rectangle, for C(c,2) possibilities.

### The precise version

Pack a binary string into a vector of unsigned 64-bit words. Decide that input position i corresponds to bit i%64 of word i/64. Use the same convention for every string. Initialise all words to zero and set only actual input positions; unused padding bits in the final word must remain zero.

{{code: BITS-03/bits.hpp region=parallel}}

The hamming function assumes its two vectors have the same number of words, representing the same logical length. XOR each pair of words and accumulate popcount. In the rectangle counter, consider each unordered pair of distinct rows. Intersect their masks word by word, count common set bits, and add common*(common-1)/2. The code treats zero specially to avoid unsigned underflow in common-1.

For subset sum, let bit s indicate whether some subset of the weights processed so far has sum s. Begin with bit zero set, representing the empty subset. Updating a weight w uses new = old OR (old shifted left by w), retaining only positions at most the desired limit.

{{code: BITS-03/bits.hpp region=subset}}

The dynamic word-vector implementation updates from high word index to low word index. If w consists of blocks full words and shift extra bits, the destination word j receives the shifted word j-blocks and, for a nonzero shift, the overflow bits from word j-blocks-1. Descending order ensures those source words still hold their previous values. When blocks is zero, the destination reads its own old word before writing it. The separate shift check avoids shifting a 64-bit value by 64. After every weight, mask padding above the limit in the final word.

The function assumes nonnegative integer weights and limit>=0. If a weight exceeds the limit, it cannot be used to obtain a feasible sum because every other weight is nonnegative, so skip it. A zero weight changes no reachability bits. Counting the number of subsets rather than testing reachability requires a different representation.

### Why it works

For Hamming distance, XOR at bit i is one exactly when the two input bits differ. Packing into words does not change this truth table. Word boundaries merely divide the positions into groups. Summing popcounts over all words counts every differing position once, because no logical position occurs in two words. Padding contributes zero provided both vectors initialise it consistently.

For the rectangle count, choose the top and bottom rows first. A column can be part of an all-one rectangle with these rows precisely when both rows have one at that column. The AND mask finds exactly those columns. Any pair of distinct such columns determines the left and right sides of one all-one-corner rectangle. Conversely, every rectangle has a unique pair of rows and columns, so adding C(c,2) over unordered row pairs counts every rectangle once. Interior grid cells are irrelevant if the requirement concerns only the four corners. If the problem instead requires every cell within a rectangle to be one, the argument does not establish that condition.

For subset-sum reachability, use induction on the processed weights. Initially only the empty subset exists, giving sum zero. Suppose bit s is set if and only if some subset of the previous weights has sum s. When we receive a new weight w, a subset achieving a new sum either excludes w, in which case its sum was already reachable, or includes w, in which case removing w gives a previously reachable sum s-w. The OR combines precisely these two possibilities. Since all weights are nonnegative, sums above the limit can never later return below it, so truncation is safe.

The implementation must preserve the old-state semantics during the in-place update. Updating ascending word indices could read bits set earlier in the same item step, allowing an item to be used more than once. Descending indices prevent that because shifting left only moves contributions towards greater word indices, and it reads each source before that source is updated. Within a word, the shift expression uses its old value once. Thus the in-place code implements the mathematical recurrence.

### What it costs

For binary strings of length m, each packed vector has ceil(m/64) words. Each word XOR or AND and population count takes a bounded number of word operations in this model. One Hamming distance costs O(ceil(m/64)) word operations rather than O(m) character inspections. Comparing n strings pairwise costs O(n^2 ceil(m/64)). On actual hardware, instruction availability, vector packing and memory locality affect the speed. Avoid claiming an exact 64-fold runtime improvement.

For n grid rows and m columns, checking every row pair costs O(n^2 ceil(m/64)) word operations. If n is much larger than m, consider transposing the grid and choosing column pairs instead. The answer is unchanged; the operation-count estimate differs. The maximum corner-rectangle count for an all-one grid is C(n,2)C(m,2). Establish whether it fits the chosen integer type.

For subset sum with n weights and limit S, the word vector needs ceil((S+1)/64) words. Each weight update scans that many words, taking O(n ceil((S+1)/64)) word operations. The method is pseudopolynomial because S is a numeric bound, not the bit length of S. A limit of 10^5 may be manageable, while 10^12 cannot be stored in an ordinary bitset.

When only one or two set bits are present in a sparse mask, iterating over those bits with countr_zero and clearing the lowest set bit may save work. When masks are densely populated or many intersections are needed, word-parallel operations are usually more natural. Standard popcount accepts unsigned integer arguments and avoids handwritten population-count routines unless a specific constraint requires them.

### Example problem E1: Rectangles with four active corners

Consider three rows of a binary grid:

| Row | Columns |
|---|---|
| A | 11011 |
| B | 11101 |
| C | 01011 |

A AND B gives 11001, with three set bits, so the pair contributes three rectangles. A AND C gives 01011, also three common columns, contributing three. B AND C gives 01001, with two common columns, contributing one. Total seven rectangles.

Each rectangle is defined by its two different chosen rows and two different chosen columns. If you iterate over ordered row pairs, you count twice. If you accidentally allow a row paired with itself, you count zero-height rectangles that do not meet the contract. The loop in rectangles uses j<i, so both mistakes are avoided.

### Example problem E2: Packing reachability

Weights are 3,5,6 and the target limit is ten. Initially reachable sums are {0}. After weight three, the shifted state gives {3} and OR gives {0,3}. After weight five, shifting gives {5,8} and reachability becomes {0,3,5,8}. After weight six, shifting the old state gives {6,9,11,14}. Discard sums above ten, then combine to obtain {0,3,5,6,8,9}. Target ten is not reachable.

What if the update ran from low sums to high sums with a scalar Boolean array? At weight three, it could set three, then read that new three to set six, then nine. That corresponds to using the same item multiple times. The descending update or copying the old state enforces the zero-one constraint.

When duplicate weights are present, each occurrence is a separate item. Process every occurrence once. A zero weight leaves reachability unchanged, but if you were counting subsets it would double the count for every previously possible sum.

### Example problem E3: Word boundaries

A bitset contains reachable sum 63 and receives weight two. The new sum is 65, located in word index one at bit position one. A shift that only shifts each word separately loses this contribution. The carry expression from the preceding word is therefore essential.

For a shift of exactly 64, the lower source word moves directly to the next word. No within-word shift is needed. The code handles this by blocks=1, shift=0 and avoids evaluating a right shift by 64. Test shifts zero, one, 63,64,65, as well as a target in the padding of the last word.

### Where the picture breaks

The strips make all bit operations look independent, but shifts can cross word boundaries. A machine word cannot directly shift into a different vector element. The carry calculation and descending update establish that behaviour. Also, population count summarises a mask; it does not keep positional information needed for every problem.

### Mistakes and misconceptions

> [!watch] Wrong length or bit convention
> Both strings are `10`. In the first, letter 0 goes to bit 0, and in the second to bit 1. The words become 1 and 2, and the distance is 2 instead of 0. The same letter place must always go to the same bit. Use one function for packing, and compare a string with itself as a test.

> [!watch] Rubbish in the unused bits
> A row of 70 columns fills one word and 6 bits of a second. If the other 58 bits are not 0, `popcount` counts them, and the distance is too large. This often happens after a NOT or a shift. Clear them with a mask for the last word.

> [!watch] Counting each pair of rows twice
> Rows 1 and 2 form the same rectangles as rows 2 and 1. If both loops run over all rows, every answer is doubled, and a row is even compared with itself. Let the second index run only up to the first: `j < i`.

> [!watch] Reading "four corners" as "completely filled"
> Two rows share the columns 1 and 4. That gives one rectangle whose **corners** are set. The cells in between may be empty. If the statement asks for rectangles without any empty cell, this count is far too large. Read which cells matter.

> [!watch] Ascending in-place subset updates
> There is one item of weight 3. From total 0 you reach 3. If the words are changed from low to high in the same array, 3 is already set when total 6 is computed, and 6 seems reachable. But the item exists only once. Go from high words to low ones, or use a copy.

> [!watch] Losing bits between two words
> Shifting by 2 moves bit 63 of the first word to bit 1 of the second. If you shift every word on its own, the two top bits disappear. Take them along: `w[i] = (w[i] << 2) | (w[i-1] >> 62)`, from the highest word down. A `bitset` does this for you.

> [!watch] Shifting by 64
> You shift by 64 places: one whole word and a rest of 0. The carry is `w >> (64 - 0)`, a shift by 64, and this is undefined. On many processors it returns `w` unchanged, and wrong bits appear. If the rest is 0, copy the words without a carry.

### Check yourself

Which operation identifies unequal response bits?

<details class="answer">
<summary>Difference display</summary>

XOR, and then `popcount`, which counts the places that differ.

</details>

With c=4 common columns for two rows, how many rectangles?

<details class="answer">
<summary>Choose two</summary>

`C(4,2) = 6`: any two of the four common columns form the sides.

</details>

Why is padding zero?

<details class="answer">
<summary>No phantom responses</summary>

The padding does not belong to the string. If it were not 0 in both words, it would be counted as a difference.

</details>

What does bit zero represent before processing weights?

<details class="answer">
<summary>Empty subset</summary>

That the sum 0 can be reached, by taking nothing.

</details>

Why keep old bits after a shift?

<details class="answer">
<summary>Exclude the new item</summary>

Old reachable sums represent subsets that do not use it.

</details>

What type should hold a grid rectangle count?

<details class="answer">
<summary>Bound the answer</summary>

Choose a type large enough for C(n,2)C(m,2); signed 32-bit is often insufficient.

</details>

### Change one thing

In the reachability example, replace weight six with seven. Shift {0,3,5,8} by seven, retaining {7,10} under the limit. Combining gives {0,3,5,7,8,10}. Target ten is now reachable by weights three and seven.

### Variants and extensions

Fixed-size std::bitset offers convenient word-parallel shifts when the maximum limit is known at compile time. For a runtime limit, a vector of unsigned words gives explicit memory control. Other Boolean dynamic programs can exploit packed transitions if their state update can be expressed using bitwise operations.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: BITS-03/04.trace.md}}

### Quick recap

Pack bits into words. XOR and popcount give Hamming distance; AND and popcount give intersections. Shift and OR implement nonnegative zero-one subset reachability when previous-state semantics and padding are preserved.
