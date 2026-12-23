---
id: GRD-02.05
title: "Minimising sums, and optimal caching"
level: L3
hard: false
prereqs: [GRD-02.04]
cues: ["minimising sums", "minimise the sum of distances", "median minimises absolute differences", "mean minimises squared differences", "optimal caching", "farthest in the future", "Belady's rule", "offline cache eviction", "fewest cache misses", "evict the page needed last", "least recently used comparison", "next use array", "set of next uses", "online versus offline"]
---

> [!story] The librarian who has next week's reading list
> A library desk has room for three books. The reading group will ask for books one after another, and the librarian has the **whole list** for the week. When a book is requested that is not on the desk, she must fetch it from the shelves, which is slow. If the desk is full, she must first send one book back. Which one?
>
> She looks at the list. Of the three books on the desk, one is needed again tomorrow, one the day after, and one not before the end of the week. She sends back the book that is **wanted farthest in the future** (or never again). Every other choice means a trip to the shelves sooner. That rule uses no tricks, and it gives the smallest possible number of trips.

This section has two parts, both about getting a total as small as possible with a simple rule. The first is a pair of short classical facts: which number `x` makes a sum of distances smallest ([[book:CPH:71|(CPH ch. 6, minimizing sums)]]). The second is **optimal caching** with a known request list ([[book:KT:157|(KT §4.3)]], [[book:CLRS:581|(CLRS §15.4)]]).

### The picture: a desk with a reading list

> [!picture] Send back the book that is wanted last
> The desk holds `k` books. The list shows every request in order. On a request for a book that is not on the desk, we pick a book to send back. For each book on the desk we find its **next request**: the first position after now where it appears, or "never". The book with the latest next request goes.
>
> | In the library | In C++ |
> |---|---|
> | the desk with `k` slots | the cache, at most `k` pages |
> | a request for a book on the desk | a hit, no cost |
> | a request for a book that is not on the desk | a miss, cost 1 |
> | the reading list for the week | the whole request array, known in advance |
> | "when is this book needed next" | `nextUse[i]`, the next position of the same page (`n` if none) |
> | send back the book needed last | evict the page with the largest next use |
> | a librarian who cannot see the list | an **online** cache such as least recently used |

![A desk with three books. Book 1 is needed at step 1, book 2 at step 2, and book 3 at step 6. A new book is wanted, so book 3, needed last, goes back to the shelf.](img/librarian.svg)

### The idea in plain words

#### Minimising a sum of distances

Given numbers `a_1, ..., a_n`, choose `x` to make `Σ |a_i - x|^c` as small as possible, for `c = 1` or `c = 2`.

- `c = 1` **Choose a median.** Sort the values and pair the smallest with the largest, then the second smallest with the second largest, and so on. For any pair `a ≤ b`, the sum `|a − x| + |b − x|` is at least `b − a`, with equality anywhere in `[a, b]`. The middle interval lies inside every outer interval. If one value remains unpaired, choose it. For `[1, 2, 9, 2, 6]`, the outer pairs contribute `9 − 1 = 8` and `6 − 2 = 4` at `x = 2`. The unpaired 2 contributes zero. With an even count, any point between the middle values works.
- `c = 2` **Choose the mean.** Expanding the squares gives `Σ (a_i - x)^2 = n x^2 - 2 x Σ a_i + Σ a_i^2`. This is a parabola in `x` that opens upwards, with its lowest point at `x = (Σ a_i) / n`, the **mean**. If `x` has to be a whole number, test the two whole numbers around the mean and keep the better one. For `[1, 2, 9, 2, 6]` the mean is `4` and the sum is `9 + 4 + 25 + 4 + 4 = 46`.

{{trace: GRD-02/median.trace.md}}

The table shows both curves for `x` from 0 to 10. The first sum bottoms out at `x = 2` with 12, and the second at `x = 4` with 46. The first curve is a chain of straight pieces, and its lowest point is a kink at the median. The second is a smooth parabola.

The two facts reach further: for the sum of distances in two dimensions with steps along the axes, the `x` and `y` coordinates are independent, so you take the median of each.

#### Optimal caching

**The problem.** A cache holds `k` pages. Requests come in a known order. A request for a page that is in the cache is a **hit**. Otherwise it is a **miss**: the page is loaded, and if the cache is full, one page is evicted first. Minimise the number of misses.

**The rule: farthest in the future** (Belady's rule). On a miss with a full cache, evict the page whose next request is farthest away, or that is never requested again.

**Why it is optimal.** The proof is an exchange argument ([[GRD-02.02]]), with one new difficulty: the two schedules being compared have **different caches**, so a swap of two neighbours is not available. Instead, start from any schedule `S` and the farthest-in-future schedule `F`, and make `S` agree with `F` at the first request where they differ, without adding misses.

- The first disagreement is a miss where `F` evicts page `e` (next needed latest) and `S` evicts a different page `f`. Because `e` is needed latest, `f` is needed before `e` (or `e` is never needed).
- Let `S'` evict `e` instead of `f`. The two caches now differ in one page: `S'` holds `f` where `S` holds `e`.
- Let `S'` copy `S` from then on. Two things can happen first. If `S` evicts `e` (to load something else), `S'` evicts `f` at the same moment, and the caches are equal again, with no extra miss for `S'`. Otherwise, the next time either of the two pages is requested, it is a request for `f` (it comes before `e`): `S'` has `f` and gets a hit, while `S` has a miss. So `S'` is one miss ahead, and it can follow `S` after that.
- In both cases `S'` has no more misses than `S`, and it agrees with `F` for one more request. Repeat. After at most `n` rounds, `S` has become `F` without ever getting worse.

(The textbook proof adds one more step, "reduced schedules" that load a page only when it is requested, and covers the case analysis in detail: [[book:KT:157|(KT §4.3)]].)

### A tiny example by hand

A cache of 3 pages and the requests `1 2 3 4 1 2 5 1 2 3 4 5`.

{{trace: GRD-02/cache.trace.md}}

The first three requests are misses that fill the cache. Request 4 (page 4) needs a free place. The pages on the desk are 1, 2 and 3, needed next at requests 5, 6 and 10. The latest is page 3, so 3 goes. Requests 5 and 6 are hits. Request 7 (page 5): pages 1, 2, 4 are needed next at 8, 9 and 11, and page 4 goes. Requests 8 and 9 are hits. Request 10 (page 3): pages 1 and 2 are never needed again, so either may go (the trace takes page 1). Request 11 (page 4): pages 3 and 2 are never needed again, so either may go (the trace takes page 3). Request 12 is a hit. There are 7 misses in 12 requests.

### The precise version

**Distances and squares.**

{{code: GRD-02/snippets.cpp region=sum-abs}}

`sumAbs` and `sumSquares` return the two totals for a given `x`.

**The best** `x`.

{{code: GRD-02/snippets.cpp region=median-mean}}

Both helpers require a nonempty list. `medianOf` uses `nth_element` on a copy and selects the upper middle value for an even count. `meanRounded` computes `low = ⌊sum / n⌋` and compares the costs at `low` and `low + 1`. It picks the smaller candidate on a tie. Check that the sum and both squared costs fit the types used. The example tested both helpers against every integer from −12 to 12 on 400 random lists of up to eight numbers.

**Caching with the farthest-in-future rule, the simple way.** For each miss with a full cache, look up the next request of every cached page by scanning forward.

{{code: GRD-02/snippets.cpp region=optimal-misses}}

**For comparison, least recently used.** The online rule that evicts the page whose last use is the oldest.

{{code: GRD-02/snippets.cpp region=lru-misses}}

On the request list above, the optimal rule has 7 misses and the least-recently-used rule has 10. A run on 2000 random request lists (40 requests, 6 pages, a cache of 3) gives the general picture.

{{code: GRD-02/lru-vs-opt.run.md}}

On average the optimal rule misses about 14.5 times and the online rule 21.0 times. The optimal rule was never beaten and never tied in these random lists. That is the price of not seeing the future.

### Why it works

**Which direction helps?** For integer inputs and integer `x`, count the values strictly below, equal to and strictly above `x` as `L`, `E` and `R`. Moving right one unit changes total distance by `L + E − R`. Moving left changes it by `R + E − L`. Equal values get farther away in **both** directions. For `[1, 2, 2, 6, 9]` at `x = 2`, the counts are `1, 2, 2`, so moving right adds 1 and moving left adds 3. Neither direction helps when each strict side holds at most half the values. That is the median condition.

**Caching.** The exchange argument above gives, for any schedule, a schedule that agrees with farthest-in-future for one more request at no extra cost. After `n` steps they are the same. So no schedule has fewer misses than farthest-in-future.

**Why the exchange needs "needed last".** The key line is "`f` is needed before `e`". It is what makes the first difference between the caches show up as a request for `f`, where the new schedule wins. If we evicted a page needed sooner, the first difference could be a request for the evicted page, which costs a miss.

**Check on the tiny example.** The trace picks the evicted page by reading the "next use" column, and the table shows 7 misses. A search over every possible eviction also gives 7, which the program checks on every small random input.

### What it costs

| Step | Cost |
|---|---|
| median with `nth_element` | `O(n)` average |
| mean | `O(n)` |
| next-use array | `O(n log n)` with a map, or `O(n)` with compressed pages |
| farthest-in-future with a set of `(next use, page)` | `O(n log k)` |
| farthest-in-future by scanning | `O(n k)` per miss in the worst case, `O(n^2 k)` overall for the simple code above |

### Example problem E1: the desk and the list

> **Problem.** A cache holds `k` pages. You are given all `n` requests in advance. A request for a page that is not in the cache is a miss, and if the cache is full one page must leave first. The cache starts empty. Print the smallest possible number of misses.
>
> Limits: n up to 2·10^5, 1 ≤ k ≤ n, page numbers up to 10^9.

**Plan.**
1. For each position `i`, find the next position with the same page (`n` if none). Do this by walking from the back with a map from page to its latest seen position.
2. Keep the cache as a set of pairs `(next use, page)`, so the page to evict is the last element of the set. Keep also a map from each cached page to its current next use, so its pair can be found.
3. For each request: if the page is cached, erase its old pair (a hit). Otherwise count a miss, and if the cache is full, erase the last pair. Then insert the new pair `(nextUse[i], page)`.

{{code: GRD-02/cache.teach.cpp region=solve}}

On a hit, the old pair is replaced by the new one with the next use of this request. The pair's first number is always the index of the **next** request of that page, so after a hit it moves forward.

The program was checked against a brute-force program that tries every possible eviction at every miss (depth-first, with up to 11 requests and a cache of 1 to 3 pages). The random inputs have three kinds of page numbers: from 3 values, from 5 values, and from a pool of 6 numbers up to 10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single request, the same page five times with a cache of one, `1 2 3 1 2 3` with a cache of two, the twelve-request list above with a cache of three, large page numbers mixed with small ones, and nine different pages with a cache of two (all misses).

**Cost.** `O(n log n)` time, `O(n)` memory.

**Contest version.** A shorter program that scans forward for each cached page. It takes `O(n^2 k)` time in the worst case, so use it only when `n` is a few thousand.

{{code: GRD-02/cache.contest.cpp region=snippet}}

`find` returns the end of the range when the page is not requested again, and the position `n` then stands for "never". It passed the same tests.

### Where the picture breaks

- **The librarian sees the future.** Real caches do not. An online rule such as least recently used can do much worse than the best offline rule on some request lists. The offline rule is still useful as a **yardstick**: the number of misses of any real rule is at least that of farthest-in-future.
- **All books cost the same to fetch.** If pages have different fetch costs or different sizes, the rule is no longer optimal, and the problem becomes hard in general.
- **Only one desk.** With several levels of cache the problem changes.
- **The distance formula matters.** For travel along the axes, minimise the horizontal and vertical distances separately using coordinate medians. With straight-line distance in the plane, coordinate medians need not minimise the total.

### Mistakes and misconceptions

> [!watch] Evicting the page used least often
> The rule is about **when** the page is next needed, not how often. A page that is used often but not for a long time should go.

> [!watch] Forgetting the pages that are never needed again
> Their next use is "infinity", which is the best choice for eviction. Give them the value `n`, larger than every real position.

> [!watch] Looking backwards instead of forwards
> Page A was used just now and never again. Page B was used long ago and comes next. "Longest unused" throws out B and must load it again at once. The best choice throws out the page whose **next** use is farthest away: A.

> [!watch] Letting the set and the map disagree
> The set of `(next use, page)` and the map from page to next use must change together. Erase the old pair before you insert the new one, or the set will contain a stale entry.

> [!watch] Taking the mean for the sum of absolute distances
> The mean is for squares. For absolute distances, the mean can be far from the best point when one value is far away.

> [!watch] Taking the upper median or the lower median inconsistently
> With an even count, both middle values (and everything between) give the same sum. Any is fine for the **value** of the sum, but the printed `x` may need a rule from the statement.

> [!watch] Rounding the mean the wrong way
> For `[-2, -2, -1]` the mean is `-5/3`. Integer division gives `-1`, with squared cost 2. At `-2` the cost is 1. Compute the floor first and test it and the next integer.

### Check yourself

**1. Predict.**
Values `3, 8, 1, 4, 100`. What `x` gives the smallest sum of absolute distances, and what is the sum?

<details class="answer">
<summary>Show answer</summary>

Sorted: `1 3 4 8 100`. The median is 4. The sum is `3 + 1 + 0 + 4 + 96 = 104`.

</details>

**2. Find the bug.**
A program computes the best meeting point on a street as the **mean** of the house positions. When is it wrong, and why?

<details class="answer">
<summary>Show answer</summary>

For absolute distances the mean works exactly when it is also a median. In `[1, 2, 3]` both are 2. In `[1, 2, 99]` the mean is 34. Choosing 34 costs `33 + 32 + 65 = 130`, while choosing the median 2 costs `1 + 0 + 97 = 98`.

</details>

**3. Evict which page?**
The cache holds pages A, B, C. The remaining requests are `D A C D B`. D misses. Which page does farthest-in-future evict?

<details class="answer">
<summary>Show answer</summary>

After D, the next uses are A at position 2, C at position 3, B at position 5. B is needed last, so B is evicted.

</details>

**4. LRU against the future.**
Cache of 2, requests `1 2 3 1 2 3`. How many misses with farthest in the future, and how many with least recently used?

<details class="answer">
<summary>Show answer</summary>

Farthest in the future: requests 1 and 2 miss. Request 3 misses, and page 2 is needed last (position 5, against position 4 for page 1), so 2 is evicted. The next request, 1, hits. Request 2 misses; page 1 is never needed again and page 3 is needed at position 6, so 1 is evicted. The last request, 3, hits. That gives 4 misses. Least recently used misses on every request: 6.

</details>

**5. Why not "least often used"?**
Give a short request list where evicting the least frequently used page is worse than farthest in the future.

<details class="answer">
<summary>Show answer</summary>

Cache of 2, requests `1 1 1 2 3 2 3 2 3`. After 1, 1, 1 and 2, the request for 3 must evict one: 1 has been used three times and 2 once, so "least often used" evicts 2, which is needed again right away. Farthest in the future evicts 1, which is never needed again.

</details>

**6. Squares with whole numbers.**
Values `1, 2, 2, 10`. The mean is 3.75. Which whole number `x` gives the smallest sum of squares?

<details class="answer">
<summary>Show answer</summary>

Test 3 and 4. At `x = 3`: `4 + 1 + 1 + 49 = 55`. At `x = 4`: `9 + 4 + 4 + 36 = 53`. The best is 4.

</details>

### Variants and extensions

- **Median in other problems.** "Make all numbers equal with the fewest steps of ±1" has the median as the target value. "Place a depot to minimise the total walk along a road" is the same problem.
- **Weighted median.** For non-negative weights with positive total weight, the best `x` is the point where the weight on each side is at most half of the total.
- **Mean and variance.** The smallest sum of squares is `n` times the variance. The identity `Σ(a_i - x)^2 = n(m - x)^2 + Σ(a_i - m)^2` with `m` the mean shows why the mean is the minimum.
- **Caching with writes or sizes.** Different sizes and costs lead to hard problems; the simple rule is a lower bound at best.
- **Online algorithms.** The best online rules are measured against the optimal offline rule, and the ratio is called the competitive ratio.

### What to practise next

- **Drill 1:** compute the best meeting point on a line for 10 houses with the median, and check against a loop over all positions.
- **Drill 2:** implement farthest-in-future with the set, and compare it with the scanning version on 1,000 random lists.
- **Drill 3:** run least recently used and first in first out on the same lists, and count the lists where one beats the other.

### Quick recap

- The sum of absolute distances is smallest at the **median**, the sum of squares at the **mean**.
- For a whole-number `x`, test the whole numbers next to the mean.
- With the full request list known, evict the page that is **requested farthest in the future** (or never). This minimises misses.
- The proof exchanges the first different eviction, and shows the new schedule is no worse.
- Online rules, such as least recently used, cannot see the list and miss more. The offline optimum is the yardstick.
- Store the next use of each position and keep the cache as a set of `(next use, page)`.
