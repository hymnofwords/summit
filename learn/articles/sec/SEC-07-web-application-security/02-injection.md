---
id: SEC-07.02
title: "Injection"
level: L4
hard: false
prereqs: [SEC-07.01]
cues: ["SQL injection", "command injection", "parameterised query", "path traversal"]
---

**Injection** happens when data is pasted into something that is read as code: SQL, a shell command, a file path. The fix is to send data **separately** (parameters, argument lists) and to allow only expected shapes. Give the database account only the rights it needs.

#### Example: the same input, two queries

```python
import sqlite3
db = sqlite3.connect(':memory:')
db.execute('create table users(name text, secret text)')
db.executemany('insert into users values(?,?)', [('ann', 's1'), ('bob', 's2')])

typed = "nobody' or '1'='1"
joined = f"select secret from users where name = '{typed}'"
print(db.execute(joined).fetchall())
print(db.execute('select secret from users where name = ?', (typed,)).fetchall())
```

```output
[('s1',), ('s2',)]
[]
```

The quote in the input ended the string and added a condition that is always true. With a parameter it is just an odd name.

> [!watch] Removing "dangerous characters" yourself
> Lists are never complete. Use parameters.

### Check yourself

<details class="answer">
<summary>What is the root cause?</summary>

Data mixed into code.
</details>

<details class="answer">
<summary>How do you run a program with user input safely?</summary>

Pass an argument list, no shell.
</details>
