## The 60-second version

A relational database asks *"which rows equal `'River Maps'`?"* A **search engine** asks *"which of 100 million documents best match `'river maping'`—and in what ranked order?"* It solves this in milliseconds using a **text-analysis pipeline** feeding an **inverted index** (mapping every term to a sorted, compressed **postings list** of document IDs) and scoring candidates with **BM25**.

```text
Forward map (slow scan):   Doc 1 -> "quick brown fox",  Doc 2 -> "brown dog"
Inverted index (fast):     "brown" -> [1, 2]
                           "dog"   -> [2]
                           "fox"   -> [1]
                           "quick" -> [1]
```

- **Analysis** normalises raw text (tokenise, lowercase, ASCII-fold, remove stopwords, stem/lemmatise) identically at index time *and* query time ([[DB-09.01]]).
- The **inverted index** flips `doc -> terms` into `term -> sorted postings list` storing `(docID, termFreq, [positions])` inside immutable **segments** ([[DB-09.02]]).
- **Boolean evaluation** intersects sorted postings lists shortest-first using **skip pointers** and compresses docIDs with **delta (gap) encoding + variable-byte / bit-packing** ([[DB-09.03]]).
- **Relevance ranking** progresses from naive term counts to **TF-IDF** to **Okapi BM25**, which adds **term-frequency saturation** ($k_1$) and **document-length normalisation** ($b$) ([[DB-09.04]]).
- **Phrase queries** check adjacent positions, **fuzzy queries** walk Levenshtein automata over an FST term dictionary, and **distributed search** shards indexes with scatter-gather merging ([[DB-09.05]]).

## Use this when

**`LIKE '%word%'` scans millions of rows and still misses plurals, typos, and ranking.** Use an inverted index (Elasticsearch, OpenSearch, Typesense, Meilisearch, or PostgreSQL `tsvector` + GIN for modest scale) ([[DB-09.02]], [[DB-09.04]]).

**Users complain that irrelevant long documents outrank concise exact matches.** Tune **BM25** length normalisation $b$ and field boosts (e.g., boost `title` 3× over `body`) ([[DB-09.04]]).

**Queries return zero results because of casing, punctuation, or inflections (`running` vs `run`).** Inspect your index-time and query-time analyzers—mismatch between them breaks matching silently ([[DB-09.01]]).

**You need autocomplete, spell-correction, or `"exact phrase"` matching.** Combine positional postings, edge n-grams, and FST fuzzy matching ([[DB-09.05]]).

**Not this topic:** primary transactional source of truth belongs in a relational database ([[DB-01]], [[DB-05]]); search indexes should be derived, rebuildable views!

### Finding pages with both words

Pages 1, 4 and 9 mention rain. Pages 2, 4 and 9 mention garden. To find pages containing both, line up the two ordered lists. Which pointer should move first?

Advance past 1 because the other list already starts at 2. Then advance past 2 because the first list has reached 4. Both remaining entries match, giving 4 and 9. To answer whether rain comes immediately before garden, you also need the positions of the words within each page.

## When you're stuck on a problem like this

Debug search quality and speed step by step:

1. **Test the analyzer on both document and query.** Did `"C++"` become `"c"`? Did stopwords wipe out `"to be or not to be"`? ([[DB-09.01]]).
2. **Recall too low (missing obvious docs)?** Add synonyms, relax `AND` to `OR` with `minimum_should_match`, add stemming or fuzzy edit distance 1–2 ([[DB-09.01]], [[DB-09.05]]).
3. **Precision too low (junk at top)?** Switch from plain counts to BM25, add phrase-match boost, boost title/tags, and filter strictly with non-scored `filter` clauses (cached bitsets!) ([[DB-09.04]]).
4. **Slow tail latency?** Check deep pagination (`FROM 100000` is expensive—use `search_after`), unselective wildcard leading queries, and segment count ([[DB-09.03]], [[DB-09.05]]).

## Cheat card

**Okapi BM25 formula:**
$$\text{BM25}(D, Q) = \sum_{t \in Q} \text{IDF}(t) \cdot \frac{f(t, D) \cdot (k_1 + 1)}{f(t, D) + k_1 \cdot \left(1 - b + b \cdot \frac{|D|}{\text{avgdl}}\right)}$$

- Typical defaults: $k_1 \approx 1.2\text{–}2.0$ (controls TF saturation), $b \approx 0.75$ (controls length penalty).
- **Inverted index segment model (Lucene):** immutable append-only segments + background merge (just like LSM-trees in [[DB-08.02]]!) + tombstone bitset for deletes.
- **Golden rule:** never query exact IDs, SKUs, or tags through a stemmed full-text analyzer—mark them as exact `keyword` fields!
