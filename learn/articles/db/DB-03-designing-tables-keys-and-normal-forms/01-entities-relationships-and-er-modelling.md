---
id: DB-03.01
title: "Entities, relationships and ER modelling"
level: L2
hard: false
prereqs: ["DB-01"]
cues: ["ER diagram", "entity relationship model", "strong entity", "weak entity", "cardinality", "one to one", "one to many", "many to many", "junction table", "associative entity", "natural key", "surrogate key", "total participation"]
---

Before writing a single `CREATE TABLE`, good database designers draw the domain as an **Entity-Relationship (ER) model**. Separating conceptual modelling from SQL syntax lets you catch missing rules, wrong cardinalities, and awkward hierarchies while changes still cost five seconds on a whiteboard.

![Normalisation progression from 1NF through 2NF and 3NF to BCNF, showing how repeating groups, partial dependencies, transitive dependencies, and non-superkey determinants are removed.](img/overview.svg)

### Core building blocks

- **Entity set:** a collection of distinguishable real-world things (`Student`, `Course`, `Order`). Becomes a table.
- **Attribute:** a property of an entity (`name`, `email`, `price_cents`). Becomes a column. Watch for composite attributes (address parts) and derived attributes (age, which goes stale—store `date_of_birth` instead).
- **Relationship:** an association between entities (`enrolls_in`, `placed_by`).
- **Weak entity:** an entity whose identity depends on a parent owner entity (e.g., `OrderLine` identified by `(order_id, line_number)`). Its primary key includes the owner's foreign key, usually with `ON DELETE CASCADE`.

### Mapping cardinalities to SQL tables

Cardinality asks: *how many rows on side B can link to one row on side A, and vice versa?* Participation asks: *must every row link to at least one partner?*

| relationship | SQL mapping | constraint details |
|---|---|---|
| $1:1$ (e.g., user $\leftrightarrow$ profile) | merge into one table, or put FK + `UNIQUE` on the optional side | keeps `NULL`s out of core table |
| $1:N$ (e.g., customer $\to$ orders) | put FK on the **$N$ side** (`orders.customer_id`) | `NOT NULL` if participation is total |
| $N:M$ (e.g., student $\leftrightarrow$ course) | create a **junction table** (`enrollments`) | composite PK `(student_id, course_id)` + any edge attributes (`grade`, `enrolled_at`) |

```sql
CREATE TABLE enrollments (
    student_id  INTEGER NOT NULL REFERENCES students(id) ON DELETE CASCADE,
    course_id   INTEGER NOT NULL REFERENCES courses(id)  ON DELETE RESTRICT,
    enrolled_at TEXT    NOT NULL,
    grade       TEXT,
    PRIMARY KEY (student_id, course_id)
);
```

Notice that relationship attributes like `grade` or `enrolled_at` belong strictly on the **junction table**, not on `students` or `courses`. If you ever feel tempted to add `course_1_id`, `course_2_id`, `course_3_id`, stop—you need a junction table.

### Natural keys versus surrogate keys

A **natural key** comes from the domain itself (an ISO country code `'IN'`, an ISBN, a stock ticker). A **surrogate key** is an invented identifier (auto-incrementing `BIGINT` or random UUIDv4/UUIDv7).

| criterion | natural key | surrogate key |
|---|---|---|
| readability in joins/logs | high | low (requires joining to see name) |
| stability over time | risky (emails, SKUs, names change) | immutable |
| size & index locality | can be wide strings | compact 8-byte integer / 16-byte UUIDv7 |
| duplicate prevention | automatic | must still add `UNIQUE` on natural key |

> [!why] Best practice: surrogate PK + `UNIQUE` natural constraint
> Using `id BIGINT PRIMARY KEY` as the foreign-key target means renaming a customer's email updates **one cell** instead of cascading across millions of orders. Adding `email TEXT NOT NULL UNIQUE` preserves real-world integrity so duplicates still cannot sneak in.

### Modelling subtype hierarchies (ISA)

When a table has variants—say `Vehicle` with subtypes `Car` (`num_doors`) and `Truck` (`payload_kg`)—three standard patterns exist:
1. **Single-table inheritance:** one table with nullable subtype columns and a `type` discriminator. Fast reads, no joins, weak `NOT NULL` guarantees (add `CHECK` constraints!).
2. **Class-table inheritance:** one base `vehicles` table plus `cars` and `trucks` tables whose PK is also an FK to `vehicles(id)`. Clean constraints, needs joins.
3. **Concrete-table inheritance:** separate `cars` and `trucks` tables repeating base columns. Good only when queries rarely span all vehicles.

> [!pause] Pause and check
> In a library schema, a member can borrow the same book on two different dates. Why does `PRIMARY KEY (member_id, book_id)` fail for the `loans` table?
> <details class="answer">
> <summary>Reveal answer</summary>
> A composite primary key of `(member_id, book_id)` allows only *one* loan row per member-book pair across all time. To record borrowing history, `loans` must become a first-class entity with either a surrogate `loan_id` primary key or a composite key including `borrowed_at` (e.g., `(member_id, book_id, borrowed_at)`).
> </details>
