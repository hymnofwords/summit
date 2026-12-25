---
id: SE-03.01
title: "Naming, clarity and reducing cognitive load"
level: L1
hard: false
prereqs: []
cues: ["naming conventions", "cognitive load", "magic numbers", "boolean naming", "units in names", "scope length", "misleading names", "consistency"]
---

Every unfamiliar line of code taxes a reader's **working memory** (which holds only ~4–7 facts at once!). Good naming and clear phrasing let the reader *chunk* concepts effortlessly instead of mentally simulating every variable across 200 lines.

![Side-by-side contrast between a tangled high-coupling web of functions and three cohesive modules (Auth, Orders, Billing) communicating through thin interfaces.](img/overview.svg)

### Five high-leverage naming rules

1. **Reveal intent, not mechanics:** `expired_sessions` beats `filtered_list`; `compute_tax_cents` beats `process_data`.
2. **Include units and formats when ambiguity is fatal:**
   - `timeout` $\to$ `timeout_ms` or `timeout_seconds` (mixing ms and seconds has crashed spacecraft and payment systems!).
   - `price` $\to$ `price_cents` or `price_inr`.
   - `start` $\to$ `start_utc` or `start_idx_inclusive` (note inclusive vs exclusive bounds!).
3. **Phrase booleans as yes/no questions:** `is_active`, `has_permission`, `can_retry`, `should_notify`. Avoid **negated booleans** like `not_disabled` or `skip_no_check`—double negatives (`if not is_not_ready:`) stall every human brain!
4. **Match name length to scope:** a 3-line loop variable `i` or coordinate `(x, y)` is crystal clear. A module-level constant or public function used across 40 files deserves a crisp descriptive name (`MAX_RETRY_ATTEMPTS`, `fetch_active_subscriptions`).
5. **One concept, one word (consistency):** don't mix `fetch_user`, `get_order`, `load_invoice`, and `retrieve_cart` in the same service when all four do identical database lookups!

### Eliminate magic numbers and boolean parameter traps

Compare these two call sites:

```python
# Unreadable: what do 86400, True, and False mean?
cache_set("session:" + uid, data, 86400, True, False)

# Self-documenting: zero need to open the definition!
SECONDS_PER_DAY = 86_400
cache_set(
    key=f"session:{uid}",
    value=data,
    ttl_seconds=SECONDS_PER_DAY,
    overwrite=True,
    compress=False,
)
```

Notice also the numeric separator `86_400`—tiny visual cues prevent miscounting zeros (`1000000` vs `10000000`)!

### Avoid misleading names and stale Hungarian clutter

- Never name a sorted copy `raw_items`, or a function `get_user()` that secretly *creates* a user row if missing! Hidden side effects destroy trust in names.
- Don't encode types inside names (`user_list`, `str_name`, `data_dict`)—types already tell you (or can change from `list` to `set`), leaving misleading noise.

### Visual clarity matters too

Follow your language's standard **auto-formatter** (`black`/`ruff`, `prettier`, `gofmt`, `clang-format`) so teammates never waste review time debating spaces or braces. Group related lines into logical "paragraphs" separated by a single blank line (setup $\to$ transform $\to$ return), keeping variable declarations close to their first use.

> [!pause] Pause and check
> Spot the three readability bugs in: `def calc(a, b, flag): return a * b * (1 if not flag else 0.9)`.
> <details class="answer">
> <summary>Reveal answer</summary>
> (1) Cryptic names (`calc`, `a`, `b`, `flag`) hide whether this is price × quantity, tax, or interest. (2) **Double/negated boolean logic** (`if not flag`) forces readers to invert mentally. (3) **Magic literal `0.9`** hides the 10% discount rule. Better: `def calculate_total(unit_price_cents, quantity, apply_member_discount=False):` with `MEMBER_DISCOUNT_RATE = 0.10`.
> </details>
