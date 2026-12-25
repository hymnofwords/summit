---
id: DB-09.05
title: "Phrase, fuzzy and distributed search"
level: L5
hard: false
prereqs: ["DB-09.03", "DB-09.04"]
cues: ["phrase query", "slop", "positional index", "fuzzy search", "Levenshtein automaton", "edit distance", "bigram", "trigram", "distributed search", "scatter-gather", "DFS_QUERY_THEN_FETCH", "faceting", "doc values"]
---

Users don't just type single words—they type exact quotes, misspellings, and category filters over billions of documents spread across dozens of servers.

### Phrase and proximity queries (positional indexes)

Searching `"new york times"` shouldn't match a document that says `"times are new in old york"`. A **positional index** stores token offsets inside each posting:
- `"new"` $\to$ doc 7: `[0, 14]`
- `"york"` $\to$ doc 7: `[1, 22]`
- `"times"` $\to$ doc 7: `[2]`

First intersect `docID`s normally. Only for surviving documents check whether positions satisfy:
`pos("new") + 1 == pos("york")` AND `pos("york") + 1 == pos("times")`.

Here `0, 1, 2` match! Relaxing the gap to `<= 1 + slop` supports **proximity search** (e.g., `"distributed" "consensus"` within 3 words of each other). Note that positional lists are 3–5× larger than plain postings lists—disable positions on fields that never need phrase queries!

### Fuzzy matching (handling typos)

If a user types `"algorythm"` with edit distance `1`–`2` (Levenshtein distance: insertions, deletions, substitutions, or transpositions in Damerau-Levenshtein), brute-force scanning every term in the dictionary is too slow.

Two clever data structures solve it in milliseconds:
1. **Levenshtein Automaton + FST:** Lucene compiles `"algorythm"` (max distance $d \le 2$) into a tiny deterministic finite automaton and **intersects it directly with the sorted FST term dictionary**—generating *only* valid dictionary terms within edit distance 2 (e.g., `"algorithm"`, `"algorithms"`) without checking the other 99.99% of words!
2. **Character k-gram / Trigram index:** break terms into overlapping 3-character chunks (`"alg", "lgo", "gor", ...`)—fast fallback for wildcards like `*rithm`.

### Faceting and aggregations: Doc Values (columnar store!)

An inverted index (`term -> docIDs`) is awesome for finding matching docs, and **terrible** for grouping/sorting them (`"count matching laptops by brand"` or `ORDER BY price ASC`).

Search engines therefore build a second parallel structure inside every segment called **doc values**: a **forward columnar array** (`docID -> field value`, compressed on disk via OS page cache). When 12,000 products match `"laptop"`, counting brands scans 12,000 contiguous integers in doc values in ~1 ms!

### Distributed search: sharding & scatter-gather

When an index outgrows one machine, split it into **$S$ shards** (each shard is simply an independent Lucene instance, hashed by document ID):

```text
Client query ("top 10 results")
      |
      v
Coordinator Node (scatter-gather)
   |-- shard 1 --> returns its local top 10 (docID, score)
   |-- shard 2 --> returns its local top 10 (docID, score)
   |-- shard 3 --> returns its local top 10 (docID, score)
      |
      v
Merge 30 hits into global top 10 -> fetch full JSON docs ONLY for those 10!
```

> [!watch] Two classic distributed search pitfalls
> 1. **Deep pagination (`from=10000, size=10`):** every shard must gather and return **10,010** sorted hits so the coordinator can sort $S \times 10{,}010$ entries—memory and CPU explode! Use cursor-based **`search_after`** instead.
> 2. **Skewed shard IDF:** because each shard normally computes local `df` and `N`, a tiny shard or unevenly routed shard can produce slightly inconsistent BM25 scores (usually negligible with uniform hash routing, or fixed via `DFS_QUERY_THEN_FETCH` at an extra round-trip cost).

> [!pause] Pause and check
> Why does a search engine use a **two-phase fetch** (return only `(docID, score)` from shards first, then fetch full JSON `_source` *only* for the final global top 10)?
> <details class="answer">
> <summary>Reveal answer</summary>
> Suppose there are 20 shards and each returns its top 10. Fetching full 5 KiB documents from all 20 shards transfers $200 \times 5\text{ KiB} = 1\text{ MiB}$ over the network when 190 of those documents will be thrown away! Two-phase fetch sends tiny `(docID, score)` pairs first and fetches the actual JSON only for the final 10 winners (50 KiB).
> </details>
