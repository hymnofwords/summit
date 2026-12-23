---
id: REF-14.001
title: "The six lookup pages, and which one to open when"
level: L0
---

These pages are for the middle of a problem, when you do not know what to do next. Each answers a different question. Start with the question, not with the page.

> [!picture] The help desk in a station
> You do not read all signs. You say what you need and get sent to one counter.
>
> | What you say | Counter |
> |---|---|
> | "I have no idea at all" | [[IDX-stuck]] |
> | "n is at most 20, what does that tell me?" | [[IDX-constraints]] |
> | "The statement says 'minimise the largest'" | [[IDX-symptoms]] |
> | "The task is tagged 'two pointers'" | [[IDX-cf-tags]] |
> | "I am working through the CSES list" | [[IDX-cses]] |
> | "What does this library function do?" | [[IDX-acl]] |

### The order that saves most time

1. **Limits first.** They take ten seconds and rule out most methods. With `n = 2·10⁵`, everything quadratic is gone.
2. **Then symptoms.** Look for a phrase from the statement: "every pair", "at most k changes", "after each query".
3. **Then the stuck ladder.** It asks you to draw small cases, to solve an easier version, to turn the question round.
4. **Tags last.** A tag gives away half of the solution. Look only after a real attempt, or when you want to practise one method.

### Example

"Given `n ≤ 2·10⁵` numbers, split them into `k` runs so that the largest sum is as small as possible."

- Limits: `O(n log n)` or better. A table over all splits is too big.
- Symptom: "largest … as small as possible" leads to a search for the answer ([[SRC-05.02]]).
- Check: for a fixed limit fill the runs greedily and count them ([[SRC-05.03]]). Done, without a tag.

> [!watch] Reading the pages like a book
> They hold pointers, not explanations. Take one entry, open its article, and close the list.

> [!watch] Taking the first match for the truth
> "Shortest path" may stand in a task that is a DP. A symptom is a guess that you test on a small example.
