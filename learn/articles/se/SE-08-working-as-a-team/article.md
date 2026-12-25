## The 60-second version

Great software is almost never written by one lone genius—it is built by **teams** who share context clearly, keep pull requests small and reviews kind yet rigorous, manage uncertainty honestly, and maintain a culture where people surface bugs and bad news *early* instead of hiding them.

```text
Small PR (< 300 lines) + Context + Self-review
   -> Fast, respectful review (blocking vs nit:)
   -> Clear async decisions (one owner, written rationale)
   -> Healthy codebase (low bus factor, budgeted tech debt, high safety)
```

- Keep PRs small and self-reviewed; give feedback on **the code, not the person**, and label **blocking vs `nit:`** comments explicitly ([[SE-08.01]]).
- Treat **estimates as probability ranges**, cut **scope** rather than quality when deadlines squeeze, and remember **Brooks's Law** ([[SE-08.02]]).
- Write clear **async updates** (conclusion first!), run crisp meetings only when debate beats writing, and name **one decision owner** ([[SE-08.03]]).
- Manage **technical debt** deliberately (interest vs principal), raise your **bus factor** through docs/pairing, and protect **psychological safety** ([[SE-08.04]]).

## Use this when

**Code reviews stall for days or turn defensive/nitpicky.** Enforce automated formatting, cap PR size, review within ~1 business day, and adopt **Conventional Comments** labels ([[SE-08.01]]).

**Projects constantly slip deadlines despite frantic overtime.** Break work into smaller vertical slices, surface unknowns early with spikes, and estimate ranges instead of false single-date promises ([[SE-08.02]]).

**Too many meetings leave zero deep-focus coding time, yet decisions still flip-flop.** Switch status updates to async writing, send short pre-reads, and log decisions + owners explicitly ([[SE-08.03]]).

**Only one person understands the billing service, and everyone is terrified to touch it.** Pair on changes, add concise runbooks, rotate code ownership, and budget regular debt cleanup ([[SE-08.04]]).

**Not this topic:** Git mechanics (`rebase`, `reflog`, `merge`) live in [[SE-01]]; design doc / ADR templates live in [[SE-02]]; blameless incident postmortems live in [[SE-07]].

### Two correct changes that disagree

One teammate changes a temperature service to return Celsius. Another adds a Fahrenheit label to a chart. Their files merge cleanly. Why does the chart now mislead people?

Git can combine the text while the two authors disagree about the meaning of a number. Agree on a unit at the boundary and include it in the field name. In review, follow a familiar input such as freezing water all the way to the display. Seeing zero next to Fahrenheit exposes the mismatch.

## When you're stuck on a problem like this

Fix team friction systematically:

1. **PR over 500 lines?** Split refactors from features, or stack smaller PRs—reviewers spot **far fewer real bugs** inside giant diffs! ([[SE-08.01]]).
2. **Behind schedule?** Communicate *early* with explicit trade-off options (Option A: cut feature X to hit date; Option B: keep X, slip 2 weeks)—never silently burn out or skip tests! ([[SE-08.02]]).
3. **Unclear Slack thread going in circles?** Write a 6-line summary stating the question, the 2 options, your recommendation, and who decides by when ([[SE-08.03]]).
4. **Seeing repeated shortcuts?** Distinguish **reckless debt** from **deliberate prudent debt** with a tracked repayment trigger! ([[SE-08.04]]).

## Cheat card

**Conventional Comment labels:**
- `issue (blocking):` correctness, security, data-loss, or broken contract—must fix before merge.
- `suggestion:` concrete improvement worth considering.
- `question:` asking for context or clarifying intent.
- `nit (non-blocking):` tiny style/wording preference—author may ignore or accept.
- `praise:` call out genuinely clean solutions!

**The Iron Triangle:** *Scope · Time · Resources* (with **Quality** protected!). When a deadline is fixed, flex **scope**—never quietly skip tests or safety.

**Four habits of high-trust teams:**
- Fast, kind, thorough code reviews.
- Small vertical slices + honest range estimates.
- Writing first, one clear decision owner.
- Blameless learning + rotating ownership (bus factor > 1).
