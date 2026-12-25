## The 60-second version

Good schema design stores each independent fact in exactly one place so updates can never contradict themselves. You start with an **entity-relationship model**, identify **functional dependencies** ($X \to Y$) and **candidate keys**, and decompose tables until they satisfy **3NF** or **BCNF**—then denormalise *only* when measured read performance demands it.

```text
Unnormalised -> 1NF (atomic values, no repeating groups)
             -> 2NF (no partial dependency on part of a composite key)
             -> 3NF (no transitive dependency of non-key on key)
             -> BCNF (every non-trivial FD determinant is a superkey)
             -> 4NF (no non-trivial independent multivalued dependencies)
```

- Translate entities, relationships ($1:1$, $1:N$, $N:M$), weak entities, and junction tables carefully from requirements into SQL tables and constraints ([[DB-03.01]]).
- Use **attribute closure** $X^+$ and Armstrong's axioms to find every candidate key and minimal cover ([[DB-03.02]]).
- 1NF, 2NF, and 3NF eliminate update, insertion, and deletion anomalies while guaranteeing a **lossless** and **dependency-preserving** schema ([[DB-03.03]]).
- BCNF eliminates *all* functional-dependency redundancy but may occasionally sacrifice dependency preservation ([[DB-03.04]]).
- 4NF stops independent multi-valued facts from forming a Cartesian product in one table; deliberate denormalisation trades write complexity for read speed ([[DB-03.05]]).

## Use this when

**Designing a new database from scratch.** Model entities and cardinalities first, choose stable primary keys, and check every non-key column against the key ([[DB-03.01]], [[DB-03.03]]).

**An update touches multiple rows and leaves stale copies behind.** You have a functional dependency whose left-hand side is not a key—normalise by extracting that determinant into its own table ([[DB-03.03]], [[DB-03.04]]).

**You can't insert a new category/supplier/author without inventing a fake product/order.** That is an insertion anomaly caused by bundling two entities in one table ([[DB-03.03]]).

**A table stores comma-separated tags or `phone1, phone2, phone3`.** Break 1NF violations into a child table ([[DB-03.03]]).

**Queries join five tables and a measured hot path is too slow.** Consider targeted denormalisation, summary tables, or materialised views—backed by triggers or transactional updates ([[DB-03.05]]).

**Not this topic:** writing complex joins and aggregations belongs in [[DB-02]]; speeding up normalised joins with indexes belongs in [[DB-04]].

### Moving a class once

A timetable repeats the room number beside every student in a class. The class moves from room 4 to room 9. What happens if you change twenty-nine of the thirty rows?

The database now gives two answers to a question that should have one. If each class has one room, the class ID alone determines that room. Put the room beside the class ID in a class table. Enrolments can refer to the class, so a move requires one edit and everyone sees it.

## When you're stuck on a problem like this

Follow a disciplined decomposition checklist:

1. **List every attribute and real-world functional dependency $X \to Y$.** Ask: "If two rows agree on $X$, must they *always* agree on $Y$?" Never guess FDs from a tiny sample table—use domain rules ([[DB-03.02]]).
2. **Compute candidate keys via closure.** Any attribute that never appears on an RHS must belong to every candidate key ([[DB-03.02]]).
3. **Check the mantra for 3NF:** every non-key column depends on *the key, the whole key, and nothing but the key*.
4. **Verify lossless join.** When splitting $R$ into $R_1$ and $R_2$, check that $R_1 \cap R_2$ is a superkey of $R_1$ or $R_2$ ([[DB-03.04]]).
5. **Enforce every surviving rule with constraints** (`PRIMARY KEY`, `UNIQUE`, `FOREIGN KEY`, `NOT NULL`, `CHECK`).

### Quick comparison of normal forms

| normal form | forbids | lossless? | dependency-preserving? |
|---|---|---|---|
| 1NF | repeating groups / non-atomic cells | N/A | N/A |
| 2NF | partial dependency on part of a candidate key | yes | yes |
| 3NF | transitive dependency (non-key -> non-key) | yes | always guaranteed |
| BCNF | any non-trivial FD $X \to Y$ where $X$ is not a superkey | yes | not always |
| 4NF | non-trivial MVD `X ↠ Y` where $X$ is not a superkey | yes | not always |

## Cheat card

**Key taxonomy:**
- **Superkey:** any attribute set $S$ with $S^+ = R$ (uniquely identifies a row).
- **Candidate key:** a minimal superkey (no proper subset is a superkey).
- **Primary key:** the chosen candidate key for row identity.
- **Prime attribute:** belongs to *at least one* candidate key.
- **Surrogate key:** synthetic ID (integer/UUID) with no business meaning; **natural key:** real-world attribute (e.g., ISBN, ISO country code).

**Three anomalies of bad schemas:**
- **Update anomaly:** changing one fact requires updating many rows; missing one creates contradiction.
- **Insert anomaly:** cannot record fact A without simultaneously having fact B.
- **Delete anomaly:** deleting the last row of B accidentally erases fact A.

**Rule of thumb:** aim for **3NF/BCNF by default** for OLTP databases. Use **junction tables** for every $N:M$ relationship. Never use mutable user data (email, name) as a foreign-key target. Add `UNIQUE` constraints on real natural keys even when using a surrogate `id` primary key.
