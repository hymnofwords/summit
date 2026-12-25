---
id: SE-08.02
title: "Planning, estimation and managing scope"
level: L2
hard: false
prereqs: ["SE-02.01"]
cues: ["software estimation", "cone of uncertainty", "Brooks's law", "iron triangle", "scope creep", "timeboxed spike", "vertical slice", "planning fallacy", "buffer"]
---

Software estimation is notoriously hard because building software is **discovery**, not factory assembly—if you already knew every exact line to write, you'd just copy-paste an existing program!

### Why estimates miss (and how to make them honest)

- **Planning fallacy (Kahneman & Tversky):** humans unconsciously estimate the *ideal best-case coding time* and forget testing, code review, migrations, flaky staging, meetings, unclear specs, and interruptions!
- **Cone of Uncertainty:** early in a project (vague idea), estimates vary by **4×**. After building a thin vertical slice and resolving unknowns, error narrows dramatically.
- **Estimates are probability distributions, NOT promises:** replace false precision (*"Done Tuesday at 3 PM"*) with **honest ranges and confidence** (*"Likely 4–7 engineering days; main risk is Stripe webhook retries"*).

### De-risking unknowns with timeboxed spikes

When you can't estimate a task because you've never touched an API, library, or legacy module, don't pad a wild guess—run a **timeboxed spike** (e.g., 4–8 hours maximum): explore, build a throwaway proof-of-concept, write down what you learned, and *then* estimate the real work!

### Brooks's Law & the Iron Triangle

> **Brooks's Law (*The Mythical Man-Month*, 1975):** *"Adding manpower to a late software project makes it later."*

New engineers need onboarding time from the *most productive* existing engineers, and communication paths grow quadratically with team size $n$:

$$\text{channels} = \frac{n(n - 1)}{2}$$

Going from 4 people (**6** channels) to 12 people (**66** channels) explodes coordination overhead!

When a real deadline collides with reality, **manage the triangle transparently**:
- **Scope** (what gets built in v1—**the healthiest lever to flex!**)
- **Time** (shipping date)
- **Resources** (only helps *early* on well-decoupled work!)
- **Internal Quality** (tests, safety, security—**never silently cut this!** Skipping tests buys 2 days today and costs 2 weeks next month!)

### Fight scope creep cleanly

Every *"quick tiny extra tweak"* added mid-sprint pushes something else out. Respond warmly yet explicitly: *"Happy to add CSV export—should it go into v1.1 after launch, or should we bump dark mode to make room in v1?"* Making trade-offs visible turns stakeholders into partners instead of adversaries!

> [!pause] Pause and check
> A project with a fixed launch date is 2 weeks behind halfway through. Compare three responses: (a) double overtime and skip automated tests, (b) add 5 new engineers immediately, (c) cut two nice-to-have features to v1.1 and ship the core flow cleanly.
> <details class="answer">
> <summary>Reveal answer</summary>
> **(c)** wins cleanly! **(a)** causes burnout, buggy launches, and massive post-launch rework. **(b)** triggers **Brooks's Law**, slowing the existing team down to onboard newcomers right before launch. **(c)** flexibly trims scope while preserving quality, reliability, and team sustainability.
> </details>
