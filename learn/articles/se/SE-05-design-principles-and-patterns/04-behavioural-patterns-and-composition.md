---
id: SE-05.04
title: "Behavioural patterns and composition"
level: L3
hard: false
prereqs: ["SE-05.03"]
cues: ["behavioural patterns", "Strategy pattern", "Observer pattern", "pub-sub", "Command pattern", "State pattern", "Template Method", "Chain of Responsibility", "first-class functions"]
---

Behavioural patterns organize **how objects collaborate, vary algorithms, and react to events**. In modern languages with first-class functions and lambdas, many of these become remarkably concise!

### Five behavioural patterns worth mastering

#### 1. Strategy (swap algorithms cleanly)
Replaces sprawling `if mode == "a": ... elif mode == "b": ...` chains with interchangeable algorithm objects (or simply a dictionary mapping keys to **functions**!):

```python
STRATEGIES = {
    "flat": lambda total, val: min(total, val),
    "percent": lambda total, val: (total * val) // 100,
    "bogo": apply_bogo_discount,
}

def compute_discount(kind, total_cents, param):
    return STRATEGIES[kind](total_cents, param)
```

Adding a new discount strategy is one new function + one registry entry—zero modification to `compute_discount`!

#### 2. Observer (decouple publishers from subscribers)
When something interesting happens (`OrderPaid`), the publisher emits an event to any registered listeners (`send_email`, `award_loyalty_points`, `update_analytics`) *without* hard-coding imports to each downstream feature! (Keep in mind: synchronous in-process observers can hide unexpected latency/errors—for durable cross-service workflows, use an explicit queue/outbox, [[SE-06.04]].)

#### 3. Command (reify an action as data)
Encapsulates a request (`MoveShape(id, dx, dy)`) as an object with `execute()` (and optionally `undo()`). Unlocks **undo/redo stacks**, transaction logs, **task queues**, and **retryable background jobs**!

#### 4. State (tame lifecycle complexity)
Instead of checking `if self.status == "draft" and ... elif self.status == "published" and ...` inside every single method, delegate behaviour to explicit state objects (or an explicit `(current_state, event) -> (next_state, action)` transition table!). Makes illegal transitions impossible to miss!

#### 5. Chain of Responsibility (middleware pipelines!)
Passes a request sequentially through a chain of handlers, each able to transform, short-circuit, or forward it—the exact pattern powering Express/FastAPI/HTTP **middleware** (`auth -> rate_limit -> logging -> cors -> router`)!

### Comparing Strategy vs State vs Template Method

| pattern | intent | mechanism |
|---|---|---|
| **Strategy** | caller chooses *how* to compute something | composition (pass function/object in) |
| **State** | object changes its own behaviour as internal state evolves | composition (state transitions replace conditionals) |
| **Template Method** | base class fixes skeleton steps; subclasses fill blanks | inheritance (usually cleaner to pass callbacks via Strategy!) |

> [!pause] Pause and check
> You are building a text editor that needs multi-level **Undo / Redo** and a macro recorder that replays user edits. Which behavioural pattern models each edit cleanly?
> <details class="answer">
> <summary>Reveal answer</summary>
> The **Command** pattern! Representing each edit (`InsertText`, `DeleteRange`, `FormatBold`) as a data object with `apply()` and `undo()` lets you push commands onto an undo stack, pop them for redo, serialize them to disk, and replay sequences as macros!
> </details>
