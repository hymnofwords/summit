---
id: ADH-05.04
title: "Binary search by asking questions"
level: L3
hard: false
prereqs: [ADH-05.03]
cues: ["binary search by asking questions", "binary search with queries", "interactive binary search", "halve the candidates", "monotone question", "no then yes once", "first place where the answer is yes", "lo hi mid with a judge", "ask the middle", "log2 n queries", "mid equals lo plus hi over two", "find the top of a hill by asking", "slope query up or down", "first bad item by asking", "unknown upper bound doubling", "ceil log2 n plus one", "answer n plus one when none"]
---

> [!story] The paper dictionary
> You want the word "lantern" in a paper dictionary with a thousand pages. You do not start at page 1. You open the book in the middle and see "mouse". "Lantern" comes before "mouse", so you throw away the right half in one move. You open the left half in its middle and see "elbow". "Lantern" comes after it, so the left quarter is gone as well. After about ten openings you are at the right page. Each opening asks one question, "is my word before this one or after?", and each answer removes half of what is left. The trick works only because the pages are in order: the answer to the question can change from "after" to "before" once, and never back.

Section 03 showed that, with two replies per question, `q` questions can tell apart at most `2^q` candidates, and that a question helps most when it splits the candidates evenly. This section builds the search that reaches that bound: **binary search**, run through a judge instead of through an array. It is the most common strategy in interactive problems, and it is the one that fits a limit like "at most `⌈log₂ n⌉` questions".

The program is the same short loop as in an ordinary binary search. What changes is where the information comes from: not from `a[mid]` in memory, but from a question printed, flushed and answered by the judge. The care goes into three things: what the question is, why it is *monotone*, and which bounds the loop keeps.

### The picture: the dictionary and the halving bars

> [!picture] Opening the book in the middle
> The dictionary maps onto the interactive search directly.
>
> | In the dictionary | In the problem |
> |---|---|
> | the thousand pages | the candidate places `1..n` |
> | the word you look for | the secret place `p` |
> | opening at the middle page | asking the question at `mid` |
> | "before" or "after" | the reply, with two values |
> | the pages that cannot hold the word | candidates removed by the reply |
> | the page boundaries you remember | `lo` and `hi` |
> | the dictionary being sorted | the question being **monotone**: no, no, no, ..., yes, yes, yes |
> | finding the page after ten openings | stopping when `lo == hi` |

![Five rows of ten numbered squares. The first row has all ten lit. The second row has squares six to ten lit after the question five reads up. The third has six to eight lit after question eight reads down. The fourth has six and seven lit after question seven reads down. The fifth has only seven lit after question six reads up. Each row says how many candidates are left: ten, five, three, two, one.](img/halves.svg)

The picture shows a search among ten places. Each row is the set of places that can still hold the secret. After each reply, about half of the row goes dark. Ten, five, three, two, one: four questions, and `2^4 = 16 ≥ 10`.

The trace shows the same conversation as lines between the program and the judge. The secret here is the top of a hill at place 7, in a path of ten places.

{{trace: ADH-05/peak.trace.md}}

### The idea in plain words

**A monotone question.** Binary search works on a question about a place `x` whose answer is "no" for all small `x` and "yes" for all large `x`, with a single switch between them. Searching for a word in a dictionary is one example ("is the word at this page or earlier?"). The first place where the answer is "yes" is the **boundary**, and finding it is the same as finding the secret.

**Find the question first.** In a problem, the hidden thing is not always stated as a boundary, so the first job is to *turn the secret into a boundary*. For the top of a hill, the question "does the path still climb at place `i`?" is "yes" before the top and "no" from the top on. For the first spoiled jar, "is jar `i` spoiled?" is "no" before and "yes" from the first one on. Both are monotone.

**The loop.** Keep two numbers, `lo` and `hi`, such that the answer is always between them. Ask at `mid`. If the reply is "yes", the boundary is at `mid` or earlier, so `hi = mid`. If "no", the boundary is later, so `lo = mid + 1`. Stop when `lo == hi`.

**Choose the range so that the answer is inside.** If the secret may be "none" (no jar is spoiled), add a place for it: `n + 1`. Then the answer is always inside `lo..hi`, and the loop needs no special case. The question is never asked at `n + 1`, because `mid` is always less than `hi`.

**The middle must be a legal question.** The slope question `? i` is allowed only for `1 ≤ i < n`, since it compares place `i` with place `i + 1`. The loop keeps `mid < hi ≤ n`, so the question is always legal. Check this with the smallest case, `n = 2`.

**Cost.** Each question halves the candidates, rounding up, so `⌈log₂ n⌉` questions are enough. The number of candidates is `n`, or `n + 1` when "none" is allowed, and the limit in the statement is computed from that.

**Unknown upper end.** If the statement gives no `n`, but only says the secret is a positive integer, double until the answer is passed (1, 2, 4, 8, ...), and then halve inside the last doubling. It costs about twice as many questions.

### A tiny example by hand

**The top of a hill.** A path of `n = 10` places rises strictly up to the top at place `p`, then falls strictly. You may ask `? i` for `1 ≤ i < 10`, and the reply is `up` if the height at `i + 1` is higher than at `i`, and `down` otherwise. The secret is `p = 7`.

1. `lo = 1`, `hi = 10`. `mid = 5`. Ask `? 5`: the path still climbs (`5 < 7`), so `up`. The top is after place 5: `lo = 6`.
2. `lo = 6`, `hi = 10`. `mid = 8`. Ask `? 8`: after the top the path falls, so `down`. The top is at place 8 or earlier: `hi = 8`.
3. `lo = 6`, `hi = 8`. `mid = 7`. Ask `? 7`: the height at 8 is lower than at 7, so `down`. `hi = 7`.
4. `lo = 6`, `hi = 7`. `mid = 6`. Ask `? 6`: `up`. `lo = 7`.
5. `lo = hi = 7`. Print `! 7`.

Four questions. The bound for ten places is `⌈log₂ 10⌉ = 4`.

**The first spoiled jar.** Thirteen jars stand in a row. The jars before some place `p` are fresh, and jar `p` and every jar after it are spoiled (`p = 14` means that all are fresh). You may ask `? i` and get `fresh` or `spoiled`. The secret is `p = 9`. The candidates are `1..14`, fourteen of them.

1. `lo = 1`, `hi = 14`, `mid = 7`: jar 7 is fresh, so `lo = 8`.
2. `lo = 8`, `hi = 14`, `mid = 11`: spoiled, so `hi = 11`.
3. `lo = 8`, `hi = 11`, `mid = 9`: spoiled, so `hi = 9`.
4. `lo = 8`, `hi = 9`, `mid = 8`: fresh, so `lo = 9`.
5. `lo = hi = 9`. Print `! 9`.

Four questions, and `⌈log₂ 14⌉ = 4`.

{{trace: ADH-05/spoiled.trace.md}}

### The precise version

The search for the first place with a "yes", written once as a template so that the question can be anything:

{{code: ADH-05/snippets.cpp region=first-true}}

The program in an interactive problem is the same loop with the question replaced by a print, a flush and a read. For the hill, `isYes(mid)` is "the reply is `down`":

{{code: ADH-05/peak.teach.cpp region=solve}}

Two details. The middle is written as `(lo + hi) / 2` in the problem solutions, because `hi ≤ 10^9` fits easily; the template writes `lo + (hi - lo) / 2`, which is safe even near the limit of `int`. And the update rules are *asymmetric*: `hi = mid` keeps `mid` as a candidate, `lo = mid + 1` drops it. That is what makes the loop end. Writing `lo = mid` in the second case would loop for ever when `hi = lo + 1`.

If there is no upper bound, double first:

{{code: ADH-05/snippets.cpp region=unknown-bound}}

The run below measures the worst number of questions of the hill search, the jar search and the weighing search of Section 03 over every possible secret, next to the information bound. It is the same table as in Section 03, and here the first two columns are the ones to read.

{{code: ADH-05/worst.run.md}}

Rules to remember:

1. **Turn the secret into a boundary:** a question that is "no" up to a point and "yes" from there on.
2. **Add a place for "none"** so that the answer is always inside the range.
3. **Keep the loop invariant:** the answer is in `lo..hi`.
4. **Ask at** `mid` **with** `lo ≤ mid < hi`, which is always a legal question.
5. **Update asymmetrically:** `hi = mid` on yes, `lo = mid + 1` on no.
6. **Stop when** `lo == hi` and print the answer, without a confirming question.
7. **Check the limit** with the number of candidates, `n` or `n + 1`.

### Why it works

**In one breath.** The answer always stays inside `lo..hi`, each question makes that range at most half as long, rounded up, and a range of length one holds the answer.

**The full argument for the hill.** Let `p` be the top. The question `? i` says `up` exactly when `i < p`, because the path climbs strictly up to `p` and falls after it. *Invariant: `lo ≤ p ≤ hi`.* At the start, `1 ≤ p ≤ n`. In a round, `mid` satisfies `lo ≤ mid < hi`. If the reply is `up`, then `mid < p`, so `p ≥ mid + 1 = new lo`, and `p ≤ hi` still holds. If the reply is `down`, then `mid ≥ p`, so `p ≤ mid = new hi`, and `p ≥ lo` still holds. So the invariant survives every round. *Progress:* the range has `len = hi - lo + 1` places. After `up` it has `hi - mid` places, which is `⌊len / 2⌋`; after `down` it has `mid - lo + 1`, which is `⌈len / 2⌉`. In both cases at most `⌈len / 2⌉`. After `t` rounds the length is at most `⌈n / 2^t⌉`, which is 1 when `2^t ≥ n`. The loop ends after at most `⌈log₂ n⌉` questions, with `lo = hi = p`.

**The full argument for the jars.** The same argument, with the candidates `1..n + 1` and the question `? i` saying `spoiled` exactly when `i ≥ p`. The invariant is `lo ≤ p ≤ hi`. If `spoiled`, then `p ≤ mid`, so `hi = mid` is right. If `fresh`, then `p > mid`, so `lo = mid + 1` is right. The question is only asked at `mid < hi ≤ n + 1`, so `mid ≤ n`, a real jar. The number of candidates is `n + 1`, so the number of questions is at most `⌈log₂ (n + 1)⌉`.

**Why this is the fewest.** There are `n` candidates for the hill (or `n + 1` for the jars) and two replies per question, so by Section 03 at least `⌈log₂ n⌉` questions are needed (or `⌈log₂ (n + 1)⌉`). The binary search reaches that bound, so no strategy is better in the worst case.

**Check on the tiny examples.** The hill trace asks at 5, 8, 7, 6 and ends at 7, matching the hand run. The jar trace asks at 7, 11, 9, 8 and ends at 9. The stress tests run each search on every secret for small `n` and on a thousand random secrets in all, comparing with a plain program, and the pretend judge fails a test if more than the limit of questions is used.

### What it costs

`⌈log₂ n⌉` questions and `O(log n)` time for a known `n`. With `n = 10^9` that is 30 questions; with `n = 10^18`, 60. The doubling search costs about twice as many, `2⌈log₂ x⌉ + 1` for a secret `x`.

A search that does not halve loses much of that. The run below plays an *adaptive* judge that always leaves the larger part. A split that cuts off 45% instead of 50% costs 20% more questions; a split that cuts off 10% needs several times as many, and one place at a time is a linear scan.

{{code: ADH-05/splits.run.md}}

### Example problem E1: the top of the hill

> **Problem (interactive).** A path has `n` places. The heights rise strictly up to a top at place `p` and fall strictly after it (`p` may be 1 or `n`). First the judge prints `n`. You may ask `? i` for `1 ≤ i < n`. The judge replies `up` if the height at place `i + 1` is higher than at place `i`, and `down` otherwise. You may ask at most `q` questions, where `q` is the smallest number with `2^q ≥ n`. Finish with `! k`, where `k` is the place of the top.
>
> Limits: `1 ≤ n ≤ 10^9`.
>
> Example conversation for `n = 10` and `p = 7`: the judge prints `10`; you print `? 5`, read `up`; `? 8`, read `down`; `? 7`, read `down`; `? 6`, read `up`; and print `! 7`.

**Plan.**
1. **Range** `lo = 1`, `hi = n`.
2. **While** `lo < hi`: ask at `mid = (lo + hi) / 2`. On `up`, `lo = mid + 1`. On `down`, `hi = mid`.
3. **Print** `lo`.

{{code: ADH-05/peak.teach.cpp region=solve}}

For `n = 1`, no question is asked and the answer is 1. For `n = 2`, `mid = 1`, a legal question. When the top is at place `n`, every reply is `up` and `lo` climbs to `n`; when it is at place 1, every reply is `down`.

The program was compared with a plain one that builds the path and finds the highest place. The pretend judge answers each question from the position of the top and fails the test when more than `q` questions are asked. The random inputs have `n` from 1 to 40 and every top. The hand-made inputs include `1 1`, `2 1`, `2 2`, `3 1`, `3 2`, `3 3`, `4 4`, `5 3`, `8 1`, `8 8`, `16 9`, `17 17` and `40 20`, which cover each size around a power of two.

**Cost.** At most `⌈log₂ n⌉` questions.

**Contest version.**

{{code: ADH-05/peak.contest.cpp region=snippet}}

### Example problem E2: the first spoiled jar

> **Problem (interactive).** `n` jars stand in a row. The jars before some place `p` are fresh, and jar `p` and every jar after it are spoiled; `p = n + 1` means that all jars are fresh. First the judge prints `n`. You may ask `? i` and the judge replies `fresh` or `spoiled`. You may ask at most `q` questions, where `q` is the smallest number with `2^q ≥ n + 1`. Finish with `! k`, where `k` is the first spoiled jar, or `n + 1` if none is.
>
> Limits: `1 ≤ n ≤ 10^9`.
>
> Example conversation for `n = 13` and `p = 9`: the judge prints `13`; you print `? 7`, read `fresh`; `? 11`, read `spoiled`; `? 9`, read `spoiled`; `? 8`, read `fresh`; and print `! 9`.

**Plan.**
1. **Range** `lo = 1`, `hi = n + 1`.
2. **While** `lo < hi`: ask at `mid`. On `spoiled`, `hi = mid`. On `fresh`, `lo = mid + 1`.
3. **Print** `lo`.

{{code: ADH-05/spoiled.teach.cpp region=solve}}

The extra place `n + 1` stands for "no jar is spoiled". It is never asked about: the question is only asked at `mid < hi`, and `hi ≤ n + 1`, so `mid ≤ n`. If every jar is fresh, every reply is `fresh`, and `lo` climbs to `n + 1`.

The program was compared with a plain one that computes the answer from `n` and `p`. The pretend judge fails the test when a question is asked about a jar outside `1..n`, when more than `q` questions are asked, or when a reply is never read. The random inputs have `n` from 1 to 40 and every `p` from 1 to `n + 1`. The hand-made inputs include `1 1`, `1 2`, `2 1`, `2 2`, `2 3`, `3 4`, `7 8`, `7 1`, `8 5`, `15 16`, `16 17`, `40 41` and `40 20`.

**Cost.** At most `⌈log₂ (n + 1)⌉` questions.

**Contest version.**

{{code: ADH-05/spoiled.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the dictionary stops helping
> The dictionary explains the halving. It leaves out some things that matter.
>
> | The dictionary says | What to remember |
> |---|---|
> | the pages are sorted | the question must be monotone. A question whose reply goes no, yes, no is not searchable by halving. Check it on a small example before coding |
> | you can see the words on the page | you see only the reply. If the reply carries more than one bit (up, down or *equal*), use all of it |
> | the dictionary is the same each time | an adaptive judge may move the secret, but only to places consistent with its earlier replies. Binary search still works, because it only relies on those replies |
> | each opening costs the same | here each question costs against the limit, so the *worst case* matters, not the average |
> | there is a "last page" | with no known upper end, first find one by doubling |
> | the word is surely in the book | the secret may be "none"; add a place for it |

### Mistakes and misconceptions

> [!watch] Updating with `lo = mid`
> With `hi = lo + 1`, `mid = lo`, and `lo = mid` changes nothing: the loop never ends. The update that drops `mid` must be `lo = mid + 1`.

> [!watch] Asking an illegal question at the edge
> The slope question is legal only for `i < n`. A loop written with `hi = n` and `mid = (lo + hi + 1) / 2` can ask `? n`. Check the first and last candidate.

> [!watch] Forgetting the "none" place
> If the secret may be "no jar is spoiled" and the range is `1..n`, the program prints `n` and is wrong whenever every jar is fresh. Add the place `n + 1` and use its bound in the limit.

> [!watch] Using a question that is not monotone
> "Is the height at `i` bigger than at `i - 1`?" is `up` before the top and `down` after, which is a clean switch. "Is the height at `i` above 10?" is not: a path that starts low, rises above 10 and falls low again answers no, yes, no. Write down what the reply looks like for each possible secret before choosing the question.

> [!watch] Confirming the answer with an extra question
> When one candidate is left, it is the answer. An extra "is it really 7?" costs a question and can pass the limit by one.

> [!watch] Computing the limit with `n` instead of `n + 1`
> The jar search has `n + 1` candidates. With `n = 8` there are 9 candidates, and the limit is 4, not `⌈log₂ 8⌉ = 3`. A program that is checked against the smaller limit looks as if it breaks the rule. Always count the candidates, including "none".

> [!watch] Overflow in the middle
> For a secret up to `2·10^9`, the ends can be 1,500,000,000 and 2,000,000,000. Their sum is too large for an `int` and becomes −794,967,296. The next question is then negative, and the judge stops the program. Use `long long`, or `lo + (hi - lo) / 2`.

### Check yourself

**1. The limit.** What is the smallest number of questions for a hill search with `n = 1000`?

<details class="answer">
<summary>Show answer</summary>

Ten. `2^9 = 512 < 1000` and `2^10 = 1024 ≥ 1000`.

</details>

**2. Hand run.** Run the hill search for `n = 6` with the top at place 2. What are the questions and the replies?

<details class="answer">
<summary>Show answer</summary>

`lo = 1`, `hi = 6`: `mid = 3`, `? 3` reads `down` (3 ≥ 2), so `hi = 3`. Then `mid = 2`, `? 2` reads `down`, so `hi = 2`. Then `mid = 1`, `? 1` reads `up`, so `lo = 2`. The answer is `! 2` after three questions, and `⌈log₂ 6⌉ = 3`.

</details>

**3. None spoiled.** With `n = 5` and every jar fresh, what does the jar search ask?

<details class="answer">
<summary>Show answer</summary>

`lo = 1`, `hi = 6`. `mid = 3` (fresh), `lo = 4`. `mid = 5` (fresh), `lo = 6`. Now `lo = hi = 6`, so it prints `! 6` after two questions. The limit is `⌈log₂ 6⌉ = 3`.

</details>

**4. The dropped plus one.** Why does `lo = mid` fail?

<details class="answer">
<summary>Show answer</summary>

If `hi = lo + 1`, then `mid = lo`, and `lo = mid` leaves `lo` unchanged. The range stays the same size and the loop repeats for ever, asking the same question.

</details>

**5. A bad question.** Why does halving on "is the height at `i` above the height at place 1?" not find the top of the hill?

<details class="answer">
<summary>Show answer</summary>

The reply "is the height at `i` above the height at place 1?" is yes on the way up and yes at the top, and it turns to no somewhere on the way down, at a place that depends on the starting height and not on the top. The switch point is not the top, so halving on it finds the wrong place. A question is searchable only when its switch point *is* the secret.

</details>

**6. Unknown bound.** The secret is a positive integer with no stated maximum, and the question is "is it at most `x`?". Roughly how many questions does doubling then halving use for a secret near `10^6`?

<details class="answer">
<summary>Show answer</summary>

Doubling reaches `2^20 ≈ 10^6` after about 20 questions, and halving inside the last doubling takes about 20 more: roughly 40 in all, twice what a known upper bound would need.

</details>

### Variants and extensions

- **Binary search on the answer.** The same loop finds the smallest value `x` with a yes-or-no property that you can *compute*, as in [[SRC-03]] and [[SRC-05]]; here the property is *asked* of the judge and not computed.
- **A reply with three values.** If the question returns `<`, `=` or `>`, stop as soon as `=` appears. The worst case is the same, but the average is better.
- **Ternary replies.** With three possible replies that each cut the range to a third, as in the balance of Section 03, the bound is `⌈log₃ n⌉`.
- **Several questions per round.** If the judge answers a whole batch at once, the range can be cut into more than two parts, with a different bound; the statement says when that is allowed.
- **Harder strategies.** Searching in two dimensions, searching with a noisy judge, and using the judge's replies adaptively are covered in [[ADH-09]] and [[ADH-13]].

### What to practise next

- Revisit the search problems of [[SRC-03]] and tell, for each, which question is monotone.
- Change the hill problem so that the reply is `up`, `down` or `flat` (equal heights are allowed). Which part of the strategy breaks, and what extra rule does the statement need?
- Write a pretend judge for the doubling search and check that the number of questions stays under `2⌈log₂ x⌉ + 2` for every `x` up to 5000.

### Quick recap

- Binary search by questions needs a monotone question: no up to a point, yes from there on.
- Keep `lo` and `hi` with the answer inside; ask at `mid`; `hi = mid` on yes, `lo = mid + 1` on no.
- Add a place for "none" when the secret may not exist.
- The question must be legal at every `mid` the loop can reach.
- The cost is `⌈log₂ n⌉` questions, and no strategy can use fewer in the worst case.
- Count the candidates, including "none", before you compute the limit.
