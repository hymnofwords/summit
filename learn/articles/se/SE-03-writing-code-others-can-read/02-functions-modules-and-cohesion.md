---
id: SE-03.02
title: "Functions, modules and cohesion"
level: L2
hard: false
prereqs: ["SE-03.01"]
cues: ["function decomposition", "guard clause", "early return", "cohesion", "single responsibility", "pure function", "functional core imperative shell", "over-fragmentation", "nesting depth"]
---

There is a sweet spot between a 600-line monster function and twenty scattered 2-line wrappers that force readers to jump across five files just to understand one `if` statement. That sweet spot is governed by **cohesion** and **shallow control flow**.

### Guard clauses flatten "arrow code"

Deeply nested `if/else` blocks force the reader to hold three or four open preconditions in memory simultaneously:

```python
# Before: reader must track every nested branch to reach the real logic
def publish_post(user, post):
    if user is not None:
        if user.can_publish:
            if post is not None and post.title.strip():
                if not post.is_published:
                    post.publish_now()
                    return "ok"
                else:
                    return "already_published"
            else:
                return "invalid_post"
        else:
            return "forbidden"
    else:
        return "unauthenticated"
```

Flip every precondition into an **early return (guard clause)**:

```python
# After: preconditions handled upfront; happy path sits at column 0!
def publish_post(user, post):
    if user is None:
        return "unauthenticated"
    if not user.can_publish:
        return "forbidden"
    if post is None or not post.title.strip():
        return "invalid_post"
    if post.is_published:
        return "already_published"

    post.publish_now()
    return "ok"
```

Reading top-to-bottom is instantaneous, every error return sits directly beside its check, and nesting depth drops from 5 to **1**!

### Functional core, imperative shell

One of the highest-return habits in software engineering is separating **pure calculation** from **messy I/O**:
- **Functional core (pure functions):** take explicit data in, return explicit results out—no database queries, no HTTP calls, no reading `datetime.now()` or hidden globals. Trivial to read, reason about, and unit-test in microseconds!
- **Imperative shell (thin orchestration):** fetches rows from the DB, calls pure domain functions, writes results back, sends emails.

### When to split a function—and when NOT to

**Good reasons to extract a function:**
- It represents a meaningful, nameable domain concept (`calculate_prorated_refund`) that reads clearly at the call site.
- It hides a messy algorithm or subtle bit manipulation behind a crisp interface (**deep module**: simple interface, substantial useful work inside).
- It isolates repeated *business logic* that must stay consistent everywhere it runs.

**Bad reasons to extract a function:**
- Chasing an arbitrary line limit (splitting one linear 40-line pipeline into `step1()`, `step2()`, `step3()` used nowhere else just makes readers bounce around).
- **Command-query surprise:** a function named `validate_order()` that silently mutates the order object or writes to the database!
- **Too many parameters (>4–5):** usually signals a missing cohesive object/struct (e.g., `DateRange(start, end)` instead of passing `start_date, end_date, tz` into 8 functions).

> [!why] Beware premature DRY ("Wrong abstraction > duplication")
> Two pieces of code that *look* similar today often evolve for different business reasons tomorrow. Merging them behind a pile of `is_special_case` flags creates tangled coupling. Sandi Metz's rule of thumb: **duplication is far cheaper than the wrong abstraction**—wait until the third genuine occurrence ("Rule of Three") to extract!

> [!pause] Pause and check
> Why does passing `now: datetime` into a pure function `is_token_expired(token, now)` improve both readability *and* testability over calling `datetime.now()` inside the function?
> <details class="answer">
> <summary>Reveal answer</summary>
> It makes the hidden time dependency **explicit** in the function signature, turning it into a deterministic pure function! Tests can pass fixed timestamps to test the exact boundary (`expires_at - 1s`, `expires_at`, `expires_at + 1s`) without mocking globals or sleeping.
> </details>
