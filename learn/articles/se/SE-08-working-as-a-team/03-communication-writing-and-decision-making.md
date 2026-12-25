---
id: SE-08.03
title: "Communication, writing and decision making"
level: L2
hard: false
prereqs: ["SE-02.01"]
cues: ["async communication", "written communication", "BLUF", "bottom line up front", "meeting hygiene", "DACI", "disagree and commit", "decision log", "asking good questions"]
---

As engineers grow more senior, **clear writing** becomes a multiplier rivaling algorithmic skill. Good async communication respects deep-focus coding time, bridges time zones, and builds a searchable memory of *why* decisions were made.

### BLUF: Bottom Line Up Front

Don't bury your main point at the bottom of a 6-paragraph chronological story! Lead with the **answer, ask, or decision**:

```text
BLUF: Recommend delaying v2 rollout from Tuesday to Thursday (48h).

Why: Integration tests caught a duplicate-charge race when payment webhooks retry.
Options:
  A) Delay 48h, ship fix + regression test (recommended).
  B) Ship Tuesday behind kill-switch flag for 5% internal users only.

Decision needed by: Monday 14:00 UTC (Owner: @maya).
```

Notice how fast a busy manager or teammate can read, agree, or push back!

### How to ask great technical questions (don't just say *"it's broken"*)

Include four pieces in one message (eliminating 10 slow ping-pong replies):
1. **Goal:** what you're trying to achieve.
2. **Exact problem & evidence:** command run, exact error text/stack trace (as text, not cropped blurry screenshots!), and commit/env.
3. **What you already tried** (and why it didn't work).
4. **Specific question** (*"Should I invalidate cache key X here, or is TTL expiry enough?"*).

### Crisp meetings versus async writing

- **Use async writing for:** status updates, sharing context, initial design doc feedback, simple factual questions.
- **Use a short meeting for:** high-ambiguity brainstorming, resolving tense disagreements, aligning stakeholders quickly, or mentoring/pairing!
- **Every meeting needs:** a crisp goal, a 1-page pre-read sent in advance, and 3 lines of written notes afterward (**Decision · Action items · Owner + Date**).

### Unblocking decisions: One owner + "Disagree and Commit"

Endless consensus loops paralyze teams. Use a lightweight framework like **DACI**:
- **D**river (pushes the doc/discussion forward)
- **A**pprover (**one single named person** who makes the final call!)
- **C**ontributors (give input, no veto)
- **I**nformed (told afterward)

Once you've voiced your concerns clearly and the Approver makes the call on a reversible choice, practice **"disagree and commit"**: support the chosen path wholeheartedly (recording your concern in the ADR/doc) instead of quietly dragging your feet—and revisit cleanly if real data proves it wrong!

> [!pause] Pause and check
> Why should a Slack or ticket message include **one named decision owner and a deadline** instead of asking *"What does everyone think we should do?"*
> <details class="answer">
> <summary>Reveal answer</summary>
> Open-ended group questions trigger **diffusion of responsibility**—nobody feels empowered to decide, threads drift off-topic, and work stalls for days. Naming one Approver and a deadline encourages crisp feedback while guaranteeing progress (even silence gets escalated cleanly!).
> </details>
