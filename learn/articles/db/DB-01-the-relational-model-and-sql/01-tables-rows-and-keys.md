---
id: DB-01.01
title: "Tables, rows and keys"
level: L0
hard: false
prereqs: []
cues: ["what is a database", "relational database", "table row column", "primary key", "foreign key", "why not a spreadsheet", "redundancy", "update anomaly", "one to many", "many to many", "schema", "data types in a database", "SQLite", "DBMS"]
---

> [!story] The librarian's two notebooks
> A librarian keeps one fat notebook. On every line she writes a book's title, its author's name and the author's country. After a year there are forty lines about one popular author. Then she learns she has spelt the name wrong. She corrects thirty-eight lines and misses two, and now her records say there are two different people. The next week she buys a second notebook. Authors go in one, each written once with a number. Books go in the other, and each carries only the author's number.

A **database** is an organised collection of data that programs can search and change safely. The most common kind, the **relational database**, keeps data in tables that refer to one another, much like the librarian's two notebooks.

This lesson introduces tables, rows, columns and keys, and shows why splitting information into several tables is not fussiness but protection against contradictions.

### The picture: notebooks with numbered entries

> [!picture] Write each fact once, then point to it
> Tables hold facts; keys connect them.
>
> | In the library | In the database |
> |---|---|
> | a notebook with ruled columns | a **table** |
> | one line about one book | a **row** |
> | the column headed "title" | a **column**, with one type of value |
> | the entry number of an author | a **primary key** |
> | writing the author's number beside a book | a **foreign key** |
> | the headings and rules of the notebooks | the **schema** |
> | the librarian who looks things up | the **database management system** |
>
> **Where the picture breaks.** A notebook's lines have a fixed order. A table's rows do not. If you want them in an order, you must ask for it.

![An authors table and a books table; the author_id column in books points at the id column in authors.](img/tables.svg)

### Why not a file or a spreadsheet?

A list in a file works well for one person and a few hundred entries. Trouble starts when the data grows, or when several programs use it at once.

| problem | what a database does about it |
|---|---|
| finding one row means reading everything | keeps **indexes** so it can jump to it |
| two people save at once and one change vanishes | controls concurrent access |
| the power fails halfway through a change | finishes all of it or none of it |
| nonsense values slip in | checks **constraints** |
| each program invents its own format | offers one shared language, **SQL** |

The software that provides these is a **database management system**, or DBMS. PostgreSQL, MySQL and Microsoft SQL Server run as separate servers. **SQLite** is a small library that keeps a whole database in one file, and it is inside phones, browsers and countless applications, this one included.

### Tables, rows and columns

A table has a fixed set of named columns, each with a type, and any number of rows. Here is the books table used throughout this topic. The prices are in rupees.

| id | title | author_id | year | price |
|--:|---|--:|--:|--:|
| 1 | River Maps | 1 | 2015 | 350 |
| 2 | Cold Harbour | 2 | 2019 | 500 |
| 3 | Paper Lanterns | 1 | 2021 | 420 |
| 4 | The Ledger | 2 | 2008 | 300 |
| 5 | Harmattan Days | 3 | 2021 | 450 |
| 6 | Old Songs | NULL | 1999 | 200 |

And the authors.

| id | name | country |
|--:|---|---|
| 1 | Mira Rao | India |
| 2 | Jonas Berg | Norway |
| 3 | Ada Okoye | Nigeria |
| 4 | Lin Wei | China |

`NULL` means "no value". The author of *Old Songs* is unknown, so nothing is recorded. It is not zero and not an empty word, and it behaves in surprising ways that the last lesson of this topic explains.

The description of a table is written in SQL:

```sql
CREATE TABLE books (
    id        INTEGER PRIMARY KEY,
    title     TEXT NOT NULL,
    author_id INTEGER REFERENCES authors(id),
    year      INTEGER,
    price     INTEGER CHECK (price >= 0)
);
```

Each line names a column, gives its type and may add a rule. The whole set of table descriptions is the **schema**.

### Primary keys

Every row needs a way to be picked out without doubt. The **primary key** is a column, or a group of columns, whose value is different in every row and is never empty.

Why not use the title? Two books may share a title. Why not the author's name? Two authors may share a name, and people change their names. A meaningless number that the database assigns has neither problem. It never needs to change, so everything that points to it stays correct.

> [!why] Why keys should not carry meaning
> A key is copied into every row that refers to it. If the key were an email address and the person changed it, every one of those copies would need to change at once. A number with no meaning has no reason ever to change.

### Foreign keys

The `author_id` column in books holds primary key values from authors. A column that does this is a **foreign key**. It is how rows in one table refer to rows in another.

The database can enforce it. With the rule switched on, you cannot add a book with `author_id` 99 when no author 99 exists, and you cannot delete an author while books still refer to them, unless you have said what should happen instead.

#### Example: the cost of repeating

Suppose we had kept one wide table.

| title | author_name | author_country |
|---|---|---|
| River Maps | Mira Rao | India |
| Paper Lanterns | Mira Rao | India |

Three kinds of trouble follow, known as **anomalies**.

- **Update:** to correct the country you must change every one of her rows. Miss one and the data contradicts itself.
- **Insert:** you cannot record a new author who has no book yet, since there is no row to put them in.
- **Delete:** remove an author's only book and you lose the author's country too.

With two tables, each fact about an author lives in exactly one row, and all three problems disappear. Designing tables to remove this kind of repetition is called **normalisation**, and it has its own topic.

### Kinds of relationship

**One to many.** One author has many books; each book has one author. The foreign key goes on the "many" side, the books.

**One to one.** Each person has one passport record. Either table may hold the key.

**Many to many.** A book can be borrowed by many members over time, and a member can borrow many books. Neither table can hold a single key for this. A third table sits between them, with one row for each pairing.

#### Example: the loans table

| id | book_id | member | loaned_on | returned_on |
|--:|--:|---|---|---|
| 1 | 1 | Asha | 2026-11-02 | 2026-11-20 |
| 2 | 3 | Ben | 2026-11-05 | NULL |
| 3 | 1 | Chen | 2026-11-21 | NULL |
| 4 | 5 | Asha | 2026-12-01 | 2026-12-10 |

Each row is one event of borrowing. Asha appears twice, having borrowed two books. Book 1 appears twice, having been borrowed by two people. A `NULL` in `returned_on` means the book is still out.

Notice that the table records facts about the *loan*: its dates belong to neither the book nor the member alone. In a full library the member would be a key into a members table. It is a plain name here to keep the examples short.

### Types

Each column accepts one kind of value: whole numbers, decimal numbers, text, dates, true or false. Choosing well matters. Money is best stored as whole units, for the reasons given in the lesson on floating point. Dates written as `2026-11-05`, year first, sort correctly even as text.

Most systems reject a word in a number column. SQLite is unusually relaxed and will store it unless the table is declared strict, which is worth knowing if you practise with it.

### Designing a small schema

A good way to begin is to say the facts in plain sentences. "A member borrows a book on a date." The nouns, member and book, become tables. The verb, borrows, becomes a table too when it happens many times or has details of its own. The details become columns.

#### Example: a school

"Students take courses, and get a grade in each." Students and courses are tables. The taking has a grade, and it is many to many, so it needs its own table: `enrolments(student_id, course_id, grade)`. The pair of ids makes a natural primary key, because a student takes a course once.

Then ask what questions will be asked. If you need to know who teaches each course, add a teachers table and a `teacher_id` in courses. A schema is good when every likely question can be answered and no fact has to be written twice.

### Keys made of more than one column

Sometimes no single column identifies a row, but a pair does. In a table of seats in a cinema, seat number 7 exists in every row of the hall, and row C has many seats. The pair of row letter and seat number is unique. A primary key made of several columns is called a **composite key**.

Composite keys are natural in the linking tables of many to many relationships. In `book_authors(book_id, author_id)` the pair is the key, which also stops the same author being recorded twice for one book. When other tables need to refer to such rows, people often add a single numbered column as well, because copying one number is easier than copying two.

### What makes searching fast

A table of a million books could be searched for one title by reading every row. That is a **full scan**. A database can also build an **index** on a column: a sorted structure kept alongside the table, much like the index at the back of a book. With it, a search takes a handful of steps in place of a million.

The primary key is indexed automatically. You ask for others when queries need them:

```sql
CREATE INDEX books_by_author ON books(author_id);
```

An index is not free. It takes space, and every insert or update must keep it current. So index the columns you search and join by, not every column. How indexes are built, usually as B-trees, has its own topic.

#### Example: the same question, with and without

To find the books of author 2 without an index, the database reads all the rows and tests each one. With `books_by_author`, it goes straight to the entries for 2 and follows them to the rows. The query text is identical in both cases, and so is the answer. Only the work differs, which is why an index can be added to a running system without changing any program.

### Looking at a database you did not design

When you meet an unfamiliar database, read it in this order. List the tables. For each, find the primary key. Then find the foreign keys, and draw an arrow from each to the table it names. The arrows show which tables describe things and which record events that connect them. Ten minutes spent on this picture saves hours of guessing at queries.

### Common mistakes

> [!watch] Storing a list inside one cell
> A column holding "Asha, Ben, Chen" cannot be searched, counted or linked reliably. Give each item its own row in a related table.

> [!watch] Using a name as the key
> Names repeat and change. Use an assigned number.

> [!watch] Relying on row order
> Without an explicit request, rows may come back in any order, and the order can change after an update.

> [!watch] Numbered columns such as phone1, phone2, phone3
> The fourth phone number has nowhere to go. A separate phones table takes any number.

> [!watch] Forgetting that SQLite does not enforce foreign keys by default
> It must be switched on for each connection with `PRAGMA foreign_keys = ON`.

### Check yourself

<details class="answer">
<summary>What two properties must a primary key have?</summary>

It is different in every row and it is never NULL.
</details>

<details class="answer">
<summary>In a one to many relationship, which table holds the foreign key?</summary>

The one on the "many" side.
</details>

<details class="answer">
<summary>How do you represent a many to many relationship?</summary>

With a third table holding one row for each pair, containing a foreign key to each side.
</details>

<details class="answer">
<summary>Name the three anomalies of repeated data.</summary>

Update, insertion and deletion anomalies.
</details>

<details class="answer">
<summary>Is NULL the same as 0 or an empty string?</summary>

No. It means that no value is recorded.
</details>

<details class="answer">
<summary>Why is a list of names in one column a poor design?</summary>

The database cannot reliably find, count, link or enforce rules on the individual names.
</details>

### Change one thing

Allow a book to have several authors. Predict what must change in the schema. The `author_id` column can no longer do the job, because it holds one value. You need a table `book_authors(book_id, author_id)` with one row per pairing, and `author_id` leaves the books table.

A single new sentence about the real world, "books can be co-written", turned a one to many relationship into many to many. Asking such questions early is much cheaper than changing a schema full of data.
