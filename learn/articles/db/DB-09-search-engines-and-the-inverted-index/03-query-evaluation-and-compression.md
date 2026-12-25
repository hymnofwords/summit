---
id: DB-09.03
title: "Query evaluation and compression"
level: L4
hard: true
prereqs: ["DB-09.02"]
cues: ["postings intersection", "skip pointer", "skip list", "gap encoding", "delta encoding", "variable byte", "VByte", "Frame of Reference", "FOR", "PForDelta", "WAND", "Block-Max WAND", "DAAT", "TAAT"]
---

Finding every document matching `"database AND concurrency"` sounds easy until `"database"` has 500,000 postings and `"concurrency"` has 2,000 postings. Fast search engines combine **algorithmic intersection tricks** with **aggressive integer compression** so postings stay inside CPU cache and RAM.

### Intersecting sorted postings lists

Because every postings list is strictly sorted by `docID`, intersecting two lists $A$ and $B$ works like the merge step of Merge Sort in $O(|A| + |B|)$ time:

```pseudo
function intersect(A, B):
    result = []
    i = 0; j = 0
    while i < len(A) and j < len(B):
        if A[i] == B[j]:
            result.append(A[i]); i++; j++
        elif A[i] < B[j]: i++
        else: j++
    return result
```

For multi-term `AND` queries (`t1 AND t2 AND t3`), **always sort terms by increasing document frequency (`df`)** first! Intersecting the smallest list shrinks the candidate set immediately—avoiding scanning millions of entries in common words.

### Skip pointers (jumping past mismatches)

When intersecting a rare list (`df = 2000`) against a huge list (`df = 500000`), stepping `j++` one by one wastes 498,000 comparisons!

Attaching **skip pointers** (typically every $\sqrt{L}$ postings, or at fixed **128-doc block** boundaries in Lucene) lets `advance(target)` leap over huge chunks of non-matching `docID`s in $O(\log L)$ or $O(1)$ block skips!

### Compressing postings: Gap (Delta) Encoding + VByte / FOR

Raw sorted `docID`s look like:
`[1002, 1005, 1006, 1019, 1020, 1022, 1050]`

Store **gaps (differences)** from the previous `docID` instead:
`[1002, 3, 1, 13, 1, 2, 28]`

Notice how tiny those numbers are! Common terms have gaps of 1, 2, 3! Now encode those small positive integers compactly:

1. **Variable-Byte (VByte / Varint):** uses 7 payload bits per byte and 1 continuation bit (MSB = `1` means last byte). Values `0..127` take **1 byte** instead of 4 bytes; `128..16383` take 2 bytes. Simple and fast.
2. **Frame-of-Reference (FOR) / Bit-Packing (Lucene's default):** groups 128 gaps into a block, finds the max gap $M$ in that block (say `M = 13`, fits in **4 bits**!), and packs *all 128 gaps* tightly at 4 bits each (**64 bytes total** instead of 512 bytes!). Unpacks blazingly fast using branchless SIMD bit shifts!
   - **PForDelta** stores rare giant outlier gaps separately in an exception list so one huge gap doesn't inflate the bit width of the other 127 values!

### Skipping irrelevant documents during *ranked* `OR` queries (WAND)

With `AND`, you only keep documents containing *all* terms. With ranked `OR` queries (`"best running shoes"`), millions of docs contain at least one term—yet users only look at the **top 10**!

- **Document-At-A-Time (DAAT):** evaluates all query terms together for one candidate doc at a time (tiny memory footprint; dominant in Lucene).
- **WAND / Block-Max WAND:** records the **maximum possible BM25 score contribution** of each term (and each 128-doc block!). If the sum of remaining terms' upper bounds **cannot beat the 10th-best score found so far**, the engine **skips the entire block safely**—delivering exact top-10 rankings while skipping 90%+ of postings!

> [!pause] Pause and check
> Suppose a postings list contains sorted `docID`s `[10, 12, 15, 16, 17, 29]` and we store delta gaps. What happens if we need to jump into the middle of a compressed block?
> <details class="answer">
> <summary>Reveal answer</summary>
> Delta-encoded gaps are cumulative—you cannot decode the 5th item alone without summing earlier gaps. Therefore, search engines reset deltas into independent **128-posting blocks**, storing each block's starting `docID` (and max score) in a small uncompressed skip table so `advance(target)` jumps straight to the right block and decodes only those 128 integers!
> </details>
