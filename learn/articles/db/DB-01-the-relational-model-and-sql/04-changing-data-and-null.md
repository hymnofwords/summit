---
id: DB-01.04
title: "Changing data, constraints and NULL"
level: L1
hard: false
prereqs: [DB-01.03]
cues: ["INSERT UPDATE DELETE", "constraints", "NOT NULL UNIQUE CHECK", "referential integrity", "three valued logic", "NULL comparisons", "NOT IN returns nothing", "COALESCE", "transaction", "accidentally updated every row", "on delete cascade", "upsert", "schema change migration"]
---

> [!story] The form that would not go in
> A clerk at a records office tries to file a birth certificate dated next year. The filing slot is fitted with a gauge, and the form will not pass. He grumbles, then sees that he wrote 2062 for 2026. In another office there is no gauge. The same error goes into the drawer, is copied into three reports and is found eight years later, when a letter is sent to a citizen who by those records has not been born.

So far you have only read from the database. Data must also be added, corrected and removed, and each change is a chance to damage it. Good databases are designed to refuse bad data at the door.

This lesson covers the three statements that change data, the rules that guard it, the strange behaviour of `NULL`, and a first look at transactions.

### The picture: gauges on the filing slot

> [!picture] Rules that every change must pass
> The check happens in one place, for every program.
>
> | At the records office | In the database |
> |---|---|
> | the form | a new or changed row |
> | the gauge on the slot | a **constraint** |
> | "this box must be filled in" | `NOT NULL` |
> | "no two files with one number" | `PRIMARY KEY`, `UNIQUE` |
> | "the date must be sensible" | `CHECK` |
> | "the person named must be on file" | `FOREIGN KEY` |
> | handing in several forms as one bundle | a **transaction** |
>
> **Where the picture breaks.** A gauge can only check what is written. It cannot know that a plausible date is the wrong one.

![Two statements are refused by the database: adding a loan for a book that does not exist, and deleting a book that still has loans.](img/constraints.svg)

### Adding rows

```sql
INSERT INTO books (id, title, author_id, year, price)
VALUES (7, 'Night Ferry', 4, 2024, 380);
```

Name the columns. A statement that relies on their order breaks when the table changes. Columns you leave out receive their default value, or `NULL`.

Several rows can be added at once by listing several groups of values. That is much faster than one statement per row, for the same reason that one large write beats many small ones.

### Changing rows

```sql
UPDATE books
SET price = price + 50
WHERE year < 2010;
```

Two books qualify: *The Ledger* goes from 300 to 350, and *Old Songs* from 200 to 250.

The `WHERE` clause decides which rows change. **Leave it out and every row changes.** There is no undo button after the change is committed.

#### Example: the safe way to change data

1. Write the condition in a `SELECT` first and look at the rows.
2. Check that the number of rows is what you expected.
3. Turn it into the `UPDATE` or `DELETE`, keeping the condition identical.
4. Do it inside a transaction, look again, then commit.

It takes half a minute and has saved many careers.

### Removing rows

```sql
DELETE FROM loans
WHERE returned_on < '2026-01-01';
```

As with `UPDATE`, a missing `WHERE` empties the table. Many systems prefer to mark rows as deleted with a column, so history is kept and mistakes can be reversed.

### Constraints

A constraint is a rule stored with the table and enforced for every program that writes to it.

| constraint | guarantees |
|---|---|
| `NOT NULL` | a value is present |
| `UNIQUE` | no two rows share it |
| `PRIMARY KEY` | unique and present: the row's identity |
| `FOREIGN KEY` | it points to a row that exists |
| `CHECK (price >= 0)` | a condition holds |
| `DEFAULT 0` | not a rule, but a value used when none is given |

With the schema of this topic, each of these statements is refused: a loan for book 99, a second book with id 1, a price of -5, and deleting book 1 while loans refer to it.

> [!why] Why check in the database when the program already checks
> Programs have bugs, and more than one program usually writes to the same data: a website, an import script, a person typing commands. The database is the one place they all pass through. A rule kept there cannot be forgotten by the next program.

For a foreign key you can also state what a deletion should do. `ON DELETE CASCADE` removes the dependent rows too. `ON DELETE SET NULL` keeps them and clears the pointer. The default refuses the deletion, which is the safest choice when unsure.

#### Example: choosing the delete rule

Deleting a book: should its loan history vanish? A library that wants statistics says no, so refuse the deletion and mark the book as withdrawn instead. Deleting a shopping basket: its items mean nothing alone, so cascade is right.

### NULL and three-valued logic

`NULL` means unknown or absent. Comparing anything with it gives neither true nor false but a third value, **unknown**.

| expression | result |
|---|---|
| `NULL = 1` | unknown |
| `NULL = NULL` | unknown |
| `NULL <> 1` | unknown |
| `NULL + 5` | NULL |
| `unknown AND false` | false |
| `unknown OR true` | true |
| `NOT unknown` | unknown |

`WHERE` keeps a row only when the condition is **true**. Unknown is rejected, just like false.

This has a consequence that surprises everyone once. Of six books, two are by author 1. You might expect `WHERE author_id <> 1` to give four rows. It gives **three**, because *Old Songs*, with no author, is neither equal nor unequal to 1. To include it, add `OR author_id IS NULL`.

#### Example: the query that returns nothing

"Which authors have no books?"

```sql
SELECT name FROM authors
WHERE id NOT IN (SELECT author_id FROM books);
```

Lin Wei has no book, yet the result is **empty**. The inner list contains a `NULL`. To say that 4 is not in the list, the database would have to know that 4 differs from that unknown value, and it cannot. Use `NOT EXISTS`, or exclude the missing values in the inner query with `WHERE author_id IS NOT NULL`.

The function `COALESCE` supplies a substitute: `COALESCE(returned_on, 'still out')` gives the first of its arguments that is not `NULL`.

### Transactions

Lending the last copy of a book takes two changes: insert a loan and lower the count of copies on the shelf. If the program stops between them, the records disagree.

A **transaction** groups statements so that they happen together or not at all.

```sql
BEGIN;
INSERT INTO loans (book_id, member, loaned_on) VALUES (2, 'Dev', '2026-12-20');
UPDATE copies SET on_shelf = on_shelf - 1 WHERE book_id = 2;
COMMIT;
```

Until `COMMIT`, other users do not see the changes. `ROLLBACK` abandons them. If the machine loses power, an unfinished transaction is discarded on restart. How databases manage this, and what happens when many transactions run at once, is a topic of its own.

### The money transfer

The classic case for transactions is moving money. One account must go down and another up.

```sql
BEGIN;
UPDATE accounts SET balance = balance - 500 WHERE id = 1;
UPDATE accounts SET balance = balance + 500 WHERE id = 2;
COMMIT;
```

If the machine stops after the first line and there is no transaction, 500 rupees have vanished. With one, the unfinished change is thrown away at restart, and both balances are as before. Add a `CHECK (balance >= 0)` and an overdraft is refused as well, after which the program rolls the whole transfer back.

Transactions are described by four promises, known by their initials as **ACID**: atomicity, all or nothing; consistency, the rules hold before and after; isolation, concurrent transactions do not see each other's half-finished work; and durability, a committed change survives a crash.

#### Example: insert or update

A program imports a list of authors that may include ones already present. Checking first and then inserting leaves a gap in which another program can insert the same row. Databases offer a single statement for this, often called an **upsert**:

```sql
INSERT INTO authors (id, name, country)
VALUES (3, 'Ada Okoye', 'Ghana')
ON CONFLICT (id) DO UPDATE SET country = excluded.country;
```

If there is no author 3, the row is added. If there is, only the country changes. One statement, no gap.

### Keeping history

Deleting removes the evidence. Many applications add a column such as `withdrawn_on` and set it in place of deleting, then filter on it in queries. It makes mistakes reversible and reports about the past possible. The price is that every query must remember the filter, which a **view**, a saved query that behaves like a table, can do once for everyone.

### When two people change the same row

Two librarians lend the last copy at the same moment. Each program reads "one on the shelf", and each writes "none". Two members leave believing they have the book. Reading a value, deciding in the program and then writing is unsafe whenever others can write in between.

The fix is to let the database do the test and the change in one statement:

```sql
UPDATE copies SET on_shelf = on_shelf - 1
WHERE book_id = 2 AND on_shelf > 0;
```

Then look at how many rows changed. One means the copy is yours. Zero means someone else took it. The database locks the row while it works, so the second statement sees the result of the first. The same idea protects seat booking, stock counts and wallet balances.

### Views and permissions

A database can also control who may do what. An account used by a reporting tool can be allowed to read and nothing else. A view can show a table without its private columns. Giving each program only the rights it needs limits the damage when one of them has a bug or is broken into, and it costs a few lines to set up.

### Generated keys

You rarely choose the id of a new row yourself. Leave the column out and the database supplies the next number, which it can then report back to the program. Asking for the largest id and adding one is a mistake, because two programs can do it at the same moment and receive the same answer. Gaps in the numbers are normal: a rolled back insert may use one up. An id is an identity and not a count of rows.

### Backups

No constraint protects against a correct command that does the wrong thing. Backups do. Keep them automatically, keep some away from the machine, and restore one now and then to prove that it works. A backup that has never been restored is only a hope.

### Changing the schema

Needs change, and tables must change with them. `ALTER TABLE` adds a column or renames one. On a system in use, such a change is written as a script, called a **migration**, that is tested on a copy first and can be applied the same way everywhere.

Adding a column that allows `NULL` or has a default is usually safe. Removing or renaming one can break every program that mentions it. Take a backup before either, and check that the backup can actually be restored.

### A note on text and safety

Values from users must travel as parameters, never glued into the statement. The same rule as for reading applies to writing, and the damage is worse: an injected statement can change or erase data.

### Common mistakes

> [!watch] Running UPDATE or DELETE without WHERE
> Every row is affected. Test the condition with `SELECT` first.

> [!watch] Testing with = NULL
> The comparison is unknown, so no row is ever selected. Use `IS NULL`.

> [!watch] Using NOT IN with a column that can be NULL
> One missing value makes the whole result empty. Use `NOT EXISTS`.

> [!watch] Leaving checks to the application only
> The next script, or the next developer, will skip them. State them in the schema.

> [!watch] Doing related changes without a transaction
> A failure halfway leaves data that is internally inconsistent and hard to repair.

### Check yourself

<details class="answer">
<summary>What does UPDATE books SET price = 0 do?</summary>

It sets the price of every book to zero.
</details>

<details class="answer">
<summary>What is the value of NULL = NULL?</summary>

Unknown. Two missing values are not known to be equal.
</details>

<details class="answer">
<summary>Which constraint stops a loan from naming a book that does not exist?</summary>

The foreign key from `loans.book_id` to `books.id`.
</details>

<details class="answer">
<summary>How many rows does WHERE author_id <> 1 return here?</summary>

Three. The book with no author is excluded.
</details>

<details class="answer">
<summary>What does ROLLBACK do?</summary>

It discards all the changes made since the transaction began.
</details>

<details class="answer">
<summary>Give the safe first step before a large DELETE.</summary>

Run a `SELECT` with the same condition and check which rows, and how many, would be removed.
</details>

### Change one thing

In the `NOT IN` example, give *Old Songs* an author, say author 3. Predict the result. The inner list now contains no `NULL`, so the query works and returns Lin Wei.

The query was wrong before and is still fragile now: the next book with an unknown author will silently empty the report again. A query can pass today's data and fail tomorrow's, so test with a missing value on purpose.
