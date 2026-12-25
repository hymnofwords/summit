## The 60-second version

Code is **read far more often than it is written**—by teammates, future maintainers, and yourself six months from now after you've forgotten every trick. Readable code minimizes **cognitive load** so a reader can verify correctness locally without juggling twelve hidden states in their head.

```python
# Guard clauses flatten nesting and isolate the happy path
def compute_discount(order):
    if order.total_cents <= 0 or order.coupon is None:
        return 0
    if order.coupon.is_expired():
        return 0
    return min(order.total_cents, order.coupon.discount_cents)
```

- Pick **specific, intention-revealing names** (with units!), eliminate magic numbers, and match identifier length to scope size ([[SE-03.01]]).
- Decompose functions around **one cohesive job** and shallow nesting (**guard clauses / early returns**)—don't over-fragment into 2-line indirection mazes ([[SE-03.02]]).
- Handle errors **explicitly** at the right boundary, enforce **invariants** early ("make illegal states unrepresentable"), and never silently swallow exceptions ([[SE-03.03]]).
- Write comments that explain **why** (constraints, trade-offs, invariants), not *what*; **refactor** safely in tiny behavior-preserving steps backed by tests ([[SE-03.04]]).

## Use this when

**A reader takes 5 minutes to trace a 30-line function.** Rename cryptic variables, flatten deep `if/else` ladders with early returns, and isolate side effects from pure logic ([[SE-03.01]], [[SE-03.02]]).

**Bugs keep sneaking in via `None`, negative amounts, or silent empty catches.** Validate preconditions at the boundary, raise informative errors, and encode invariants in types or explicit guards ([[SE-03.03]]).

**You are tempted to rewrite a messy legacy module from scratch.** Don't! Add characterization tests first, then refactor in tiny safe commits ([[SE-03.04]]).

**Not this topic:** object-oriented design patterns and SOLID belong in [[SE-05]]; writing automated test suites belongs in [[SE-04]].

### Why is there a seven here?

You find a condition that checks whether age is greater than seven. Is age measured in years, days or minutes? Is seven a policy limit or just a convenient number?

Suppose the code expires invitations. Calling the value ageInDays and the limit invitationLifetimeDays gives the comparison a meaning. One question remains. Should an invitation still work at exactly seven days? A test for that instant records the decision in a way a future reader can check.

## When you're stuck on a problem like this

Do a fast 5-point readability pass on your diff before opening a PR:

1. **Names:** Could a newcomer guess the exact value and unit of every variable (`timeout_ms`, not `t` or `flag`)? ([[SE-03.01]])
2. **Nesting:** Is any block indented 4+ levels deep? Flip checks into early returns! ([[SE-03.02]])
3. **Pure vs side-effecting:** Can core calculations run without touching the DB, clock, or network? ([[SE-03.02]])
4. **Failure paths:** Does every `try/except` either recover cleanly, enrich context, or re-raise? Zero empty swallows! ([[SE-03.03]])
5. **Comments:** Delete comments that paraphrase the next line; keep/add comments explaining *why* a weird edge case or workaround exists ([[SE-03.04]]).

## Cheat card

| smell | symptom | clean remedy |
|---|---|---|
| Mystery names (`d`, `tmp`, `data2`, `mgr`) | reader must trace origin to know type/unit | rename with noun + unit (`retry_delay_ms`) |
| Magic literals (`if status == 3:`) | arbitrary unexplained constants | named constant / enum (`OrderStatus.SHIPPED`) |
| Deep arrow code (`if ... if ... if ...`) | 5 levels of indentation | guard clauses / early returns |
| Boolean trap (`create_user(True, False)`) | unreadable at call site | keyword args, enum, or small options object |
| Silent catch (`except Exception: pass`) | bugs vanish without logs or alerts | catch specific error; log or propagate |
| Comment rot | comment contradicts updated code | express intent in code; keep only *why* notes |
| Premature DRY | forced helper with 6 flag parameters | allow modest duplication until real abstraction emerges |
