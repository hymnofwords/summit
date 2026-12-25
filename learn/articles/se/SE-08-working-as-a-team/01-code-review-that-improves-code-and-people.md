---
id: SE-08.01
title: "Code review that improves code and people"
level: L2
hard: false
prereqs: ["SE-01.02", "SE-03.01"]
cues: ["code review", "pull request", "PR size", "conventional comments", "blocking vs non-blocking", "LGTM", "nit", "self-review", "rubber stamp"]
---

Code review isn't a gatekeeping ritual to catch missing commas—**automated linters and CI handle style and formatting!** Human review serves three higher-value purposes: **catching subtle logic/design bugs**, **spreading codebase knowledge across the team**, and **mentoring engineers toward higher quality**.

![Team engineering delivery workflow from RFC/Design through Branch/PR, Code Review, Merge, and blameless Postmortem, feeding lessons back into future designs.](img/overview.svg)

### As the PR author: make your PR a joy to review

1. **Keep PRs small (~100–350 changed lines).** Studies repeatedly show defect detection plunges sharply once a diff passes ~400 lines (reviewers fatigue and write `"LGTM"` just to finish!). Split pure refactors from behaviour changes, and stack multi-step features into small reviewable slices.
2. **Write a crisp PR description:** *Why* this change exists, *what* changed, *how* you tested it (commands run / screenshots for UI), and *what* areas deserve extra scrutiny.
3. **Self-review your diff first.** You'll immediately catch leftover debug prints, unintended file edits, missing tests, and unclear names—before spending a teammate's attention!
4. **Wait for green CI** before requesting human review whenever possible.

### As the reviewer: rigorous, fast, and kind

- **Respond promptly** (target within **1 business day**): slow reviews force authors into expensive context switches and encourage giant batched PRs!
- **Focus on high-leverage layers in order:**
  1. Correctness, edge cases, concurrency, error handling, tests.
  2. Security (authZ checks, injection, secrets, PII leaks).
  3. Data migrations, API backwards compatibility, performance (`N+1`, missing indexes).
  4. Design, naming, clarity, cohesion.
  5. *(Never manually enforce whitespace/imports—add a formatter/linter rule once instead!)*
- **Critique the code, never the person:** *"This query runs inside a loop and could trigger N+1 queries"* beats *"You forgot to optimize this."*
- **Distinguish blocking from optional using Conventional Comments:**

```text
issue (blocking): If `coupon` is expired, this still deducts `flat_discount`.
  Can we return early after checking `coupon.is_expired()` and add a test?

suggestion (non-blocking): `parse_duration_ms` avoids ambiguity about units.

nit (non-blocking): Tiny typo in docstring ("recieve" -> "receive").

praise: Love the guard-clause refactor here—way easier to follow!
```

- **Approve with minor nits!** If only typos remain, approve with *"Approve pending nit fixes"* so you don't force an unnecessary second review round-trip!
- **Resolve heated debates synchronously:** after 2 back-and-forth comment rounds, hop on a 5-minute call instead of writing essays in GitHub—then summarize the agreed decision in the PR thread.

> [!pause] Pause and check
> Why do **automated formatters** (`ruff`, `prettier`, `gofmt`) measurably improve team code-review quality?
> <details class="answer">
> <summary>Reveal answer</summary>
> They eliminate trivial bike-shedding over braces, quotes, and line breaks—saving human emotional energy and review attention for **real bugs, security flaws, API contracts, and clarity**!
> </details>
