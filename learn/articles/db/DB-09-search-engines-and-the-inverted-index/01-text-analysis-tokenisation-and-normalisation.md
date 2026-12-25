---
id: DB-09.01
title: "Text analysis, tokenisation and normalisation"
level: L3
hard: false
prereqs: ["STR-01"]
cues: ["tokenisation", "tokenization", "text analysis", "analyzer", "stemming", "Porter stemmer", "lemmatization", "stopwords", "case folding", "accent folding", "synonyms", "n-grams"]
---

Before a single word enters an inverted index, raw text must be turned into searchable **terms**. That transformation pipeline is called **analysis**—and subtle bugs here ruin search relevance faster than any infrastructure issue.

![Inverted index mapping sorted dictionary terms such as query to sorted posting lists storing document IDs, term frequencies, and token positions.](img/overview.svg)

### The four-stage analysis pipeline

```text
Raw text:   "The Quick Brown Foxes aren't jumping over café walls!"
   | 1. Character filters  (strip HTML tags, map "&" -> "and", Unicode NFC)
   v
"The Quick Brown Foxes aren't jumping over café walls!"
   | 2. Tokeniser          (split on whitespace/punctuation boundaries)
   v
["The", "Quick", "Brown", "Foxes", "aren't", "jumping", "over", "café", "walls"]
   | 3. Token filters      (lowercase, accent fold, stopwords, stem)
   v
["quick", "brown", "fox", "jump", "cafe", "wall"]
```

### Stemming versus lemmatisation

- **Stemming** (e.g., **Porter stemmer**, Snowball) chops off suffixes heuristically using simple rules: `jumping -> jump`, `studies -> studi`, `relational -> relat`. Fast, tiny, language-specific—but occasionally produces ugly non-words and can **over-stem** (`universe` and `university` both $\to$ `univers`!) or **under-stem** (`mouse` vs `mice`).
- **Lemmatisation** uses a dictionary and morphological/part-of-speech analysis to return the true base dictionary lemma: `better -> good`, `mice -> mouse`, `studies -> study`. Higher linguistic accuracy, heavier CPU/dictionary cost.

### Stopwords: remove carefully

High-frequency function words (`the`, `is`, `of`, `and`) appear in almost every document and historically bloated postings lists. Modern engines often **keep** stopwords in compressed postings (or downweight them automatically via low **IDF**, [[DB-09.04]]!) because stripping them breaks exact phrases like `"to be or not to be"`, `"vitamin A"`, and `"The Who"`.

### Index-time versus query-time symmetry

> [!watch] Asymmetric analyzers silently break search!
> If you lowercase and stem at **index time** (`"Running"` stored as `"run"`), then searching literally for `"Running"` *without* running the same analyzer at **query time** looks up `"Running"` in the dictionary and finds **zero matches**!
>
> Always run compatible normalization at both index and query time. One intentional exception is **synonyms** (`"js" -> "javascript"`): expanding synonyms at query time avoids re-indexing every document when you add a new synonym later!

### Structured fields: `text` vs `keyword`

Not every string should be tokenized:
- **`text` (analyzed):** article bodies, book descriptions, user reviews.
- **`keyword` (exact, unanalyzed):** order IDs (`ORD-2026-009`), SKUs, email addresses, ISO country codes (`IN`), tags.

Running an analyzer on `"C++"` or `"user_42@example.com"` strips punctuation and splits identifiers into garbage fragments.

> [!pause] Pause and check
> Suppose a user searches `"Java"` and your analyzer indexed `"JavaScript"` as `"javascript"` and `"Java"` as `"java"`. Should a search for `"Java"` match `"JavaScript"`? What if you want autocomplete as the user types `"jav"`?
> <details class="answer">
> <summary>Reveal answer</summary>
> No for general search (different technologies; precision matters!). For **autocomplete**, add a separate **edge n-gram** subfield (`"j", "ja", "jav", "java", ...`) used at *index time* (with a plain keyword/lowercase analyzer at *query time* so typing `"jav"` matches the `"jav"` token directly without matching arbitrary substrings).
> </details>
