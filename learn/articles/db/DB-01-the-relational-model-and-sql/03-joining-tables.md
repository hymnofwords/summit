---
id: DB-01.03
title: "Joining tables"
level: L1
hard: false
prereqs: [DB-01.02]
cues: ["SQL join", "inner join", "left join", "outer join", "cross join", "cartesian product", "join on foreign key", "find rows with no match", "anti join", "duplicate rows after join", "table alias", "self join", "why is my count too high", "join three tables"]
---

> [!story] Seating the wedding guests
> A bride's family has one list of guests with a table number beside each, and a second list saying where in the hall each table stands. To tell a guest where to sit, an usher reads the number from the first list, finds the same number on the second, and reads across. Some guests have no number yet. One table has no guests. Whether the usher mentions them depends on what was asked: the directions for seated guests, or an account of every guest, or of every table.

The first lesson split information into several tables so that each fact is written once. The price is that answering a question often needs facts from more than one table. A **join** puts them back together for the length of a query.

Joins are where most confusion in SQL lives. The idea is small: pair up rows that match, and decide what happens to rows with no partner.

### The picture: matching two lists

> [!picture] Draw a line between rows that belong together
> The result has one row for each line drawn.
>
> | At the wedding | In the query |
> |---|---|
> | the two lists | the two tables |
> | "same table number" | the `ON` condition |
> | one guest with their table's place | one row of the result |
> | only seated guests with a known table | **inner join** |
> | every guest, even the unseated | **left join** |
> | every guest paired with every table | **cross join** |
>
> **Where the picture breaks.** A guest sits at one table. A row can match many rows on the other side, and then it appears once for each match.

![Lines join authors to their books. An inner join keeps the five matched pairs; a left join also keeps Lin Wei, who has no book.](img/joins.svg)

### The inner join

```sql
SELECT books.title, authors.name
FROM books
JOIN authors ON authors.id = books.author_id;
```

| title | name |
|---|---|
| River Maps | Mira Rao |
| Cold Harbour | Jonas Berg |
| Paper Lanterns | Mira Rao |
| The Ledger | Jonas Berg |
| Harmattan Days | Ada Okoye |

For each book the database finds the author whose `id` equals the book's `author_id`, and glues the two rows side by side.

Two rows are missing. *Old Songs* has no `author_id`, so it matches nobody. Lin Wei has no book, so nothing points at them. An **inner join** keeps only pairs.

### What a join really computes

It helps to see the definition, even though no database works this crudely. First form every possible pair of rows. Six books and four authors give 24 pairs. Then keep the pairs for which the `ON` condition is true. Five survive.

The list of all pairs is called a **cross join**, or Cartesian product. You get one by accident if you list two tables with no condition:

```sql
SELECT COUNT(*) FROM books, authors;
```

The answer is 24. With two tables of 10 000 rows each it would be 100 million, which is why a forgotten condition makes a query hang.

> [!why] Why the database is not this slow in practice
> It does not build all the pairs. It may look up each book's author through the index on the primary key, or build a temporary lookup table from the smaller side. The result is defined by the pairs, but computed in whatever way is cheapest.

### The left join

A **left join** keeps every row of the table written before the word `JOIN`. Where there is no partner, the columns from the other side are filled with `NULL`.

```sql
SELECT authors.name, books.title
FROM authors
LEFT JOIN books ON books.author_id = authors.id;
```

| name | title |
|---|---|
| Mira Rao | River Maps |
| Mira Rao | Paper Lanterns |
| Jonas Berg | Cold Harbour |
| Jonas Berg | The Ledger |
| Ada Okoye | Harmattan Days |
| Lin Wei | NULL |

Lin Wei now appears. *Old Songs* still does not, because it is on the right-hand side. A **right join** is the mirror image, and a **full join** keeps the unmatched rows of both. Most people write everything as left joins and put the table they want to keep first.

#### Example: counting books per author, correctly

```sql
SELECT authors.name, COUNT(books.id), COUNT(*)
FROM authors
LEFT JOIN books ON books.author_id = authors.id
GROUP BY authors.id;
```

| name | COUNT(books.id) | COUNT(*) |
|---|--:|--:|
| Mira Rao | 2 | 2 |
| Jonas Berg | 2 | 2 |
| Ada Okoye | 1 | 1 |
| Lin Wei | **0** | **1** |

Lin Wei's pile holds one row, the row of `NULL` values. `COUNT(*)` counts that row and reports one book that does not exist. `COUNT(books.id)` counts values, finds none and reports zero. In a left join, count a column from the right-hand table.

### Finding rows with no partner

A left join followed by a test for `NULL` answers "which things have none?".

```sql
SELECT books.title
FROM books
LEFT JOIN loans ON loans.book_id = books.id
WHERE loans.id IS NULL;
```

The result is *Cold Harbour*, *The Ledger* and *Old Songs*: the books never borrowed. The primary key of loans can never be `NULL` in a real row, so a `NULL` there can only mean "no match".

The same question can be written with `NOT EXISTS`, which many people find clearer:

```sql
SELECT title FROM books b
WHERE NOT EXISTS (SELECT 1 FROM loans l WHERE l.book_id = b.id);
```

### Three tables and aliases

Joins chain. Short names, called **aliases**, keep the text readable.

```sql
SELECT l.member, b.title, a.name
FROM loans l
JOIN books b   ON b.id = l.book_id
JOIN authors a ON a.id = b.author_id;
```

| member | title | name |
|---|---|---|
| Asha | River Maps | Mira Rao |
| Ben | Paper Lanterns | Mira Rao |
| Chen | River Maps | Mira Rao |
| Asha | Harmattan Days | Ada Okoye |

Read it as a path along the foreign keys: from a loan to its book, and from the book to its author.

#### Example: what is out now

```sql
SELECT b.title, l.member
FROM loans l
JOIN books b ON b.id = l.book_id
WHERE l.returned_on IS NULL;
```

Two rows: *Paper Lanterns* with Ben and *River Maps* with Chen.

### When a join multiplies rows

A row is repeated once for every partner. *River Maps* has two loans, so joining books to loans lists it twice. That is correct for a list of loans and wrong for a sum of book prices, which would count that price twice.

The danger grows when one row has many partners in **two** different tables. An author with 2 books and 3 reviews yields 6 combined rows, and both a count of books and a count of reviews come out as 6. The cure is to summarise each side separately before joining, or to count distinct keys with `COUNT(DISTINCT books.id)`.

> [!why] Why totals go wrong after a join
> The join changes what one row means. Before it, a row was a book. After it, a row is a book and loan pair. Any aggregate now counts pairs. Always ask what one row of the joined result stands for.

### Conditions: ON or WHERE

In an inner join the two places give the same answer. In a left join they do not. A condition in `ON` decides which partners match, and unmatched left rows are still kept. A condition in `WHERE` is applied afterwards and removes rows, including the ones padded with `NULL`.

To list every author together with their books published since 2015, put the year test in `ON`. Putting it in `WHERE` drops Lin Wei, because `NULL >= 2015` is not true, and the left join quietly becomes an inner one.

### A table joined to itself

An employees table may have a `manager_id` that points to another employee. To show each person with their manager, join the table to itself under two names:

```sql
SELECT e.name, m.name AS manager
FROM employees e
LEFT JOIN employees m ON m.id = e.manager_id;
```

The left join keeps the head of the organisation, who has no manager.

### Which one do I need?

| the question | tool |
|---|---|
| facts from two tables, matched rows only | inner join |
| every thing on one side, with whatever matches | left join |
| things that have at least one partner | `EXISTS` |
| things that have no partner | `NOT EXISTS`, or left join with `IS NULL` |
| every combination, such as sizes with colours | cross join |

The third line is easy to get wrong with a join. "Which authors have had a book borrowed?" joined directly gives Mira Rao three times, once per loan. `EXISTS` answers the yes or no question and lists each author once:

```sql
SELECT a.name FROM authors a
WHERE EXISTS (SELECT 1 FROM books b
              JOIN loans l ON l.book_id = b.id
              WHERE b.author_id = a.id);
```

The result is Mira Rao and Ada Okoye. Adding `DISTINCT` to the joined version gives the same names, but it first makes the duplicates and then removes them.

#### Example: the newest book of each author

This needs a comparison within each author's own books.

```sql
SELECT a.name, b.title, b.year
FROM books b
JOIN authors a ON a.id = b.author_id
WHERE b.year = (SELECT MAX(x.year) FROM books x
                WHERE x.author_id = b.author_id);
```

| name | title | year |
|---|---|--:|
| Mira Rao | Paper Lanterns | 2021 |
| Jonas Berg | Cold Harbour | 2019 |
| Ada Okoye | Harmattan Days | 2021 |

The inner query mentions the outer row's author, so it is worked out again for each book. This is called a **correlated subquery**. If two books of one author shared the newest year, both would be listed, which is usually right and worth stating.

#### Example: loans by country

A chain through all three tables answers "how often are each country's authors borrowed?". Start from authors and use left joins, so countries with no loans still appear. Group by country and count the loan key.

| country | loans |
|---|--:|
| India | 3 |
| Nigeria | 1 |
| China | 0 |
| Norway | 0 |

China and Norway appear with zero for different reasons: China's author has no book, and Norway's author has books that nobody borrowed. Both reach the count as `NULL` loan ids.

### How joins are carried out

Three methods are common. A **nested loop** takes each row of one table and looks up its partners in the other, which is quick when there is an index on the join column. A **hash join** builds a lookup table from the smaller input and streams the larger past it. A **merge join** walks two sorted inputs side by side. These are the same ideas as the searching, hashing and merging you meet in algorithms. The planner picks one; your job is to make sure the join columns are indexed.

### Tracing a join by hand

When a result surprises you, do a small join on paper. Take only Mira Rao and Lin Wei, and only the first three books.

| author row | candidate book | author ids equal? | kept by inner join | kept by left join |
|---|---|---|---|---|
| Mira Rao (1) | River Maps (1) | yes | yes | yes |
| Mira Rao (1) | Cold Harbour (2) | no | no | no |
| Mira Rao (1) | Paper Lanterns (1) | yes | yes | yes |
| Lin Wei (4) | any of the three | no | no | one row padded with NULL |

The last line is the whole difference between the two joins. The left join adds exactly one row for a left-hand row that matched nothing, however many candidates it was compared with.

#### Example: predicting the size

Before running a join on a foreign key, predict the number of rows. Joining loans to books gives one row per loan, because each loan has exactly one book: four rows. Joining books to loans with a left join gives one row per loan plus one per book never borrowed: four plus three, seven rows. Joining authors to books to loans with left joins gives seven rows for the books, minus the one with no author, plus one for Lin Wei: seven again.

If the real number differs from your prediction, either the data is not what you assumed or the condition is wrong. Both are worth knowing before anyone reads the report.

### Joining on something other than a key

The `ON` condition may be any comparison. To pair each loan with other loans of the same book made later, join loans to itself with `b.book_id = a.book_id AND b.loaned_on > a.loaned_on`. For book 1 this finds that Chen borrowed it after Asha. Such joins are powerful for comparing rows with their neighbours, and they can grow quadratically when one value is shared by many rows. Test them on a small sample first.

### Common mistakes

> [!watch] Forgetting the ON condition
> Every row pairs with every row. The result is enormous and meaningless.

> [!watch] Using an inner join when some rows have no partner
> They vanish without any warning. If the report must list every author, use a left join.

> [!watch] Counting with COUNT(*) after a left join
> An unmatched row is counted as one. Count the right-hand key.

> [!watch] Filtering the right-hand table in WHERE
> It removes the padded rows and cancels the left join.

> [!watch] Summing after a join that repeats rows
> Prices or amounts are added once per partner. Check what one result row represents.

### Check yourself

<details class="answer">
<summary>How many rows does an inner join of books and authors give here, and why not six?</summary>

Five. *Old Songs* has no author to match.
</details>

<details class="answer">
<summary>Which side does a left join preserve?</summary>

The table written before the word JOIN.
</details>

<details class="answer">
<summary>Two tables have 50 and 40 rows. How large is their cross join?</summary>

2000 rows.
</details>

<details class="answer">
<summary>How would you list authors who have no books?</summary>

Left join authors to books and keep rows where `books.id IS NULL`. The answer is Lin Wei.
</details>

<details class="answer">
<summary>Why does River Maps appear twice when books are joined to loans?</summary>

It has two loan rows, and a join produces one row per match.
</details>

<details class="answer">
<summary>What is a table alias for?</summary>

A short name for a table within one query. It is required when a table is joined to itself.
</details>

### Change one thing

In the count per author, change `LEFT JOIN` to `JOIN`. Predict the result. Three rows come back instead of four, and Lin Wei disappears. No error is reported and every number shown is still correct.

That is what makes this mistake dangerous. The output looks complete. When a report is about "every" something, check the number of rows against the number of those things.
