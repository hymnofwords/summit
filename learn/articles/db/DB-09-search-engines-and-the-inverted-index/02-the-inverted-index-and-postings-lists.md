---
id: DB-09.02
title: "The inverted index and postings lists"
level: L3
hard: false
prereqs: ["DB-09.01", "DB-04.01"]
cues: ["inverted index", "term dictionary", "postings list", "document ID", "term frequency", "positional index", "segment", "immutable segment", "FST", "finite state transducer", "Lucene architecture"]
---

A **forward index** maps each document to the words inside it (`docID -> [terms]`). Answering "which documents contain `'database'`?" with a forward index requires scanning every single document ($O(\text{total corpus tokens})$).

An **inverted index** flips that mapping upside down: **`term -> sorted list of documents containing term`**.

### Anatomy of an inverted index

Suppose we index three short documents:
- Doc 1: `"red river flows"`
- Doc 2: `"blue river delta"`
- Doc 3: `"river river bank"`

The **term dictionary** (sorted alphabetically) points each unique term to a **postings list** sorted strictly by ascending `docID`:

| term | doc freq (`df`) | postings list: `(docID, tf, [positions])` |
|---|---|---|
| `"bank"` | 1 | `[(3, 1, [2])]` |
| `"blue"` | 1 | `[(2, 1, [0])]` |
| `"delta"` | 1 | `[(2, 1, [2])]` |
| `"flows"` | 1 | `[(1, 1, [2])]` |
| `"red"` | 1 | `[(1, 1, [0])]` |
| `"river"` | 3 | `[(1, 1, [1]), (2, 1, [1]), (3, 2, [0, 1])]` |

Each **posting** stores:
- **`docID`:** integer document identifier (strictly sorted for fast merging!).
- **`tf` (term frequency):** how many times the term appeared in that document (feeds BM25 scoring).
- **`[positions]`** (optional, needed for phrase/proximity queries): 0-based token offsets inside the document.
- **`df` (document frequency):** total count of documents containing the term (feeds IDF scoring and lets the optimiser process the **shortest** postings list first!).

### Storing the term dictionary: FSTs (Finite State Transducers)

For 10 million unique terms, storing the entire dictionary as plain strings or a B+tree wastes huge RAM. Modern Lucene stores term prefixes inside a compact **FST (Finite State Transducer)**—a compressed deterministic prefix/suffix graph kept entirely in RAM that maps each term directly to a byte offset in the postings file on disk! It simultaneously enables fast exact lookup, prefix scans, wildcards, and fuzzy edit-distance traversal.

### Immutable segments (the LSM parallel!)

Rewriting a sorted postings list inside a 50 GiB file every time one document changes would be unbearably slow. Instead, Lucene/Elasticsearch/OpenSearch borrows the exact same insight as LSM-trees ([[DB-08.02]]):

1. New documents accumulate inside an in-RAM buffer.
2. Periodically (e.g., every 1 second refresh), the buffer is flushed as a new **immutable segment**—a complete, tiny self-contained inverted index!
3. **Deletes** never rewrite old segments; they simply flip a bit in a compact **live-docs bitset** attached to the segment (and updates = delete + insert into a fresh segment).
4. Background **segment merges** combine several small segments into larger ones, stripping deleted docs and merging postings lists sequentially.
5. Queries search *all* live segments and combine their top-K results!

*(Notice the exact near-real-time trade-off: frequent refreshes make new documents searchable quickly but create more tiny segments to query and merge!)*

> [!pause] Pause and check
> Why do search engines assign compact sequential **internal integer `docID`s** (`0, 1, 2, ...` per segment) instead of storing your application's UUID string directly inside every postings list?
> <details class="answer">
> <summary>Reveal answer</summary>
> Sequential integer `docID`s take tiny sorted gaps (`1, 2, 1, 3, ...`) that compress down to just **1–3 bits per posting** (vs 16–36 bytes per UUID) and allow blazing-fast integer intersection and skip-table jumps. The mapping from internal `docID` back to your external UUID/JSON is fetched only once for the final top 10 winning hits!
> </details>
