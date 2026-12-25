---
id: DB-03.05
title: "Multivalued dependencies, 4NF and denormalisation"
level: L5
hard: true
prereqs: ["DB-03.04"]
cues: ["4NF", "fourth normal form", "multivalued dependency", "MVD", "5NF", "star schema", "denormalisation", "materialised view", "read replica", "OLTP vs OLAP"]
---

A table can satisfy **BCNF**—having no functional dependencies left except superkeys—and *still* suffer massive redundancy when it stores **two independent multi-valued facts** about the same entity.

### Multivalued dependencies (MVDs) and 4NF

Suppose a `developer` has multiple `languages` (`Python`, `Go`) and multiple `certifications` (`AWS`, `CKA`). You cram them into a single table `dev_profile(dev, lang, cert)`. Because neither `lang` nor `cert` determines the other, the only candidate key is all three columns `(dev, lang, cert)`—so there are **no non-trivial FDs**, and the table is trivially in BCNF!

Yet to avoid contradicting yourself about which combinations exist, you must store the **Cartesian product**:

| dev | lang | cert |
|---|---|---|
| Maya | Python | AWS |
| Maya | Python | CKA |
| Maya | Go | AWS |
| Maya | Go | CKA |

If Maya learns 10 languages and earns 5 certifications, one developer explodes into $10 \times 5 = 50$ rows. Adding one new language forces inserting 5 separate rows.

This pattern is a **multivalued dependency (MVD)**, written **`dev ↠ lang`**: for a fixed `dev`, the set of associated `lang` values is completely independent of the set of `cert` values (so `dev ↠ cert` holds symmetrically).

> [!why] Definition of Fourth Normal Form (4NF)
> A relation $R$ is in **4NF** if for every non-trivial MVD `X ↠ Y` in $R$ (meaning $Y \not\subseteq X$ and $X \cup Y \neq R$), **$X$ is a superkey of $R$**.

**Fix:** split the two independent facts into two clean tables:
- `dev_languages(dev, lang, PK (dev, lang))`
- `dev_certs(dev, cert, PK (dev, cert))`

Now 10 languages and 5 certifications take $10 + 5 = 15$ rows instead of $50$.

(Beyond 4NF sits **5NF / Project-Join Normal Form**, addressing rare 3-way cyclic join dependencies where a table can be reconstructed losslessly only by joining three projections together.)

### OLTP versus OLAP: why not normalise everything forever?

| workload | goal | preferred schema style |
|---|---|---|
| **OLTP** (apps, orders, banking) | fast small reads/writes, zero anomalies | normalised **3NF / BCNF / 4NF** |
| **OLAP** (analytics, dashboards) | fast scans and aggregations over millions of rows | **star schema** / snowflake / wide columnar tables |

In an analytical **star schema**, a large central **fact table** (`sales`: `date_id, product_id, store_id, qty, amount`) joins to a handful of deliberately denormalised **dimension tables** (`dim_product` merging product, brand, and category into one wide table). Queries touch fewer joins and read predictably.

### Deliberate denormalisation: when and how

**Denormalisation** is intentionally introducing controlled redundancy to speed up a *measured* read bottleneck. It is never free: every redundant copy converts read cost into **write complexity, extra storage, and drift risk**.

Common legitimate patterns:
1. **Cached aggregates:** storing `posts.comment_count` or `accounts.balance` updated atomically inside the same transaction (or trigger) as the child insert/delete.
2. **Precomputed summary tables / materialised views:** daily revenue rollups refreshed incrementally or on a schedule.
3. **Read-heavy snapshot copies:** embedding `author_display_name` on a comment feed to avoid joining millions of rows (accepting eventual staleness or async backfill on rename).

> [!watch] Discipline before denormalising
> Check cheaper fixes first: add the right index ([[DB-04]]), rewrite an $N+1$ query, tune pagination, or put a short-lived cache in front. Denormalise **only with a benchmark** proving the join is the bottleneck—and document the exact source of truth plus a reconciliation job to detect drift.

> [!pause] Pause and check
> A `courses(course, textbook, instructor)` table records textbooks used by a course and instructors who teach it. Assume any instructor of the course can use any textbook of the course. What normal form is it in, and how should it be split?
> <details class="answer">
> <summary>Reveal answer</summary>
> The only candidate key is `(course, textbook, instructor)`, so it satisfies **BCNF**, but it violates **4NF** because of the independent MVDs `course ↠ textbook` and `course ↠ instructor`. Split it into `course_textbooks(course, textbook)` and `course_instructors(course, instructor)`.
> </details>
