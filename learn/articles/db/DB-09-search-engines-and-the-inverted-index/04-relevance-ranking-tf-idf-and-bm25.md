---
id: DB-09.04
title: "Relevance ranking: TF-IDF and BM25"
level: L4
hard: true
prereqs: ["DB-09.02"]
cues: ["TF-IDF", "Okapi BM25", "BM25", "inverse document frequency", "term frequency saturation", "length normalisation", "k1 parameter", "b parameter", "field boosting", "query vs filter"]
---

Matching documents is only half the problem. When 50,000 pages contain the word `"python"`, the user wants the **10 most relevant** pages first—not 10 arbitrary matches sorted by `docID`.

### Why naive term frequency fails

Counting raw occurrences (`score = tf`) breaks immediately in three ways:
1. **Common words dominate:** `"the"` or `"guide"` occurring 20 times crushes a rare, informative term like `"deadlock"` occurring once!
2. **Keyword stuffing / diminishing returns:** a page repeating `"pizza"` 100 times is *not* 100× better than a page mentioning `"pizza"` 10 times.
3. **Long documents cheat:** a 10,000-word book mentions almost every word more often than a crisp 200-word tutorial!

### TF-IDF: balancing frequency and rarity

**TF-IDF** multiplies how often a term appears in the document (**TF**) by how rare the term is across the entire collection of $N$ documents (**IDF**):

$$\text{IDF}(t) = \ln \left( \frac{N - \text{df}(t) + 0.5}{\text{df}(t) + 0.5} + 1 \right)$$

(Notice several smooth variants exist; adding $+1$ inside $\ln$ ensures IDF never turns negative when a term appears in over half the corpus.)

- Common word (`df` $\approx N$): IDF $\approx 0$ (nearly ignored!).
- Rare word (`df` $= 5$ out of $N = 10^6$): IDF $\approx 12$ (huge boost!).

### Okapi BM25: the industry gold standard

**BM25** (Robertson & Zaragoza, still the default ranking formula in Lucene, Elasticsearch, OpenSearch, and DuckDB FTS!) fixes TF-IDF's two remaining flaws—**TF saturation** and **document length bias**:

$$\text{BM25}(D, Q) = \sum_{t \in Q} \text{IDF}(t) \cdot \frac{f(t, D) \cdot (k_1 + 1)}{f(t, D) + k_1 \cdot \left(1 - b + b \cdot \frac{|D|}{\text{avgdl}}\right)}$$

where:
- $f(t, D)$ is the term frequency of $t$ in document $D$.
- $|D|$ is the length of $D$ (in tokens), and $\text{avgdl}$ is the average document length across the index.
- **$k_1 \ge 0$ (default $\approx 1.2$):** controls **term-frequency saturation**. As $f \to \infty$, the fraction asymptotes strictly to $(k_1 + 1)$! Repeating `"pizza"` 100 times gives almost the same score as repeating it 10 times. Setting $k_1 = 0$ turns BM25 into pure binary match/no-match (ignoring frequency).
- **$b \in [0, 1]$ (default $\approx 0.75$):** controls **length normalisation**. At $b = 1$, long documents are penalized fully relative to $\text{avgdl}$; at $b = 0$, length is ignored (useful for short uniform fields like tags or titles!).

### Worked intuition check

Suppose $k_1 = 1.2, b = 0.75$, and doc length equals average ($|D| = \text{avgdl}$, so the length factor is $1.0$):
- $f = 1 \implies \frac{1 \times 2.2}{1 + 1.2} = 1.00$
- $f = 3 \implies \frac{3 \times 2.2}{3 + 1.2} = 1.57$ (3× occurrences = only +57% score!)
- $f = 10 \implies \frac{10 \times 2.2}{10 + 1.2} = 1.96$
- $f = 100 \implies \frac{100 \times 2.2}{100 + 1.2} = 2.17$ (hard ceiling at **$2.20$**!)

### Real-world ranking signals beyond BM25

- **Field boosting:** boost `title^3`, `tags^2`, `body^1` so matching a headline beats matching a footnote.
- **Filter vs Query clauses:** put exact non-ranking constraints (`in_stock = true`, `price <= 500`) in **`filter` context**—they skip BM25 scoring completely and get cached as reusable bitsets!
- **Modern hybrid search:** combine **BM25 (lexical)**—unbeatable for exact codes, rare names, and jargon—with **dense vector embeddings (semantic)** via **Reciprocal Rank Fusion (RRF)** so `"automobile repair"` still finds `"car mechanic"`!

> [!pause] Pause and check
> Why does a **short product title field** (3–8 words) often work better with a lower BM25 $b$ (e.g., `b = 0.25`) than a long article body (`b = 0.75`)?
> <details class="answer">
> <summary>Reveal answer</summary>
> In long articles, length mostly adds irrelevant fluff, so strong length normalization ($b = 0.75$) rightly penalizes verbose documents. In concise titles, extra words are usually *important disambiguators* (model number, color, brand)—penalizing a 9-word exact title heavily compared to a 3-word vague title hurts relevance!
> </details>
