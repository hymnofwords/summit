---
id: OS-04.04
title: "Condition variables and monitors"
level: L3
hard: true
prereqs: ["OS-04.03"]
cues: ["condition variable", "condvar", "wait signal broadcast", "while vs if", "spurious wakeup", "lost wakeup", "Mesa semantics", "Hoare semantics", "monitor"]
---

> [!story] Waiting in the café until your order number is called
> You want coffee, yet it isn't ready. Standing at the counter blocking the line (**holding the lock while spinning**) stops the barista from handing out *anyone's* coffee! So you step aside, take a buzzer (**condition variable `wait`**), automatically release your spot at the counter (**atomically unlock `mutex`**), and wait quietly. When the barista puts a cup down (`signal`), your buzzer rings, you walk back to the counter (**re-acquire `mutex`**), and **double-check** that someone else didn't grab your cup before you reached it (**`while`, not `if`**!).

A **condition variable (CV)** lets threads sleep efficiently until some **arbitrary Boolean state** protected by a mutex becomes true.

### The three operations of a condition variable

Every CV is always paired with a mutex `mu`:
1. **`wait(cv, mu)`**: caller **must already hold `mu`**. In one indivisible step, releases `mu` and puts the calling thread to sleep on `cv`'s queue. When woken, it **re-acquires `mu` before returning**.
2. **`signal(cv)`** (`notify_one`): wakes **one** sleeping thread on `cv` (does nothing if nobody is waiting—**signals are NOT remembered!**).
3. **`broadcast(cv)`** (`notify_all`): wakes **all** sleeping threads on `cv` (used when a state change could satisfy multiple waiters, e.g., switching capacity or broadcasting shutdown).

### Bounded buffer with a Monitor (2 CVs!)

A **monitor** bundles private state, a single mutex, and condition variables together into one clean object so callers never forget locking discipline:

```python
class BoundedBuffer:
    def __init__(self, capacity):
        self.cap = capacity
        self.buf = []
        self.mu = Lock()
        self.not_full = Condition(self.mu)
        self.not_empty = Condition(self.mu)

    def put(self, item):
        with self.mu:
            while len(self.buf) == self.cap:    # ALWAYS while, never if!
                self.not_full.wait()
            self.buf.append(item)
            self.not_empty.signal()             # wake ONE waiting consumer

    def get(self):
        with self.mu:
            while len(self.buf) == 0:           # ALWAYS while, never if!
                self.not_empty.wait()
            item = self.buf.pop(0)
            self.not_full.signal()              # wake ONE waiting producer
            return item
```

Notice we use **TWO** separate condition variables (`not_full` and `not_empty`)! With only **one** CV, a consumer calling `signal()` when freeing a slot could accidentally wake another *consumer* instead of a producer—that consumer sees an empty buffer, goes back to sleep, and **everyone sleeps forever**!

### Mesa vs Hoare semantics (and why `while` is mandatory)

When Thread A calls `signal(cv)` waking Thread B:

| Semantics | What happens immediately on `signal()`? | Guarantee when B resumes? | Used by |
|---|---|---|---|
| **Hoare** (classic theory) | A transfers the lock & CPU **immediately** to B | Predicate is **guaranteed true** when B resumes | Academic textbooks |
| **Mesa** (practical standard) | A **keeps** running; B is merely moved to Ready queue to re-acquire `mu` later | Another Thread C can barge in and flip the condition back to `false` before B runs! | **POSIX (`pthread`), Java, C++, Python, Go, Rust** |

Under **Mesa semantics** (used by virtually every real language!), **plus** POSIX **spurious wakeups** (where the OS is legally allowed to wake a thread from `wait()` even when nobody signalled!), **`while (!condition)` is non-negotiable**.

### The lost wakeup bug

Because condition variables have **no memory** (unlike semaphores!), forgetting to hold `mu` around predicate updates causes a **lost wakeup**:

```text
  Consumer (NO lock!):  sees count == 0   ---> (preempted!)
  Producer (NO lock!):  count = 1; signal(cv)  [NOBODY sleeping yet! Signal vanishes!]
  Consumer resumes:     calls wait(cv)         [SLEEPS FOREVER even though count == 1!]
```

Holding `mu` across **check condition → `wait()`** and **mutate state → `signal()`** makes that interleaving mathematically impossible!

### Common mistakes

> [!watch] Using `if` instead of `while` around `cond.wait()`
> Fails silently under load when a third thread steals the item between `signal()` and wakeup, or on spurious wakeups!

> [!watch] Using one condition variable for both producers and consumers with `signal()`
> Always use separate CVs per distinct waiting condition (or `broadcast()` if sharing one CV, trading performance for safety).

### Check yourself

<details class="answer">
<summary>In `put()` above, why is it safe to call `self.not_empty.signal()` either right before releasing `mu` or right after—yet NEVER safe to release `mu` *before* `self.buf.append(item)`?</summary>

Waiters still need to re-acquire `mu` and re-check `len(buf) > 0` inside `while`. Calling `signal()` under `mu` is clean and avoids use-after-free of the CV itself; releasing `mu` before modifying `buf` would corrupt `buf` and risk a **lost wakeup**!
</details>

<details class="answer">
<summary>Why do real OSes implement Mesa semantics instead of Hoare semantics?</summary>

Hoare semantics requires an immediate forced context switch on every `signal()` and restricts signals strictly to the end of methods, hurting throughput and complicating kernels. Mesa semantics simply puts the woken thread in the ready queue and re-checks the condition with `while`.
</details>
