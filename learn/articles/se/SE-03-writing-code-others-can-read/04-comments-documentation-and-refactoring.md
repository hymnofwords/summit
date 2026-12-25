---
id: SE-03.04
title: "Comments, documentation and refactoring"
level: L2
hard: false
prereqs: ["SE-03.03"]
cues: ["code comments", "why not what", "docstrings", "refactoring", "characterization test", "boy scout rule", "strangler fig", "safe refactoring"]
---

Comments are a double-edged sword: good comments rescue future engineers from subtle traps, while bad comments clutter files and **lie** after the code changes underneath them.

### Comments explain *why*, not *what*

```python
# BAD: literally paraphrases the syntax (zero information added)
i += 1  # increment i by 1

# GOOD: explains a subtle external constraint nobody could guess from code
# Payment gateway requires integer minor units and rejects payloads
# older than 5 minutes based on their clock, so clamp skew to 30s.
if abs(now_epoch - webhook_ts) > 270:
    raise StaleWebhookError(webhook_ts)
```

**Four kinds of comments worth writing:**
1. **Why / rationale:** why an unintuitive algorithm, library workaround, or ordering constraint is necessary (link the bug/RFC/ADR ID!).
2. **Warnings of consequences:** *"Do NOT call this inside a DB transaction — triggers external SMTP."*
3. **Public contract docstrings:** what a function promises, inputs/units, return value, exceptions raised, and one tiny example—for public modules/APIs.
4. **Brief `TODO(owner/ticket):` notes** for genuinely deferred follow-ups (never vague `// fix this later` comments that rot for 7 years!).

**Delete on sight:** commented-out dead code (Git already remembers it forever!) and noisy changelog banners at the top of files.

### Refactoring: changing structure without changing behaviour

**Refactoring** improves code clarity, cohesion, or maintainability **without altering observable behaviour**. (Never mix a big refactor *and* a bugfix/feature in the same commit—if something breaks, reviewers can't tell which half caused it!)

#### The safe refactoring loop
1. **Ensure a safety net exists:** before touching messy legacy code without tests, write **characterization tests** that lock down its *current* exact outputs (even quirky ones!).
2. **Take tiny reversible steps:** rename one variable $\to$ run tests $\to$ extract one pure helper $\to$ run tests $\to$ flatten one guard clause $\to$ run tests. (Use your IDE's AST-aware rename/extract tools!)
3. **Separate commits:** commit pure structural cleanup separately from behavioral changes so diffs stay effortless to review.

### Pragmatic hygiene: the Boy Scout Rule (scoped!)

Leave the code you touch *slightly* cleaner than you found it—rename one confusing local, delete one unused import, clarify one guard. Just keep the cleanup **tightly scoped** to files you already changed so you don't drown a 5-line bugfix in a 400-line reformatting PR!

> [!pause] Pause and check
> Why should you generally *delete* commented-out code blocks instead of keeping them "just in case we need it again"?
> <details class="answer">
> <summary>Reveal answer</summary>
> Commented-out code creates visual clutter, confuses readers (*"is this intentionally disabled or forgotten?"*), and quickly rots out of sync with refactored types and helpers so it wouldn't even compile if uncommented. **Git history** preserves every deleted line forever if you genuinely ever need to inspect or restore it.
> </details>
