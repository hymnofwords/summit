---
id: SE-03.03
title: "Error handling, invariants and edge cases"
level: L2
hard: false
prereqs: ["SE-03.02"]
cues: ["error handling", "fail fast", "invariants", "exceptions", "result type", "empty catch", "boundary validation", "defensive programming", "error context"]
---

Most happy paths are easy to write. Production quality lives in how code behaves when inputs are malformed, networks drop, files are missing, or assumptions break.

### Validate at the boundary; trust invariants inside

Draw a bright line between **untrusted external input** (HTTP payloads, CSV uploads, env vars, CLI flags) and **trusted internal domain code**:
- **At the boundary:** parse and validate strictly—reject bad types, negative quantities, oversized strings, or missing required fields immediately with clear actionable errors (**fail fast**).
- **Inside the core:** convert raw strings into rich validated values (`Email`, `Money`, `DateRange(start <= end)`) so internal helpers don't scatter redundant `if x is None:` checks across 20 functions!

### Five rules for clean error handling

1. **Never swallow exceptions silently.**
   ```python
   # TERRIBLE: turns a broken DB, typo, or bug into mysterious missing data
   try:
       return fetch_balance(user_id)
   except Exception:
       return 0
   ```
   Catch only the **specific** error you know how to handle (e.g., `KeyError`, `TimeoutError`, `UniqueViolation`)—let unexpected bugs crash loudly so they get caught immediately!
2. **Enrich errors with actionable context.** `"Failed to load config"` tells an on-call engineer nothing. `"Failed to load config '/etc/app.toml': missing required key 'db_url'"` saves 20 minutes of guessing.
3. **Never catch just to log *and* re-throw at every layer.** That prints the same stack trace five times! Log once at the top-level boundary (or when actually handling/suppressing).
4. **Distinguish expected outcomes from bugs.**
   - Expected domain cases (*"user typed wrong password"*, *"item out of stock"*): return a clear Result/enum/status or typed domain error—part of the contract!
   - Programmer bugs / broken invariants (*"index out of bounds"*, *"total cents negative after guard"*): `assert` or raise loudly.
5. **Preserve resources cleanly.** Use context managers (`with open(...)`), `try/finally`, RAII, or `defer` so files, locks, and DB connections never leak when an error unwinds early.

### Always check the classic edge-case checklist

Whenever writing a non-trivial function, mentally run:
- **Empty:** `""`, `[]`, `{}`, `0` rows from DB.
- **Single element:** 1 item (checks loop off-by-one and fencepost errors!).
- **Boundaries:** `0`, `-1`, exact equality (`== limit` vs `< limit`), integer overflow, leap day, DST transition, timezone (`UTC` vs local).
- **Duplicates & ordering:** duplicate keys, unsorted input, tied scores.
- **Unicode & hostile input:** emoji, accents, whitespace-only strings, SQL/HTML metacharacters.

> [!watch] Returning `None` vs raising on "not found"
> Be consistent across a module! Returning `None` (or `Optional<T>`) is clean when absence is completely normal (`find_user_by_email`). Raising `NotFoundError` is cleaner when the caller strictly expects the item to exist (`get_order_by_id` after verifying ownership). Mixing both randomly causes `AttributeError: 'NoneType' object has no attribute ...` crashes in production!

> [!pause] Pause and check
> Why is `except Exception as e: log.error(e); return []` often *worse* than letting the exception crash the request handler with HTTP 500?
> <details class="answer">
> <summary>Reveal answer</summary>
> Returning `[]` **disguises an outage as valid empty data**! Callers and caches may treat the empty list as truth (showing users "You have zero orders", triggering alerts falsely, or even overwriting synced records), while HTTP metrics cheerfully report `200 OK`! Failing loudly with HTTP 500 preserves truthfulness and trips monitoring immediately.
> </details>
