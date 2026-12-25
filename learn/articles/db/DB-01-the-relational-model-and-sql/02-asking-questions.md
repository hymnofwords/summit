---
id: DB-01.02
title: "Asking questions: SELECT, filtering and grouping"
level: L1
hard: false
prereqs: [DB-01.01]
cues: ["SELECT statement", "WHERE clause", "ORDER BY", "LIMIT", "COUNT SUM AVG MIN MAX", "GROUP BY", "HAVING", "DISTINCT", "LIKE pattern", "aggregate function", "difference between WHERE and HAVING", "SQL query order of execution", "sorting query results", "top n query"]
---

> [!story] The question, not the method
> In a large warehouse a manager can ask for things in two ways. She can tell an assistant: go to aisle one, look at every box, set aside the red ones, count them, walk to aisle two. Or she can say: how many red boxes do we have? The second is shorter, and it is better too, because an assistant who knows that red boxes are all on one shelf can walk straight there. She said what she wanted and left him free to find the quickest way.

SQL, the language of relational databases, is the second kind of instruction. You describe the result you want. The database decides how to get it, which is why the same query can become faster after an index is added without a single character of it changing.

This lesson covers asking questions of one table: choosing columns and rows, sorting, and summarising. The examples use the books table from the previous lesson, and every result shown was produced by running the query.

### The picture: a production line

> [!picture] Rows flow through stations
> A query is a series of steps, each passing a smaller or reshaped table to the next.
>
> | On the line | In the query |
> |---|---|
> | the store room | `FROM`: which table |
> | a gate that rejects some items | `WHERE`: which rows |
> | sorting items into bins | `GROUP BY` |
> | a gate that rejects whole bins | `HAVING` |
> | labelling what leaves | `SELECT`: which columns and calculations |
> | lining the parcels up | `ORDER BY` |
> | taking only the first few | `LIMIT` |
>
> **Where the picture breaks.** The database need not do the steps literally in this order. It promises only that the answer is the same as if it had.

![The clauses in the order they are worked out: FROM, WHERE, GROUP BY, HAVING, SELECT, ORDER BY, LIMIT.](img/order.svg)

### Choosing columns and rows

```sql
SELECT title, price
FROM books
WHERE price > 400
ORDER BY price DESC;
```

Read it as: from the books table, keep rows whose price is above 400, show the title and price, dearest first.

| title | price |
|---|--:|
| Cold Harbour | 500 |
| Harmattan Days | 450 |
| Paper Lanterns | 420 |

`SELECT *` means every column. It is convenient while exploring and unwise inside a program, which may break when a column is added.

### Conditions

The `WHERE` clause takes any true-or-false expression.

| form | meaning |
|---|---|
| `year = 2021` | equal; SQL uses a single equals sign |
| `price <> 300` | not equal |
| `year BETWEEN 2015 AND 2020` | inside a range, both ends included |
| `country IN ('India', 'China')` | one of a list |
| `title LIKE '%ar%'` | text pattern: `%` is any run of characters, `_` is exactly one |
| `author_id IS NULL` | has no value |
| `AND`, `OR`, `NOT` | combining conditions |

Text values go in single quotes. Double quotes mean a column or table name.

#### Example: combining conditions

```sql
SELECT title, year
FROM books
WHERE year = 2021 AND price < 430;
```

The result is one row, *Paper Lanterns*. *Harmattan Days* is also from 2021, but at 450 it fails the second test.

Mixing `AND` and `OR` needs brackets. `AND` binds more tightly, so `a OR b AND c` means `a OR (b AND c)`, which is often not what was meant.

### Sorting and limiting

`ORDER BY` sorts by one or more columns, `ASC` for rising (the default) and `DESC` for falling. A second column breaks ties in the first.

```sql
SELECT title, price
FROM books
ORDER BY price
LIMIT 2;
```

| title | price |
|---|--:|
| Old Songs | 200 |
| The Ledger | 300 |

`LIMIT` keeps only the first rows. It means little without `ORDER BY`, since "the first two" of an unordered set could be any two.

`DISTINCT` removes repeated rows from the result. `SELECT DISTINCT year FROM books` gives 1999, 2008, 2015, 2019 and 2021, with 2021 listed once.

### Summarising: aggregate functions

An **aggregate** turns many rows into one value.

| function | gives |
|---|---|
| `COUNT(*)` | the number of rows |
| `COUNT(column)` | the number of rows where that column is not NULL |
| `SUM`, `AVG` | total and average |
| `MIN`, `MAX` | smallest and largest |

```sql
SELECT COUNT(*), COUNT(author_id), AVG(price), MAX(price)
FROM books;
```

The result is 6, 5, 370.0 and 500. The two counts differ because one book has no author.

> [!why] Why the two counts differ
> `COUNT(*)` counts rows. `COUNT(author_id)` counts values, and `NULL` is the absence of a value. Every aggregate except `COUNT(*)` skips missing values, so an average is taken over the rows that have something to average.

### Grouping

Often you want a summary for each category, not one for the whole table. `GROUP BY` sorts rows into piles that share a value, and the aggregates then work pile by pile.

```sql
SELECT author_id, COUNT(*), SUM(price)
FROM books
GROUP BY author_id;
```

| author_id | COUNT(*) | SUM(price) |
|--:|--:|--:|
| NULL | 1 | 200 |
| 1 | 2 | 770 |
| 2 | 2 | 800 |
| 3 | 1 | 450 |

![Six prices sorted into four piles by author, each pile giving one result row with a count and a total.](img/groups.svg)

All the rows with no author formed a pile of their own.

The rule to remember: in a grouped query, each column in `SELECT` should be either a column you grouped by or inside an aggregate. Asking for `title` here makes no sense, because a pile has several titles. Most databases refuse; SQLite picks one of them without complaint, which is a trap.

### WHERE or HAVING?

`WHERE` removes rows **before** grouping. `HAVING` removes groups **after** grouping.

```sql
SELECT author_id, COUNT(*)
FROM books
GROUP BY author_id
HAVING COUNT(*) > 1;
```

The result holds authors 1 and 2, each with two books. You could not write `WHERE COUNT(*) > 1`, because at the time `WHERE` runs there are no piles to count.

#### Example: both together

"For books published since 2015, which authors have more than one?"

```sql
SELECT author_id, COUNT(*)
FROM books
WHERE year >= 2015
GROUP BY author_id
HAVING COUNT(*) > 1;
```

First the rows from 1999 and 2008 are dropped. The remaining books are by authors 1, 2, 1 and 3. Only author 1 still has two, so the answer is a single row.

### Calculations and names

`SELECT` can compute as well as copy, and `AS` gives the result a name.

```sql
SELECT title, price * 118 / 100 AS price_with_tax
FROM books;
```

Both numbers are whole, so SQLite and several others perform whole-number division and drop the remainder. Write `118.0` when you want a decimal result.

### A subquery

A query can be used inside another. To list books dearer than the average:

```sql
SELECT title
FROM books
WHERE price > (SELECT AVG(price) FROM books);
```

The inner query gives 370, and the outer one returns *Cold Harbour*, *Paper Lanterns* and *Harmattan Days*.

### Choosing values with CASE

`CASE` picks a value according to conditions, row by row.

```sql
SELECT title,
       CASE WHEN price >= 400 THEN 'dear' ELSE 'cheap' END AS band
FROM books;
```

| title | band |
|---|---|
| River Maps | cheap |
| Cold Harbour | dear |
| Paper Lanterns | dear |
| The Ledger | cheap |
| Harmattan Days | dear |
| Old Songs | cheap |

It is useful for turning codes into words and for counting two kinds of thing in one pass: add up a `CASE` that gives 1 for a match and 0 otherwise.

### Text and dates

Each database supplies functions for text and dates, and their names differ from system to system. In SQLite, `UPPER(title)` changes case, `LENGTH(title)` counts characters and `substr(loaned_on, 1, 7)` takes the first seven characters of a date, which is its year and month.

#### Example: loans per month

```sql
SELECT substr(loaned_on, 1, 7) AS month, COUNT(*)
FROM loans
GROUP BY month;
```

| month | COUNT(*) |
|---|--:|
| 2026-11 | 3 |
| 2026-12 | 1 |

The pile is defined by a calculation, not by a stored column. This works because the dates are written year first.

#### Example: who borrows most

```sql
SELECT member, COUNT(*) AS loans
FROM loans
GROUP BY member
ORDER BY loans DESC, member;
```

| member | loans |
|---|--:|
| Asha | 2 |
| Ben | 1 |
| Chen | 1 |

The second sort column matters. Without it Ben and Chen could appear in either order, and a test that expects one order would pass or fail by luck.

### Building a query in steps

Long queries are not written in one go. Take "the years that had more than one book priced over 300".

1. Start with the rows: `SELECT * FROM books WHERE price > 300`. Look at them. There are four.
2. Ask what one result row should be: a year. Add `GROUP BY year` and select `year, COUNT(*)`.
3. Keep only the wanted piles: add `HAVING COUNT(*) > 1`.
4. Add `ORDER BY year`.

At each step you can see whether the numbers make sense. If the final answer is surprising, the step where it first looked wrong tells you which clause to doubt.

### Reading someone else's query

Read it in the order the database works, not from the top. Find `FROM` and say what one row is. Then read `WHERE` and say which rows survive. Then the grouping, and only then the column list. A query that looks dense usually turns into two plain sentences.

### What the database does with your query

The database first parses the text, then a **query planner** considers ways of producing the answer: scan the whole table, or use an index; sort, or read in index order. It chooses the cheapest by estimate. Most systems show the plan if you put `EXPLAIN` in front of the query. When a query is slow, the plan tells you whether it is reading far more rows than it returns.

### Averages that mislead

An average over a whole table can hide what matters. The average price here is 370, yet only one book costs close to it. Show the count beside every average, and the smallest and largest when you can, so a reader can judge it. An average of two rows deserves much less trust than an average of two thousand.

Watch also for averages of averages. The average price per author, averaged again over the authors, gives each author equal weight however many books they have. That is a different number from the average price per book. Neither is wrong, but they answer different questions, so decide which one was asked before writing the query.

#### Example: an empty result

What does `SELECT SUM(price) FROM books WHERE year > 2100` return? No rows match, and the sum of nothing is `NULL`, not zero. `COUNT(*)` of nothing is 0. A program that adds the sum to another number then gets `NULL` as well. Write `COALESCE(SUM(price), 0)` when a total must always be a number.

With `GROUP BY` the behaviour differs again: when no rows match there are no piles, so the result has no rows at all. A program should be ready for an empty list and not assume that the first row exists.

### Pages of results

A list of thousands of results is shown a page at a time, with `LIMIT 20 OFFSET 40` for the third page of twenty. Two cautions apply. The order must be total, with a unique column as the final tie-break, or a row can appear on two pages. And a large offset is slow, because the database produces the skipped rows before discarding them. Asking for "rows after the last one shown" with a `WHERE` condition stays fast at any depth.

### Text that comes from users

A program often builds a query around something a person typed. Never paste their text into the query string. Someone can type characters that change the meaning of the statement, an attack called **SQL injection**. Use placeholders and pass the values separately:

```python
rows = db.execute("SELECT title FROM books WHERE year = ?", (year,))
```

The database then treats the value only as a value, whatever characters it contains. The security topics return to this.

### Common mistakes

> [!watch] Using = to test for NULL
> `author_id = NULL` matches nothing at all. Write `IS NULL`.

> [!watch] Putting an aggregate in WHERE
> Conditions on counts and sums belong in `HAVING`.

> [!watch] Expecting an order without asking
> A query with no `ORDER BY` may return rows in any order, and that order can change tomorrow.

> [!watch] Mixing AND with OR without brackets
> The precedence surprises people, and the query runs happily while answering a different question.

> [!watch] Building queries by joining strings
> It opens the door to injection and breaks on a name containing an apostrophe.

### Check yourself

<details class="answer">
<summary>Which clause would you use to keep only authors whose total price exceeds 700?</summary>

`HAVING SUM(price) > 700`, after `GROUP BY author_id`. It returns authors 1 and 2.
</details>

<details class="answer">
<summary>What does `SELECT COUNT(author_id) FROM books` return for this data?</summary>

5, since one row has no author.
</details>

<details class="answer">
<summary>Which titles match `LIKE '%ar%'`?</summary>

*Cold Harbour* and *Harmattan Days*.
</details>

<details class="answer">
<summary>Why can a column name made with AS usually not be used in WHERE?</summary>

`WHERE` is worked out before `SELECT`, so the name does not exist yet.
</details>

<details class="answer">
<summary>How do you get the two most expensive books?</summary>

`SELECT title FROM books ORDER BY price DESC LIMIT 2`.
</details>

<details class="answer">
<summary>Is BETWEEN 2015 AND 2020 inclusive?</summary>

Yes, both ends are included.
</details>

### Change one thing

In the grouped query, replace `GROUP BY author_id` with `GROUP BY year`. Predict the number of result rows before reading on. There are five different years, so five rows, and only 2021 has a count of 2.

The query shape did not change, only the column that defines a pile. Choosing that column is the real decision in every summary: per author, per year, per member, per day. Say it out loud before writing the query, and check one pile by hand against the raw rows of the table.
