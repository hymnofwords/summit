---
id: SRC-03.03
title: A binary search that never goes off by one
level: L2
hard: false
prereqs: [SRC-03.02]
cues: ["my binary search loops forever", "off by one in binary search", "first index where a condition becomes true", "smallest x such that", "largest x such that", "integer square root", "lo = mid or lo = mid + 1?", "binary search with negative numbers"]
---
> [!story] Nine out of ten
> Jon Bentley used to give classes of professional programmers a small task. He described binary search in one paragraph and gave them a couple of hours to turn it into code, in any language they liked. At the end, almost everyone said their code was correct. Then the class spent half an hour testing it. Across several classes and more than a hundred programmers, about nine in ten found a bug in their own program [[book:PEARLS:47|(p. 34 printed)]].
>
> These were not beginners, and binary search is about ten lines long. Bentley also passes on a fact from Knuth's history of searching: the first binary search was published in 1946, but the first one with no bugs did not appear until 1962.
>
> The trouble is never the idea. It is the details: `<` or `<=`, `mid` or `mid + 1`, start at `n` or at `n − 1`. Each choice is easy to get wrong, and each wrong choice fails on only a few inputs, so the samples rarely catch it. This section gives you one template where those choices are made once, each for a reason you can say out loud. After that you never have to guess again.

### The picture: two hands on a shelf of cartons

> [!picture] Two hands on a shelf of milk cartons
> A shop shelf holds milk cartons sorted by their "use by" date, oldest on the left. Today, some cartons at the left end are past their date, and every carton from some point on is still good. You want the first good carton.
>
> Keep your left hand on something you **know** is expired, and your right hand on something you **know** is good. At the start you have not checked any carton. So the left hand rests on the wall just before the shelf, and the right hand on the wall just after it. Pretend the left wall counts as "expired" and the right wall as "good". Either way, the first good carton is somewhere between your hands.
>
> Now check the carton halfway between your hands. Expired? Move your left hand onto it. Good? Move your right hand onto it. Each check halves the cartons between your hands. When your hands rest on neighbouring spots, nothing is left between them, and your right hand is on the first good carton.
>
> | On the shelf | In the template |
> |---|---|
> | Cartons sorted by date | Positions 0 to n − 1, where the answers go no … no yes … yes |
> | "Is this carton still good?" | The question `ok(i)`, for example `a[i] >= x` |
> | The wall before the shelf | Position −1, an imaginary "no" |
> | The wall after the shelf | Position n, an imaginary "yes" |
> | Left hand, always on something expired | `lo`, where `ok(lo)` is false |
> | Right hand, always on something good | `hi`, where `ok(hi)` is true |
> | Checking the carton halfway between the hands | `mid = lo + (hi - lo) / 2`, then asking `ok(mid)` |
> | Moving the matching hand onto that carton | `lo = mid` or `hi = mid` |
> | Hands on neighbouring spots | `hi - lo == 1`: the loop stops |
> | The carton under the right hand | The answer: the first "yes" |
> | The carton under the left hand | A bonus answer: the last "no" |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Many search questions have the same shape. Walk from left to right and ask a yes-or-no question at each position: the answers are "no" for a while, then "yes" for the rest of the way. Keep two markers, one on a position known to be "no" and one on a position known to be "yes". Ask the question halfway between them, and move the marker that matches the answer. When the markers are neighbours, the "yes" marker sits on the first "yes".

### A tiny example by hand

Nine cartons have these use-by dates, written as day numbers: 3 5 8 9 12 14 15 19 22, at indices 0 to 8. Today is day 13, so a carton is good when its date is at least 13. The question is "date[i] ≥ 13?". That is `lower_bound(13)` from [[SRC-03.02]], seen from the inside. A program that logs each round printed:

{{trace: SRC-03/carton.trace.md}}

Round 1 checks index 4, date 12. It is expired, so the left hand moves there. Every carton at index 4 or before is expired too, because the dates are sorted. Round 2 checks index 6, date 15. It is good, so the right hand moves there. Round 3 checks index 5, date 14, which is good, and the right hand moves again.

Now the hands sit at 4 and 5. Nothing lies between them, so the search is over. The right hand gives the answer, index 5. As a bonus, the left hand gives the last expired carton, index 4.

Notice what never happened: the program never looked at index −1 or index 9. Those two walls exist only in your head, and in the starting values of two variables.

> [!pause] Quick check
> Run the same search with "today is day 30". Where do the hands end, and what does that mean?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Every carton is expired, so every check moves the left hand: it checks index 4, then 6, then 7, then 8. The hands end at lo = 8 and hi = 9. The right hand never left the wall after the shelf, which means "no good carton at all". It is the same answer `lower_bound` gives when no element qualifies: n.
>
> </details>

![Nine cartons with the left hand on the last no and the right hand on the first yes](img/hands.svg)

### The precise version

**The setting.** There are positions 0 to n − 1, and a question ok(i) whose answers follow the pattern no … no yes … yes. In words: once the answer is "yes" at some position, it is "yes" at every later position. The "no" part or the "yes" part may be empty.

**The two markers.**
- lo is a position where ok is false, or −1.
- hi is a position where ok is true, or n.
- You pretend that ok(−1) is false and ok(n) is true. The code never asks about these two positions.

**The method.**
1. Set lo = −1 and hi = n.
2. While hi − lo > 1, some position strictly between the markers is still undecided. Then:
   - set mid = lo + (hi − lo) / 2;
   - if ok(mid) is true, set hi = mid, otherwise set lo = mid.
3. Return hi. It is the first position where ok is true, or n if there is none. At the same moment, lo is the last position where ok is false, or −1 if there is none.

```pseudo
lo ← −1
hi ← n
while hi − lo > 1
    mid ← lo + (hi − lo) / 2
    if ok(mid)
        hi ← mid
    else
        lo ← mid
return hi
```

Each round asks exactly one question. The search of [[SRC-03.01]] sometimes asks two per round, "equal?" and then "smaller?".

### Why it works

**The reason in one breath:** the markers always sit on a "no" and a "yes", every round brings them closer, and when they become neighbours the "yes" marker is the first "yes".

**The promise.** At the start of every round, three things are true:
1. ok(lo) is false, or lo = −1;
2. ok(hi) is true, or hi = n;
3. lo < hi.

Because the answers go no … no yes … yes, the promise means the first "yes" is somewhere from lo + 1 to hi. A statement like this, which every round keeps true, is the loop invariant from [[SRC-03.01]].

**Here is why the template can never go wrong, step by step.**
1. **The start keeps the promise.** lo = −1 and hi = n fit it by the pretend rule, and −1 < n because n ≥ 0.
2. **mid is a real position strictly between the markers.** The loop only runs when the gap d = hi − lo is at least 2. Then d / 2, rounded down, is at least 1, so mid > lo. It is also at most d − 1, because half of a number that is at least 2 is never more than the number minus 1. So mid < hi. Since lo ≥ −1 and hi ≤ n, mid lies between 0 and n − 1. This is why the code never asks ok(−1) or ok(n), and never reads a[−1] or a[n].
3. **Each round keeps the promise.** If ok(mid) is true, hi moves onto a "yes". If it is false, lo moves onto a "no". And lo < hi still holds, because mid was strictly between them.
4. **Each round shrinks the gap.** The new gap is mid − lo or hi − mid. Both are smaller than hi − lo, because mid is strictly inside. A positive whole number cannot shrink forever, so the loop stops.
5. **The end gives the answer.** The loop stops when hi − lo is no longer above 1. By the promise lo < hi, the gap is then exactly 1: the markers are neighbours. ok(hi) is true and ok(hi − 1) = ok(lo) is false, so hi is the first "yes". For the same reason, lo is the last "no".

**A check on the tiny example.** At the start, lo = −1 and hi = 9. Round 1 asked about index 4 (date 12, "no"), so lo = 4 is on a "no", as promised. Rounds 2 and 3 moved hi to 6 and then 5, both on "yes" (dates 15 and 14). At the end hi − lo = 1. Date 12 at index 4 is below 13 and date 14 at index 5 is not, so index 5 is the first good carton.

> [!booknote] Bentley's fast binary search
> In column 9 of *Programming Pearls*, Bentley uses this very form: l = −1, u = n, the promise x[l] < t ≤ x[u], and a loop that runs while l + 1 ≠ u [[book:PEARLS:106|(p. 93 printed)]]. He points out that it finds the **first** copy of t, and that it makes one comparison per round where the three-way loop sometimes makes two. He then tunes it for a table of exactly 1,000 elements: he makes the range a power of two and writes the loop out step by step. The final program is usually two or three times faster than his first one [[book:PEARLS:105|(p. 92 printed)]]. He also says that such tuning is rarely needed, because binary search is already so fast. In contests, the plain template is the right choice.

### What it costs

The gap starts at n + 1. Each round it becomes at most half of itself, rounded up. So the loop runs at most ⌈log₂(n + 1)⌉ rounds, where ⌈ ⌉ means "round up". A program checked this by trying every possible answer position for every n up to 2,000. For the bigger sizes below, it followed the larger half in every round:

| Elements n | Rounds at most |
|---:|---:|
| 9 | 4 |
| 100 | 7 |
| 1,000 | 10 |
| 1,000,000 | 20 |
| 1,000,000,000 | 30 |

Each round calls ok once. When ok takes O(1) time, as `a[mid] >= x` does, the search is O(log n). When ok is more expensive, multiply: the number of rounds times the cost of one call. Laaksonen gives the usual case: if one call of ok takes O(n) and the search runs over z values, the total is O(n log z) [[book:CPH:44|(p. 34 printed)]]. The extra memory is O(1): two markers and a middle.

### The code

**Teaching version.** Here are `lower_bound` and `upper_bound`, written by hand with the template. They differ only in the question.

{{code: SRC-03/firsttrue.teach.cpp region=lower}}

- `lo = -1` and `hi = n` are the two walls. They are only numbers: the loop never uses them as indices.
- `while (hi - lo > 1)` asks "is any position strictly between the markers still undecided?".
- `assert(lo < mid && mid < hi)` checks step 2 of the proof in every round. It never fired in any test.
- `return hi` gives the first index with a[i] ≥ x, or n when there is none.

{{code: SRC-03/firsttrue.teach.cpp region=upper}}

The same loop with the question `a[mid] > x` gives `upper_bound`. Both functions were checked against the library's own `lower_bound` and `upper_bound`, on 1,000 random arrays full of repeats and on 4 hand-made ones, including an empty array and negative values.

**Contest version.** One function serves every "first yes" search. You pass it the two walls and the question:

{{code: SRC-03/firsttrue.contest.cpp region=snippet}}

- `F ok` accepts any function. Usually it is a lambda such as `[&](ll m) { return a[m] >= x; }`, which can read your variables.
- The walls are arguments. The same function searches indices from −1 to n, or plain numbers between any two walls you can justify, as the next part shows.
- For the last "no", take `firstTrue(...) - 1`.

The contest version ran on the same tests as the teaching version and gave the same answers.

### Beyond arrays: the smallest x that works

The template never needs an array. It needs only a question whose answer flips once, from "no" to "yes". Laaksonen describes this use: you have a function ok(x) that is false for every x below some k and true from k on, and you want k [[book:CPH:43|(p. 33 printed)]]. An array is one source of such questions. Numbers are another.

#### Integer square root

**The task.** Given N with 0 ≤ N ≤ 10^18, find the largest whole number x with x · x ≤ N.

**The question.** "Is x too big, that is, is x · x > N?" For x = 0, 1, 2, … the answers go no … no yes … yes, because squares grow as x grows. You want the last "no", which is lo at the end.

**The walls.** Each wall must be a checked fact, not a hope.
- lo = 0 is a sure "no", because 0 · 0 = 0 ≤ N.
- hi = 10^9 + 1 is a sure "yes": its square is more than 10^18, so more than any allowed N. That square is about 1.0·10^18, which still fits in a `long long` (the limit is about 9.2·10^18).

{{code: SRC-03/isqrt.teach.cpp region=isqrt}}

For the inputs 0, 1, 3, 4, 10^18 − 1 and 10^18, the program printed 0, 1, 1, 2, 999999999 and 1000000000. It was checked on 1,000 random inputs against a different method: a floating-point estimate, corrected exactly with 128-bit products. The gap starts at 10^9 + 1, so the loop runs at most 30 rounds.

> [!watch] Using (long long)sqrt(N) for a big N
> `sqrt` works on `double`, which keeps only about 15 to 16 significant digits. Take N = 10^18 − 1 = 999,999,999,999,999,999. Turning it into a `double` already rounds it up to exactly 10^18. Its square root is then exactly 10^9, and `(long long)sqrt(N)` printed 1000000000 in a real run. The right answer is 999999999, because 10^9 · 10^9 = 10^18 is bigger than N. For N = 999,999,998,000,000,000 it printed 999999999, again one too big. Smallest breaking case: any N just below a large perfect square. Use the binary search for exact answers.

#### The jumping search

Laaksonen gives a second way to write binary search [[book:CPH:42|(p. 32 printed)]], which also appears in his *Guide to Competitive Programming* [[book:GCP:69|(p. 54 printed)]]. Instead of two markers closing in, you walk from left to right with jumps that get shorter: long jumps first, then half as long, and so on down to 1. You only jump when the landing spot is still allowed.

This version finds the last index with a[i] ≤ x:

{{code: SRC-03/jump.teach.cpp region=jump}}

- k starts at −1, the wall before the array, which means "nothing found yet".
- The jump lengths are n, n / 2, n / 4, … down to 1, each rounded down.
- A jump is allowed when it stays inside the array and lands on a value ≤ x.

Here is the search on a = 2 3 5 7 11 13 17 19 23 29 with x = 20, printed by a logging copy of the program:

{{trace: SRC-03/jump.trace.md}}

The jump of 10 would land on index 9, which holds 29, so it is refused. With length 5, the jump to index 4 (value 11) is allowed, and the next one, to 9, is refused. With length 2, index 6 (17) is allowed and index 8 (23) is refused. With length 1, index 7 (19) is allowed and index 8 is refused. The answer is k = 7.

**Why each length jumps at most twice.** Laaksonen states this fact. Here is the reason. Look at the moment a length b' finishes. Its last try, from the current k to k + b', was refused: that spot is past the end or holds a value bigger than x. The array is sorted, so every spot at or beyond k + b' is refused too. The next length is b = b' / 2, rounded down, so b' is at most 2b + 1. Three jumps of b from the same k would reach k + 3b, and 3b ≥ 2b + 1 ≥ b' whenever b ≥ 1. So a third jump would land on or beyond a refused spot, and it would be refused as well. For the very first length, b = n, a second jump would already land past the end. The code checks this claim with `assert(jumps <= 2)`, and the assert never fired on 1,000 random tests and 4 hand-made ones.

**Why it ends on the right answer.** The last length is 1. Its loop stops only when the jump to k + 1 is refused, so k + 1 is past the end or a[k + 1] > x. Every jump that was allowed landed on a value ≤ x. So a[k] ≤ x < a[k + 1], and k is the last index with a value ≤ x, or −1 when even a[0] is bigger than x.

**What it costs.** There are about log₂ n lengths and at most 2 jumps each, so about 2 log₂ n looks: O(log n), like the template.

Laaksonen also writes "the smallest x with ok(x)" in this jumping style. Start from x = −1, keep jumping while ok(x + b) is still false, and the answer is x + 1 at the end. The first jump length must be a value z for which ok(z) is known to be true. That is the same pair of walls as in the template, in another form.

### Four loop shapes, and what each one needs

Here is a loop someone wrote to find the last element ≤ x. It keeps the answer inside a[lo..hi], with both ends included:

{{code: SRC-03/bug-stuck.cpp region=bug}}

Each line looks sensible. The `lo = mid` keeps mid in the range because a[mid] ≤ x, so mid might be the answer. Now run it on a = 1 3 5 7 with x = 6. A copy of the loop, stopped after 6 rounds so that it ends, printed:

{{trace: SRC-03/infinite.trace.md}}

From round 3 on, lo = 2 and hi = 3. The middle, rounded down, is 2, which is lo itself. `lo = mid` then changes nothing, and the loop spins forever. The bug needs two things at once: a move that keeps mid (`lo = mid`), and a middle that can equal lo. Bentley reports that a loop that never ends was the most common bug among his professional programmers [[book:PEARLS:52|(p. 39 printed)]].

There are four common shapes of binary search loop. Each one is correct if its parts agree with each other:

| Shape | What lo and hi mean | Loop runs while | Moves | Middle | Answer |
|---|---|---|---|---|---|
| Closed range | The answer is in a[lo..hi], both ends included | `lo <= hi` | `lo = mid + 1`, `hi = mid - 1` | Either rounding | Recorded during the loop |
| Half-open range | The answer is in [lo, hi), hi excluded | `lo < hi` | `hi = mid`, `lo = mid + 1` | Must round down | lo, which equals hi at the end |
| Keep lo | The answer is in a[lo..hi], and lo is known to work | `lo < hi` | `lo = mid`, `hi = mid - 1` | Must round **up**: `lo + (hi - lo + 1) / 2` | lo |
| Two markers | lo is a known "no", hi a known "yes" | `hi - lo > 1` | `lo = mid`, `hi = mid` | Either rounding | hi (first yes), lo (last no) |

The stuck loop above is the "keep lo" shape with a middle rounded the wrong way. With mid = (lo + hi + 1) / 2 it would work. Sannemo's advice on this is the right habit: be explicit about whether each end is included or excluded, and make the stopping condition, the middle and the moves all use the same choice [[book:PAPS:197|(p. 185 printed)]].

The two-marker template removes most of these choices. Both markers are decided positions, and everything strictly between them is undecided. Any middle strictly between them works, so the rounding does not matter. Both moves are `= mid`, so there is no ±1 to forget. And the loop condition says exactly "something is still undecided".

Bentley adds an observation that fits here. Programmers often get the "hard" parts of a program right the first time, because they slow down and reason carefully. The bugs land in the "easy" parts, written on autopilot [[book:PEARLS:54|(p. 41 printed)]]. The ten lines of a binary search are exactly such an easy part. A template you can justify line by line removes the autopilot.

### Where the middle really is

`(lo + hi) / 2` and `lo + (hi − lo) / 2` look like the same number. With negative bounds they are not. This table was printed by a program that computes both:

{{trace: SRC-03/midpoint.trace.md}}

Integer division in C++ rounds **towards zero**. For a positive sum that means rounding down: 9 / 2 is 4. For a negative sum it means rounding **up**: −5 / 2 is −2, not −3. So for lo = −3 and hi = −2, `(lo + hi) / 2` gives −2, which is hi itself.

That breaks the half-open shape, which needs a middle below hi. In `while (lo < hi) { mid = (lo + hi) / 2; if (ok(mid)) hi = mid; else lo = mid + 1; }`, a "yes" at −2 sets hi = −2 again, and nothing changes. A test program, stopped after 5 rounds, printed lo = −3, hi = −2, mid = −2 in every round.

For `lo < hi`, `lo + (hi - lo) / 2` rounds down because the gap is positive. The gap itself has to fit. Two signed 32-bit bounds of `−2,000,000,000` and `2,000,000,000` both fit, but their difference is `4,000,000,000`.

For bounds that far apart, use `std::midpoint(lo, hi)` from `<numeric>` in C++20. In the two-marker loop, test `lo + 1 < hi` so the condition also avoids forming the gap. Adding one is safe here because `lo < hi`.

### Example problem E1: Triangle of cans

**The statement.** A shop stacks cans in a triangle display. The top row has 1 can, the next row 2, and so on: row k has k cans. So k full rows hold 1 + 2 + … + k = k(k + 1) / 2 cans. You get t questions, each a number of cans N with 1 ≤ N ≤ 10^18. For each, print the smallest number of rows whose full triangle holds at least N cans. There are up to 10^5 questions.

**First attempt: count up.** Try k = 1, 2, 3, … until k(k + 1) / 2 ≥ N. For N = 10^18 the answer turns out to be 1,414,213,562, so one question needs about 1.4·10^9 rounds. That is about 14 seconds at 10^8 simple steps per second, for one question out of 10^5. Far too slow.

**Second attempt: a formula.** Solving k(k + 1) / 2 = N for k gives k = (√(1 + 8N) − 1) / 2, rounded up. But 8N can reach 8·10^18, and a `double` square root of a number that size has the same rounding trouble as the square root above. The result can be one off, on inputs you will never think to test.

**The key observation.** Ask "do k full rows hold at least N cans?". More rows always hold more cans, so the answers go no … no yes … yes as k grows. The answer to the problem is the first "yes". That is the template.

**Choosing the walls.**
- lo = 0 is a sure "no": zero rows hold 0 cans, and N ≥ 1.
- hi must be a sure "yes", and the question must be safe to compute at every middle below it. hi = 2·10^9 holds 2·10^9 · (2·10^9 + 1) / 2, about 2·10^18 cans, which is at least 10^18. The biggest product the code computes is below hi · (hi + 1), about 4·10^18, and a `long long` holds about 9.2·10^18. It fits.

The question:

{{code: SRC-03/triangle.teach.cpp region=enough}}

The search:

{{code: SRC-03/triangle.teach.cpp region=rows}}

For N = 1, 2, 3, 4, 6, 7, 10 and 10^18, the program printed 1, 2, 2, 3, 3, 4, 4 and 1414213562. Check a few by hand: 3 rows hold 1 + 2 + 3 = 6 cans, so 4 cans and 6 cans both need 3 rows, while 7 cans need a fourth row. The gap starts at 2·10^9, so each question takes at most 31 rounds, and 10^5 questions take about 3·10^6 rounds in total. The program was checked on 1,000 random inputs against the formula method, corrected exactly with 128-bit arithmetic, and on the 8 inputs above.

**The careless wall.** Suppose you write hi = 10^18, reasoning that "N is at most 10^18, so k is too". That wall is a true "yes". But the first middle is 5·10^17, and 5·10^17 · (5·10^17 + 1) is far beyond what a `long long` holds. In a real run with N = 10, the normal `-O2` build printed 52636400497535072 instead of 4. The checking build stopped at once with "Illegal instruction". A wall must be a sure answer **and** small enough that the question can be computed everywhere below it.

### A preview: binary search on the answer

The cans problem asked for the smallest k that is "enough". Many harder problems hide the same shape. In Laaksonen's example, several machines each need a fixed time per job, and you want the shortest time in which they can finish k jobs together [[book:GCP:70|(p. 55 printed)]]. Computing that time directly is awkward. Checking a proposed time T is easy: each machine finishes T divided by its time per job, rounded down, and you add those up. And the answer flips only once: if T is enough, any longer time is enough too. So the template finds the smallest T that works.

Sannemo calls this binary search on the answer, and makes the key point: it is often easier to check whether an answer is acceptable than to compute the best answer [[book:PAPS:196|(p. 184 printed)]]. The binary search on the answer article (SRC-05) is all about this idea: how to spot it, how to write the check, and how to choose the walls.

### Where the picture breaks

- **A real shelf can be out of order.** A shop assistant may put a fresh carton among old ones. The template needs the pattern no … no yes … yes exactly. If a "yes" sits among the "no" answers, the hands still stop somewhere, but possibly on the wrong spot, and no error appears.
- **Your hands can rest on the walls. The code must not.** In code, the walls at −1 and n are imaginary. Step 2 of the proof is what guarantees the code never reads them.
- **On a shelf you can see all the cartons.** The code sees only the ones it checks: at most 4 of the 9 here, and at most 20 of a million.
- **The walls are not always the ends of something.** When the template searches numbers, you choose the walls yourself, and choosing them is a real decision, as the cans problem showed.

### Mistakes and misconceptions

> [!watch] Mixing two loop shapes
> Starting the two-marker form with lo = −1 and hi = n, but writing `while (lo < hi)`, mixes two shapes. Smallest breaking case: a = {5}. Searching for the first a[i] ≥ 1, the loop reaches lo = −1, hi = 0, computes mid = −1, and the checking build stopped at "out-of-bounds index -1". Searching for 9 instead, it reaches lo = 0, hi = 1 and repeats mid = 0 forever. Use `hi - lo > 1` with these walls.

> [!watch] Keeping mid with a middle rounded down
> `lo = mid` together with `mid = (lo + hi) / 2` gets stuck when hi = lo + 1. Smallest breaking case: the stuck loop above, a = {1, 3, 5, 7} with x = 6, which stays at lo = 2, hi = 3 from round 3 on. Round the middle up in that shape, or use the two-marker template.

> [!watch] Computing the middle as (lo + hi) / 2 with negative bounds
> Division rounds towards zero, so the middle can equal hi. Smallest breaking case: lo = −3, hi = −2 gives mid = −2 = hi, and a half-open loop with `hi = mid` never ends. Write `lo + (hi - lo) / 2`.

> [!watch] A wall that is not really sure
> The template assumes ok(hi) is true without asking. Smallest breaking case: the integer square root with hi = 10^9 instead of 10^9 + 1. For N = 10^18 the true answer is 10^9 itself, which the "yes" wall wrongly claims is too big, and the program printed 999999999. Prove each wall before you write it.

> [!watch] A wall that overflows the question
> A wall can be a true answer and still break the program. Smallest breaking case: the cans problem with hi = 10^18. The first middle is 5·10^17, its product overflows, and N = 10 gave 52636400497535072. Pick the smallest wall you can prove, and check the largest value the question computes.

> [!watch] A question that does not flip exactly once
> "Is a[i] equal to x?" is not a no … no yes … yes question: the answers are "no", then "yes" on the copies of x, then "no" again. Smallest breaking case: a = {3, 5, 7}, x = 3. The template asks at index 1 (no), then index 2 (no), and returns 3, "not found", although 3 is at index 0. Ask "a[i] ≥ x?" and then check the element you land on.

> [!watch] Returning the wrong marker
> When the question is "a[i] > x?", hi is the first element bigger than x and lo is the last element ≤ x. Smallest breaking case: a = {1, 3, 5} with x = 3: the markers end at lo = 1 (value 3) and hi = 2 (value 5). Wanting the last element ≤ x and returning hi gives 5. Say in a comment which marker answers which question.

### Check yourself

**1. Predict the output.**
Run the template on a = {2, 4, 4, 4, 7, 9} with the question "a[i] ≥ 4?". Give mid and the two markers after each round.

<details class="answer">
<summary>Answer</summary>

Start: lo = −1, hi = 6. Round 1: mid = 2, a[2] = 4 is a "yes", so hi = 2. Round 2: mid = 0, a[0] = 2 is a "no", so lo = 0. Round 3: mid = 1, a[1] = 4 is a "yes", so hi = 1. The markers are now neighbours, and the answer is index 1, the first 4.

</details>

**2. Find the bug.**
An integer square root uses lo = 0 and hi = 1000000000 with the question "x · x > N?". It passes every sample. What input breaks it?

<details class="answer">
<summary>Answer</summary>

N = 10^18. The right answer is 10^9, but the template never asks about hi: it assumes hi is a "yes" (too big). Here hi is a "no", since 10^9 · 10^9 = N. The search returns lo = 999999999. The wall must be 10^9 + 1, whose square really is bigger than every allowed N.

</details>

**3. True or false, with a reason.**
In the two-marker template, it does not matter whether the middle is rounded up or down.

<details class="answer">
<summary>Answer</summary>

True. The loop only runs when hi − lo ≥ 2. Then half the gap, rounded either way, is at least 1 and at most hi − lo − 1, so mid is strictly between the markers. The proof only needs that. In the half-open and "keep lo" shapes the rounding does matter.

</details>

**4. Compute by hand.**
At most how many rounds does the template need on an array of 100 elements?

<details class="answer">
<summary>Answer</summary>

Seven rounds in the worst case. The initial markers are −1 and 100, a gap of 101. Keeping the larger half each time gives gaps `101 → 51 → 26 → 13 → 7 → 4 → 2 → 1`. A gap of one means the markers are neighbours and the loop stops.

</details>

**5. What changes if …**
you need the index of the last element **smaller than** x, instead of the first element ≥ x?

<details class="answer">
<summary>Answer</summary>

Nothing in the loop. Keep the question "a[i] ≥ x?" and return lo instead of hi. The last "no" is the last element smaller than x, and lo = −1 means there is none.

</details>

**6. Explain it back.**
In three sentences, explain why the template never reads a[−1] or a[n].

<details class="answer">
<summary>Answer</summary>

The loop runs only when the markers are at least 2 apart. Then the middle lies strictly between them, so it is above lo ≥ −1 and below hi ≤ n. Only mid is ever used as an index, so the walls at −1 and n are never read.

</details>

### Variants and next steps

- **The last "yes" instead of the first.** If the answers go yes … yes no … no, swap the roles: put the "yes" marker at −1 and the "no" marker at n, or ask the opposite question. The loop is the same.
- **Real numbers.** On a number line there is no "neighbour", so "stop when the markers are neighbours" has to become something else. [[SRC-03.04]], on searching real numbers, handles that.
- **Peaks, rotated arrays and searches with no known end.** [[SRC-03.05]] applies the template to questions that are not plain "a[i] ≥ x".
- **Binary search on the answer.** The preview above is the start of a whole technique, covered in SRC-05.
