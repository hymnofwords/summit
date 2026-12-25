---
id: DB-03.03
title: "First, second and third normal forms"
level: L3
hard: false
prereqs: ["DB-03.02"]
cues: ["1NF", "2NF", "3NF", "partial dependency", "transitive dependency", "update anomaly", "insert anomaly", "delete anomaly", "atomic values", "3NF synthesis", "normalisation example"]
---

The classic normal forms progressively forbid specific kinds of redundancy caused by functional dependencies. You can remember 1NF through 3NF by the famous oath: *every non-key attribute must depend on **the key** (1NF/2NF), **the whole key** (2NF), and **nothing but the key** (3NF), so help me Codd.*

### First Normal Form (1NF): atomic values and no repeating groups

A table is in **1NF** when:
- Every column holds a single **atomic** (indivisible) value from its domain—no comma-separated lists like `"sql,python,git"` and no nested repeating arrays.
- There are no numbered repeating column groups like `phone1, phone2, phone3`.
- Every row is uniquely identifiable (a primary key exists) and row order carries no hidden meaning.

**Why violating 1NF hurts:** searching for students who know `"sql"` becomes fragile substring matching, counting skills is painful, and adding a fourth phone number requires `ALTER TABLE`. Fix it by creating a child table (`user_phones(user_id, phone)`).

> [!watch] What "atomic" really means
> A `full_name` or `DATE` column is fine if your queries always treat it as one unit. Atomicity depends on **how the domain queries and updates the value**: if you sort by last name or filter by city, split them into separate columns.

### Second Normal Form (2NF): eliminate partial dependencies

A relation in 1NF is in **2NF** if no **non-prime** attribute is functionally dependent on a *proper subset* of any candidate key.

Notice that any table with a **single-column candidate key** is automatically in 2NF! Partial dependencies happen only with **composite** keys.

**Classic violation:** `enrollments(student_id, course_id, grade, course_title, credits)` with candidate key `(student_id, course_id)`:
- `(student_id, course_id)` $\to$ `grade` (full dependency—good).
- `course_id` $\to$ `course_title, credits` (**partial dependency**—depends on only half the key!).

Anomalies hit immediately: changing a course title requires updating 200 student rows; you cannot add a new course until a student enrolls; deleting the last student erases the course.

**Fix:** split into:
- `courses(course_id PK, course_title, credits)`
- `enrollments(student_id, course_id, grade, PK (student_id, course_id))`

### Third Normal Form (3NF): eliminate transitive dependencies

A relation in 2NF is in **3NF** if for **every non-trivial** functional dependency $X \to A$ in $F^+$, at least one of two conditions holds:
1. $X$ is a **superkey** of $R$, **OR**
2. $A$ is a **prime** attribute (part of some candidate key).

Without the second escape clause, you have **BCNF** (next section). The classic 3NF violation is a **transitive dependency**: `PK -> non-key -> non-key`.

**Example:** `employees(emp_id PK, emp_name, dept_id, dept_name, dept_budget)`:
- `emp_id` $\to$ `dept_id`
- `dept_id` $\to$ `dept_name, dept_budget`

Here `dept_id` is not a superkey, and `dept_name` is non-prime. Repeating `dept_budget` on every employee invites contradiction.

**Fix:** extract `departments(dept_id PK, dept_name, dept_budget)` and keep `employees(emp_id PK, emp_name, dept_id FK)`.

### The 3NF synthesis algorithm

Bernstein's synthesis algorithm guarantees a schema that is **in 3NF**, **lossless-join**, AND **dependency-preserving** in polynomial time:

1. Compute a canonical cover $F_c$ of $F$.
2. For each FD $X \to Y$ in $F_c$ (grouping FDs sharing the same LHS $X$), create a table $R_i = X \cup Y$.
3. If no created table contains a candidate key of the original $R$, add one table containing any candidate key $K$.
4. Drop any table that is a subset of another table.

> [!pause] Pause and check
> Suppose `orders(order_id PK, product_id, unit_price)` stores `unit_price` copied from `products.current_price` at the moment the order was placed. Does storing `unit_price` on `orders` violate 3NF?
> <details class="answer">
> <summary>Reveal answer</summary>
> No! It is a classic semantic distinction: `product_id -> current_price` holds on `products`, NOT `product_id -> historical_unit_price_on_order`. Because a product's price changes over time, `unit_price` depends on `order_id` (and `product_id` for line items), representing a **historical snapshot fact**—not redundancy.
> </details>
