## The 60-second version

**A bitset processes 64 yes-or-no facts in one instruction. At full size the difficulty is rarely the operation itself; it is fitting the bitsets in memory and choosing which questions deserve which method.**

Three repairs cover most cases, and all are taught in [[RARE-22.01]]:

- **Named positions.** Give every copy of every value its own bit, so that AND counts matching pairs rather than matching values.
- **Phases.** Answer questions in batches, or process a wide table in bands of columns, so that only a slice exists at any moment.
- **Small and large.** Find the parameter that decides which of two methods is cheap, and switch at a measured threshold.

## Use this when

**A quadratic table of bits is almost small enough.** A reachability table for one hundred thousand vertices needs over a gigabyte, while one band of it needs tens of megabytes.

**Offline questions compare two sets or two multisets**, so that no pointer structure gives the answer from one end to the other.

**A query has a step, a modulus or a size** for which one method is fast when it is large and another when it is small.

**The statement gives limits near 100,000 with a generous time limit and a strict memory limit.** That combination often means a solution dividing the work by 64.

**Not this article:**
- First bitset dynamic programs and row ORs: [[DS-16.03]].
- Square-root splitting on arrays: [[DS-11.02]].
- Mo's order on a single range: [[DS-11.06]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the direct count.** Note which line is executed most often and how many times.
2. **Ask what the question forgets.** If order inside a range does not matter, the range is a set or a multiset and can be a bitset.
3. **Compute the memory of the obvious bitset table** in bytes, not in bits. Divide the number of bits by eight.
4. **Can answers be produced and thrown away in groups?** Batch the questions.
5. **Is each answer a sum or an OR over independent columns?** Cut the columns into bands.
6. **Is there a parameter that makes one method slow?** Write both methods and measure where their times cross.
7. **Are the questions forced to arrive online?** Batching is then impossible, so look for precomputed block answers instead.
8. **Compare the estimate with the time limit** using the word count, about one billion simple word operations per second at best.

## Cheat card

| You see | Think |
|---|---|
| count pairs of equal items in two ranges | one bit per copy, AND, popcount |
| too many stored bitsets | batches of questions |
| reachability counts on a large DAG | bands of columns |
| step or modulus in the query | masks when small, direct walk when large |
| first position satisfying a condition | AND the words, take the lowest set bit |
| sum of maxima or differences of counts | OR or XOR on the same layout |

**Sizes to remember.** One hundred thousand bits are 1,563 words or about 12.5 kB. A thousand such bitsets are 12.5 MB, ten thousand are 125 MB, and one hundred thousand are 1.25 GB.

**Three bugs that pass the samples.** A shift by 64 is undefined and must be tested for. A carry between words disappears when the mask is shifted without its neighbour. A buffer reused between phases keeps old bits unless it is cleared, so prefer assign to resize.

### Choosing the batch size

The batch size trades memory against window movement. Write the memory as the batch size times the bytes of one bitset and set it to about half the limit. The window moves in one batch grow with the square root of the batch size, and the number of batches shrinks in proportion to it, so the total movement falls as the square root of the batch size grows. A larger batch is therefore better until memory or the processor cache stops it. Measure two or three sizes on a full-size random test before settling.

### Estimating before coding

Count the three costs separately: moving the window, combining words, and reading the input. A version that does three hundred million single-item moves and three hundred million word operations usually fits in two or three seconds. The same count with a map or a hash table inside the move does not, so keep the move to a few array accesses.

### Compiler flags and popcount

Counting ones is much faster when the judge compiles for hardware popcount. Where the flags are unknown, a target pragma before the includes can enable it, provided the judge's machines support the instruction. Never rely on a timing measured with different flags from the judge's. Keep the threshold between the two methods as a single named constant, so that it can be changed after one measurement.

### Recognising a disguised version

Statements seldom mention bits. A question about how many items two shoppers have in common, how many changes turn one bag of letters into another, or how many anagram-like edits separate two stretches of text is a multiset intersection, which is the AND count on named positions. A question about how many cities can be reached from each city in a one-way network is reachability, which bands of columns handle. A question about every k-th seat, every k-th day or all numbers with a given remainder is the small and large split.

Also check whether an easier tool already works. If the two ranges always share one end, Mo's order with counters is enough. If there are few distinct values, prefix counts per value answer each question directly. If the graph is a tree, subtree sizes replace reachability bitsets entirely. Bitsets are the answer when no such structure exists and the limits leave room for one hundred million to one billion word operations.

**Check the output size too.** A question list of one hundred thousand lines needs fast input and buffered output, or reading and printing will cost more than the bitsets. Turn off stream synchronisation and end lines with a newline character rather than flushing after every answer.

### Testing a solution of this kind

**Write the direct count first.** It is a few lines and it is the only reliable judge of the fast version.

**Use tiny batch sizes and band widths in testing.** With the real values, small random tests never reach the second batch or the second band, so the bugs that live at the boundary stay hidden. Set the batch size to three and the band to one word while testing.

**Make values repeat.** Draw them from one to five so that multiplicities above one are common.

**Cross word boundaries on purpose.** Test sizes of 63, 64, 65, 127, 128 and 129, and queries whose start is exactly at a boundary.

**Test both sides of the threshold** with the same data, by forcing the threshold to zero and then to its maximum, and compare the outputs.

### Practice assignment

Three original problems with a checker are in the practice folder of this topic. Each one uses a different repair. Solve each with the direct method first, confirm it on the samples, and then make it fast.

**Repair the window.** The exchange question from the lesson.

```input
8 3
1 2 1 1 3 2 1 2
1 4 5
1 1 8
2 6 3
```

```output
1
0
1
```

**The next open slot.** Toggling slots and asking for the first open slot in a residue class.

```input
10 8
1 3
1 7
1 9
2 2 1 0
2 2 1 4
2 3 0 4
1 7
2 2 1 4
```

```output
3
7
9
9
```

**Red places downstream.** Counting reachable marked vertices in a large acyclic graph.

```input
6 6 2
3 6
1 3
2 3
3 4
2 5
5 6
4 6
```

```output
2 2 2 1 1 1
```

### Where to return if you get stuck

All three are covered in [[RARE-22.01]]: the first under the coat rack and batching headings, the second under small and large, and the third under columns in bands.
