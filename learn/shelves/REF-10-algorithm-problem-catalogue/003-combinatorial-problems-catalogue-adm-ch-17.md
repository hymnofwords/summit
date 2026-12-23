---
id: REF-10.003
title: "Arranging and listing: ten problems with permutations, dates and plans"
level: L4
book: ADM
pages: [518, 549]
---

Sorting, searching, listing all objects of one kind, planning jobs. Many tasks become one of these after one change of view.

> [!picture] A box of old photographs
> What you do with the box depends on what you want from it.
>
> | Box of photos | Problem |
> |---|---|
> | Put all in order of date | Sorting |
> | Find one photo | Searching |
> | Take out the middle one | Median |
> | Try all ways to fill one album page | Generating subsets |

**Sorting.** *Ask first:* how many, which keys, must equal keys stay in order? *Known:* `std::sort` nearly always, `stable_sort` for the last question, counting sort for small numbers. *See* [[SRT-01.07]], [[LNG-15.05]].

**Searching.** *Known:* binary search in sorted data. If the target is likely near the start, double the step first: 1, 2, 4, 8, and then search in between. *See* [[SRC-03.02]], [[SRC-03.05]].

**Median and selection.** `nth_element` in `O(n)` on average, without sorting everything. *See* [[SRT-03.02]].

**Permutations.** `next_permutation` lists them in dictionary order. For a random one, shuffle from the back: swap position `i` with a random position from 0 to `i`. *See* [[SRC-01.05]], [[CMB-03.01]].

**Subsets.** Count from 0 to `2ⁿ − 1` and read the bits. A Gray code changes only one element per step. *See* [[SRC-01.04]], [[CMB-03.04]].

**Partitions.** Ways to write `n` as a sum: for 5 there are seven: 5, 4+1, 3+2, 3+1+1, 2+2+1, 2+1+1+1, 1+1+1+1+1. Set partitions divide objects into groups. *See* [[CMB-06.03]].

**Generating graphs.** For tests you want all kinds: random edges, paths, stars, complete graphs, long tails. A random tree: join vertex `i` to a random earlier one (shallow), or use Prüfer sequences (all labelled trees equally likely). *See* [[CMB-05.04]], [[SRC-01.07]].

**Calendars.** Turn each date into "days since a fixed day", calculate, and turn it back. A year is a leap year if 4 divides it, but not 100, unless 400 does: 2000 yes, 2100 no. The weekday is the day number modulo 7. *See* [[MTH-01.02]].

**Job scheduling.** Tasks with "A before B" form a graph without cycles. With unlimited workers the shortest total time is the longest path. With deadlines on one machine, take the earliest deadline first. With two or more machines and different lengths it is NP-hard in general. *See* [[GR-06.03]], [[GRD-03.06]].

**Satisfiability.** Can the variables be set so that all rules hold? With two literals per rule: `O(n + m)`. With three: no fast method known. *See* [[GR-11.01]], [[GR-11.06]].

### Example: the critical path

Cooking: water boils (8 min), then pasta (10). Chop (5), then sauce (12). Serve (1) after pasta and sauce.

Earliest ends in topological order: water 8, pasta 18, chop 5, sauce 17, serve `max(18, 17) + 1 = 19`. So 19 minutes with enough hands. The critical path is water, pasta, serve. Chopping faster saves nothing. Heating the water in 6 minutes gives `max(16, 17) + 1 = 18`, so only one minute of the two: now the sauce is critical.

> [!watch] Using rand() % n for shuffling
> Swapping every position with **any** random position is not fair. For three cards there are 27 equally likely runs and 6 orders, and 27 is not a multiple of 6. So some orders come more often. Choose from 0 to `i` only.
