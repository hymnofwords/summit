---
id: DB-02.02
title: "Join types and multi-table queries"
level: L2
hard: false
prereqs: ["DB-02.01"]
cues: ["INNER JOIN", "LEFT JOIN", "RIGHT JOIN", "FULL OUTER JOIN", "CROSS JOIN", "self join", "ON vs WHERE", "fan-out", "chasm trap", "unmatched rows", "three-table join", "NULL padding"]
---

Every join answers the same design question: *when a row on one side finds zero partners on the other side, should it disappear or stay padded with `NULL`?* Choosing the wrong answer is the most common source of silently wrong reports.

### The join family side by side

Consider two tiny tables: `customers(id, name)` with rows `(1, Asha)`, `(2, Ben)`, `(3, Chitra)`, and `orders(id, customer_id, total)` with rows `(10, 1, 50)`, `(11, 1, 30)`, `(12, 99, 20)`. Customer 99 does not exist (perhaps a dirty import), and Ben and Chitra have no orders.

| join | rows emitted for example | unmatched left kept? | unmatched right kept? |
|---|---|---|---|
| `INNER JOIN` | `(Asha, 50)`, `(Asha, 30)` | no | no |
| `LEFT JOIN` | above + `(Ben, NULL)`, `(Chitra, NULL)` | yes | no |
| `RIGHT JOIN` | inner rows + `(NULL, 20)` | no | yes |
| `FULL OUTER JOIN` | inner rows + Ben, Chitra + `(NULL, 20)` | yes | yes |
| `CROSS JOIN` | all $3 \times 3 = 9$ combinations | N/A | N/A |

Notice that `A RIGHT JOIN B` is always equivalent to `B LEFT JOIN A`. Most teams prefer `LEFT JOIN` chains exclusively because reading top-to-bottom from the anchor table is easier to verify.

```sql
-- Every customer and their order count (including customers with zero orders)
SELECT c.id, c.name, COUNT(o.id) AS order_count, COALESCE(SUM(o.total), 0) AS spent
FROM customers c
LEFT JOIN orders o ON o.customer_id = c.id
GROUP BY c.id, c.name
ORDER BY c.id;
```

Notice `COUNT(o.id)` rather than `COUNT(*)`. For Ben, the `LEFT JOIN` emits `(2, 'Ben', NULL)`. `COUNT(*)` counts rows and would wrongly report `1`; `COUNT(o.id)` ignores `NULL` and rightly reports `0`.

### `ON` versus `WHERE` in outer joins

In an `INNER JOIN`, placing a filter on `o` inside `ON` or inside `WHERE` produces the exact same result. In a `LEFT JOIN`, the difference is dramatic:

```sql
-- Keeps ALL customers; attaches only 2026 orders (NULL otherwise)
SELECT c.name, o.id, o.total
FROM customers c
LEFT JOIN orders o
  ON o.customer_id = c.id AND o.year = 2026;

-- WRONG if you wanted zero-order customers: WHERE drops NULL-padded rows!
SELECT c.name, o.id, o.total
FROM customers c
LEFT JOIN orders o
  ON o.customer_id = c.id
WHERE o.year = 2026;
```

> [!watch] The silent `LEFT JOIN` killer
> Because `NULL = 2026` evaluates to `UNKNOWN` (not `TRUE`), the `WHERE` clause discards every customer without a 2026 order. The query behaves like an `INNER JOIN` even though the keyword still reads `LEFT JOIN`.

### Self joins and non-equijoins

A **self join** pairs a table with itself using two distinct aliases. It is ideal for hierarchies (employees and managers) or comparing pairs of rows in the same table:

```sql
SELECT e.name AS employee, m.name AS manager
FROM employees e
LEFT JOIN employees m ON m.id = e.manager_id;
```

A **non-equijoin** uses inequalities (`<`, `<=`, `BETWEEN`) in `ON`, such as matching timestamps against validity intervals (`t.ts BETWEEN p.valid_from AND p.valid_to`) or generating unique unordered pairs (`a.id < b.id`). Always check interval boundary semantics (half-open `[start, end)` prevents double-matching boundary instants).

### Fan-out and chasm traps in multi-table joins

When joining three tables where one parent has two independent $1:N$ children—say `orders` with 2 `payments` and 3 `shipments`—joining all three directly emits $2 \times 3 = 6$ rows for that single order. Calling `SUM(p.amount)` counts every payment three times!

The fix is always the same: aggregate each $1:N$ branch down to the parent key *before* joining:

```sql
WITH pay AS (
    SELECT order_id, SUM(amount) AS paid FROM payments GROUP BY order_id
),
ship AS (
    SELECT order_id, COUNT(*) AS parcels FROM shipments GROUP BY order_id
)
SELECT o.id, COALESCE(pay.paid, 0) AS paid, COALESCE(ship.parcels, 0) AS parcels
FROM orders o
LEFT JOIN pay  ON pay.order_id  = o.id
LEFT JOIN ship ON ship.order_id = o.id;
```

> [!pause] Pause and check
> A `LEFT JOIN` chains `customers c LEFT JOIN orders o ON ... INNER JOIN line_items li ON li.order_id = o.id`. What happens to customers with no orders?
> <details class="answer">
> <summary>Reveal answer</summary>
> They are dropped! For a zero-order customer, `o.id` is `NULL`, which fails to match any `li.order_id` in the subsequent `INNER JOIN`. Either make the second join a `LEFT JOIN` as well, or join `orders` and `line_items` inside a subquery first and `LEFT JOIN` that result to `customers`.
> </details>
