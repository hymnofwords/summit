---
id: SE-02.01
title: "Eliciting requirements and user stories"
level: L2
hard: false
prereqs: []
cues: ["requirements elicitation", "user story", "acceptance criteria", "Given When Then", "edge cases", "XY problem", "stakeholder interview", "INVEST", "vertical slice"]
---

> [!story] The XY problem in disguise
> A support lead asks for *"a button that deletes a customer and re-creates them with the same ID."* If you build it literally, you break every invoice foreign key in the database. Asking **"what problem are you trying to solve?"** reveals the real need: *"customers want to change their email address without losing order history."*

Requirements discovery is the craft of uncovering the **real underlying problem**, the **constraints**, and the **hidden edge cases** before writing code.

![Requirements-to-design workflow progressing from User Needs to Functional and Non-Functional Requirements, Specification, and Trade-offs with an early iteration feedback loop.](img/overview.svg)

### Techniques for surfacing real requirements

- **Ask "why" (5 Whys) to escape the XY problem:** peel back proposed UI solutions until you reach the actual business outcome.
- **Walk through concrete scenarios:** people struggle to critique abstract specifications, yet instantly spot bugs when shown a concrete mockup, sample invoice, or example API response.
- **Interview actual users, not just proxies:** watching a user perform their existing spreadsheet workflow for 20 minutes reveals undocumented workarounds nobody mentions in meetings.
- **Probe failure & boundary cases deliberately:** ask *"What if there are zero items? What if the user cancels halfway? What if two people edit at the same moment? Who is forbidden from doing this?"*

### User stories and testable acceptance criteria

A **user story** frames a capability from the user's perspective without prescribing implementation:

> **As a** `<role>`, **I want** `<capability>`, **so that** `<measurable benefit>`.

Notice a story alone is *not* a specification—it is a placeholder for a conversation! Pair every story with concrete, testable **acceptance criteria** (often written in **`Given / When / Then`** format):

```text
Story: As a shopper, I want to apply a discount coupon so that I pay less.

Acceptance Criteria:
1. Given a valid 10%-off coupon and a ₹500 cart,
   when I apply it, then the discount is ₹50 and total is ₹450.
2. Given an expired coupon,
   when I apply it, then it is rejected with "Coupon expired" and total stays ₹500.
3. Given a coupon already applied,
   when I apply the same coupon again, then it is not applied twice.
4. Given a ₹500 flat discount on a ₹300 cart,
   when I apply it, then total is clamped to ₹0 (never negative).
```

Notice how crisp acceptance criteria map almost 1-to-1 into automated tests ([[SE-04]])!

### The INVEST heuristic & vertical slicing

Good stories are **I**ndependent, **N**egotiable, **V**aluable, **E**stimable, **S**mall, and **T**estable.

Instead of splitting work horizontally (*"Week 1: build DB tables; Week 2: build API; Week 3: build UI"*—zero usable value until Week 3!), slice **vertically**: ship a thin end-to-end slice covering one core flow (DB + API + UI + test) in days, get real feedback, then layer on extras!

> [!pause] Pause and check
> Why is *"As a user, I want the page to load fast"* a poor requirement, and how would you fix it?
> <details class="answer">
> <summary>Reveal answer</summary>
> It is **untestable** ("fast" means 50 ms to one person and 3 seconds to another) and gives no workload context. Fix it by quantifying conditions and thresholds: *"With a catalog of 50,000 products and 200 concurrent users, `GET /search` returns results with p95 latency ≤ 250 ms and p99 ≤ 500 ms."*
> </details>
