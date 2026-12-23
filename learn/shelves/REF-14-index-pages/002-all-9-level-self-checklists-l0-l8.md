---
id: REF-14.002
title: "Nine checklists: do you know this level?"
level: L0
---

Each level has a list of its sections. Use it to find gaps, not to collect ticks.

- [[IDX-L0|L0 · Launchpad]]
- [[IDX-L1|L1 · C++ from Zero]]
- [[IDX-L2|L2 · Newbie to Pupil]]
- [[IDX-L3|L3 · Pupil to Specialist]]
- [[IDX-L4|L4 · Specialist to Expert]]
- [[IDX-L5|L5 · Expert to Candidate Master]]
- [[IDX-L6|L6 · Candidate Master to Master]]
- [[IDX-L7|L7 · Master to Grandmaster]]
- [[IDX-L8|L8 · Grandmaster to IGM]]

> [!picture] A check before a mountain tour
> You go through the list aloud, with the rucksack open.
>
> | Tour | Level |
> |---|---|
> | "Rope?" You take it in your hand | "Binary search?" You write it without help |
> | "I think it is in there" does not count | "I have read about it" does not count |
> | A missing item is no shame at home | A gap found here costs you nothing in a contest |

### When may you tick a line?

Tick only if you can do all three:

1. Explain the idea in two sentences, without the article.
2. Write the code on an empty page and get it right within two attempts.
3. Name one situation where it does **not** work.

Example for "Prefix sums": 1. the sum of a range is the difference of two running totals. 2. `p[0] = 0`, `p[i + 1] = p[i] + a[i]`, and the range `[l, r]` is `p[r + 1] − p[l]`. 3. If values change between the questions, you need a Fenwick tree.

### A rhythm that works

- Before a new level: go through the list of the level **below**. Three gaps or more? Close them first.
- Once a month: pick ten random lines from old levels and do step 2.
- After a contest: for each task you could not solve, find its line and remove the tick.

> [!watch] Ticking after reading
> Right after reading everything feels easy. Wait a day, then test yourself. What you still know then stays.

> [!watch] Wanting a level complete
> Nobody needs all lines of L6 before opening L7. Aim for the parts that your contests ask for, and keep the gaps written down.
