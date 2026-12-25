## The 60-second version

A **relational database** keeps data in tables. Each row is one thing, each column one property. A **primary key** identifies a row, and a **foreign key** in another table points to it, so each fact is written once ([[DB-01.01]]).

You ask questions in **SQL**, describing the result you want and leaving the method to the database.

```sql
SELECT author_id, COUNT(*)      -- what to show
FROM books                      -- where from
WHERE year >= 2015              -- which rows
GROUP BY author_id              -- in what piles
HAVING COUNT(*) > 1             -- which piles
ORDER BY author_id;             -- in what order
```

- Filtering, sorting and summarising work on one table ([[DB-01.02]]).
- A **join** pairs rows from two tables. An inner join keeps only matches; a left join keeps every row on the left ([[DB-01.03]]).
- `INSERT`, `UPDATE` and `DELETE` change data. **Constraints** refuse bad values, and **transactions** make several changes happen together ([[DB-01.04]]).
- `NULL` means "no value". Comparing with it is neither true nor false.

## Use this when

**Data must outlive the program** and be searched in ways you cannot fully predict.

**Several people or programs change the same data.** The database manages the collisions that a shared file cannot.

**The data has relationships:** customers and orders, students and courses, books and loans ([[DB-01.01]]).

**You need totals by category.** That is grouping ([[DB-01.02]]).

**A report is missing some rows, or a total is too large.** Both are usually join problems ([[DB-01.03]]).

**A query returns nothing although the data looks right.** Suspect `NULL` ([[DB-01.04]]).

**You are choosing between a file and a database.** Ask whether you need searching by several fields, safety during a crash or more than one writer. Any one of these favours a database, and SQLite costs very little.

**A change must never happen halfway.** Wrap it in a transaction ([[DB-01.04]]).

**Not this topic:** how indexes make queries fast, how to design large schemas, and how transactions behave when they overlap each have their own topic in Databases. For a single small list that one program reads at start, an ordinary file may be all you need.

### What does one row promise?

A student takes three courses. If one row represents a student, where would you put the three course names? Now imagine the student adds a fourth.

Give each enrolment its own row containing a student ID and a course ID. Adding the fourth course now means adding a row. Filtering by student finds a timetable, while filtering by course finds a class list. Decide what one row stands for before choosing columns. Both questions become easier once that decision is clear.

## When you're stuck on a problem like this

Turn the question into clauses, in the order the database works.

1. **What is one row of the answer?** One book, one author, one author per year? This decides the grouping ([[DB-01.02]]).
2. **Which tables hold the facts?** Follow the foreign keys between them ([[DB-01.01]]).
3. **Should things with no partner appear?** If yes, left join with them on the left ([[DB-01.03]]).
4. **Which rows are wanted?** Write `WHERE`.
5. **Which groups are wanted?** Write `HAVING`.
6. **What should be shown, and in what order?** Write `SELECT` and `ORDER BY`.
7. **Check the row count** against what you expect, and test a row with a missing value ([[DB-01.04]]).

Build the query in small steps and run it after each one. A join that already returns the wrong number of rows will not be improved by grouping.

### Three small cases

**The sales total doubled after adding delivery details.** Each order matched several delivery rows, so each amount was added once per match. Summarise deliveries per order first, then join.

**A new customer is missing from the monthly report.** They have no orders, and the report uses an inner join. Use a left join from customers, and count the order key.

**An update changed thousands of rows instead of one.** The condition was missing or too broad. Run the matching `SELECT` first, and keep changes inside a transaction.

### Choosing where the data goes

| situation | sensible choice |
|---|---|
| a few settings for one program | a small text file such as JSON |
| a desktop or phone application with its own data | SQLite |
| a website with many users writing at once | a database server such as PostgreSQL |
| large files such as videos | the file system, with their names kept in the database |
| a temporary cache that may be lost | memory or a key and value store |

The relational model is a good default because it does not commit you to particular questions. A design that stores each fact once can answer questions nobody thought of when it was built.

### When a query is slow

Work from evidence. Ask for the query plan with `EXPLAIN` and look for a full scan of a large table. Check that the columns in `WHERE` and `ON` are indexed. Make sure the query returns only what is needed: a list page does not need every column of every row. Finally, count how many queries one screen issues. Fetching a list and then running one more query for each item is the commonest cause of a slow page, and a single join usually replaces them all. Measure before and after each change, so that you keep only the ones that helped.

### Rules of good manners with data

Give every table a primary key. State the constraints you believe in. Name columns for what they hold, including the unit where it matters, such as `price_paise` or `duration_seconds`. Write dates in the year, month, day order. Keep the statements that create the schema in version control beside the program, so that anyone can rebuild an empty copy and understand what is expected.

### Practising

SQLite needs no server. Python includes it, so you can try every query here.

```python
import sqlite3
db = sqlite3.connect("library.db")
db.execute("CREATE TABLE books (id INTEGER PRIMARY KEY, title TEXT)")
db.execute("INSERT INTO books (title) VALUES (?)", ("River Maps",))
print(db.execute("SELECT * FROM books").fetchall())
db.commit()
```

This prints `[(1, 'River Maps')]`. Note the `?` placeholder, and the `commit` that makes the change permanent.

## Cheat card

| word | meaning |
|---|---|
| table, row, column | the grid that holds data |
| primary key | unique identity of a row |
| foreign key | a pointer to another table's key |
| schema | the definitions of the tables |
| query | a request for data |
| join | pairing rows from two tables |
| aggregate | many rows into one value |
| constraint | a rule the database enforces |
| transaction | all of the changes or none |
| index | a structure that speeds up searching |

**Clause order as written:** `SELECT`, `FROM`, `JOIN`, `WHERE`, `GROUP BY`, `HAVING`, `ORDER BY`, `LIMIT`.

**Order as worked out:** `FROM` and `JOIN`, `WHERE`, `GROUP BY`, `HAVING`, `SELECT`, `ORDER BY`, `LIMIT`.

**Traps.**

- `= NULL` matches nothing; use `IS NULL`.
- `NOT IN` with a missing value returns nothing; use `NOT EXISTS`.
- `COUNT(*)` after a left join counts the padded row.
- A right-hand condition in `WHERE` cancels a left join.
- `UPDATE` or `DELETE` without `WHERE` touches everything.
- Never build SQL by joining user text into the string.

**Check you have it.** You should be able to explain why authors and books are two tables, write a query for the number of loans per member, say which books a left join would add, and describe what a transaction protects against.

### Questions people often ask

**Is SQL the same in every database?** The core is standard and what you learn here carries over. Each system adds its own functions, types and small differences, so read its manual for dates and text handling.

**What are the non-relational databases?** Some store documents, some key and value pairs, some graphs. They suit particular shapes of data or very large scale. They often give up joins or some guarantees, so choose them for a reason rather than for fashion.

**Do I have to write SQL if I use an object mapping library?** The library writes it for you, and you will still need to read it. A slow page is frequently one innocent line of code producing hundreds of queries.

**Why is the word "relational"?** A relation is the mathematical name for a set of rows with the same columns. The model was proposed by Edgar Codd in 1970, and it separated what data means from how it is laid out on disk.

**Can a database hold millions of rows on a laptop?** Easily. With sensible indexes, finding one row among millions takes a fraction of a millisecond. Trouble usually comes from a missing index or a query that builds far more rows than it needs.

### A route through the topic

First understand tables and keys, because a poor design cannot be rescued by clever queries. Then practise single table questions until clause order feels natural. Spend real time on joins: predict the number of rows before running each one. Finish with changes and `NULL`, which is where real damage and real puzzles happen. Then build one small application of your own, such as a record of your reading, and change its schema at least once.
