---
id: LNG-17.08
title: "The main algorithms"
level: L1
hard: false
prereqs: [LNG-17.07]
cues: ["sort", "reverse", "accumulate", "count", "count_if", "find", "min_element", "max_element", "lower_bound", "upper_bound", "binary_search", "next_permutation", "unique", "iota", "partial_sum", "all_of", "accumulate overflow", "sorted range needed"]
---

### Tools on the wall

The sorted scores are `1, 1, 3, 4, 5`. How many players scored `1`? You could walk along the row counting them. Now suppose the row has a million scores and you have to answer a hundred thousand questions like this. Can you find where the ones start and stop instead?

The standard library gives you two tools for those boundaries. Like `sort` in [[LNG-15]], they work on a **range** described by two iterators. Most tools here live in `<algorithm>`. The one that adds the scores lives in `<numeric>`. The important part of learning each tool is knowing what has to be true before you use it.

> [!picture]
> **Everyday picture: a workshop wall of labelled tools.** Every tool hangs on a hook, with a label that says what it does and what it needs. Some work on any board: *the saw*, *the ruler*, *the counter*. A few work only on a board that has been planed first: the *bisecting gauge* that finds a mark in a few touches. You tell each tool which part of the board to work on, from the first mark to the mark *after* the last one.
>
> | In the workshop | In C++ |
> |---|---|
> | The board | a container: `vector`, `string`, array |
> | The marks "from here to there" | two iterators `first, last` (half-open) |
> | The saw: cuts the board in order | `sort(first, last)` |
> | Turning the board round | `reverse(first, last)` |
> | The counter: how many marks of this kind | `count(first, last, x)` |
> | The ruler: where is the first mark of this kind | `find(first, last, x)` |
> | Measuring the longest and the shortest | `max_element`, `min_element` |
> | The adding machine | `accumulate(first, last, start)` |
> | The bisecting gauge, which needs a planed board | `lower_bound`, `upper_bound`, `binary_search` |
> | A numbering machine: 0, 1, 2, … | `iota(first, last, 0)` |

![In the sorted range 1 1 3 4 5, lower_bound(1) is index 0 and upper_bound(1) is index 2](img/bounds.svg)

### The idea in plain words

All algorithms of this section have the same shape: the name, then two iterators, then maybe a value or a rule. They return one of three things.

- **An iterator** to a position: `find`, `min_element`, `max_element`, `lower_bound`, `upper_bound`. To get an *index*, subtract `v.begin()`. If the search fails, the result is the `last` iterator.
- **A value**: `count`, `accumulate`, `binary_search` (a `bool`), `all_of`.
- **Nothing, but a change in place**: `sort`, `reverse`, `fill`, `iota`, `next_permutation` (it also returns a `bool`).

Two things never change. The range is half-open, `[first, last)`. And the tool works on the range you give, not on the whole container, so `sort(v.begin(), v.begin() + 3)` sorts only the first three elements.

### The precise version

The tools you will use most often:

| Tool | Job | Cost | Needs sorted? |
|---|---|---|---|
| `sort(f, l)` | sort | `O(n log n)` | no |
| `reverse(f, l)` | reverse the order | `O(n)` | no |
| `accumulate(f, l, init)` | sum, starting from `init` | `O(n)` | no |
| `count(f, l, x)`, `count_if(f, l, pred)` | how many | `O(n)` | no |
| `find(f, l, x)`, `find_if(f, l, pred)` | first match, as an iterator | `O(n)` | no |
| `min_element(f, l)`, `max_element(f, l)` | first smallest or largest | `O(n)` | no |
| `lower_bound(f, l, x)` | first element `≥ x` | `O(log n)` on random access | **yes** |
| `upper_bound(f, l, x)` | first element `> x` | `O(log n)` on random access | **yes** |
| `binary_search(f, l, x)` | is `x` there? | `O(log n)` | **yes** |
| `unique(f, l)` | squeeze runs of equal values | `O(n)` | groups of equal values together |
| `next_permutation(f, l)` | the next arrangement | `O(n)` per call | start sorted to see all |
| `iota(f, l, start)` | fill with `start, start+1, …` | `O(n)` | no |
| `partial_sum(f, l, out)` | running totals | `O(n)` | no |
| `all_of`, `any_of`, `none_of` | does the rule hold for all, any, none | `O(n)` | no |
| `fill(f, l, x)` | set every element to `x` | `O(n)` | no |

A tour, with the answer for each check written next to it:

{{code: LNG-17/snippets.cpp region=algo-tour}}

For `v = {5, 1, 4, 1, 3}`: the sum is `14`, the value `1` appears `2` times, the first `4` is at index `2`. The smallest is `1`, the largest `5`, and `max_element` points to index `0`. After sorting, `v = {1, 1, 3, 4, 5}`: the first `1` is at index `0` and the first element greater than `1` is at index `2`. `binary_search` says that `4` is present and `2` is not. After `reverse` it reads `5 4 3 1 1`.

Notice that `min_element` and `max_element` return the **first** of equal extremes. With ties, if you need the last one, use reverse iterators, or write a loop.

### Example 1: the start value of `accumulate`

`accumulate(first, last, init)` adds the elements to `init`. The **type of** `init` decides the type of the sum. Here are three numbers of two billion each:

{{code: LNG-17/sum-types.run.md}}

Each element fits in a 32-bit `int`, but their sum is `6,000,000,000`. The initial value sets the accumulator type. With `0`, an intermediate addition overflows signed `int`, so the behaviour is undefined. The `1,705,032,704` shown here is just one observed result. Starting with `0LL` makes the additions use `long long` and gives the exact sum.

So write `accumulate(v.begin(), v.end(), 0LL)` whenever the sum can exceed about two billion. The same is true for products with `multiplies<>()` and a start value of `1LL`. This is one of the most common silent bugs in contest code.

### Example 2: counting equal elements in a sorted vector

In a sorted vector, equal values sit side by side. `lower_bound(x)` points to the first of them. `upper_bound(x)` points one past the last. So the number of copies of `x` is `upper_bound − lower_bound`:

```text
sort(v.begin(), v.end());
int copies = upper_bound(v.begin(), v.end(), x) - lower_bound(v.begin(), v.end(), x);
int smaller = lower_bound(v.begin(), v.end(), x) - v.begin();       // how many elements are < x
```

In the diagram, for `1 1 3 4 5` and `x = 1`: `lower_bound` is index `0`, `upper_bound` is index `2`, so there are `2` copies, and `0` elements are smaller. If `x` is not in the vector, the two iterators are equal, and the difference is `0`. For `x = 2`, both are index `2`: there are no `2`s, and `2` elements are smaller.

This is the technique of [[SRC-03]] in its everyday form. It answers many questions about a sorted array in `O(log n)`: how many elements are `< x`, `≤ x`, `≥ x`, or in the range `[a, b]`. For a `set`, use the member functions, never these ([[LNG-17.04]]).

> [!why]
> **Why** `lower_bound` **finds the first element** `≥ x`. In a sorted range, the test "`element < x`" is true for a block of elements at the front and false for all the rest. There is a *boundary* between true and false, and `lower_bound` looks for it. It keeps a range `[lo, hi)` in which the boundary lies, looks at the middle element, and cuts away half: if the middle is `< x`, the boundary is to the right, so `lo` moves behind the middle. Otherwise the boundary is at the middle or to the left, so `hi` moves to the middle. Each step halves the range, so there are about `log₂ n` steps. When `lo == hi`, the boundary is found: everything before it is `< x`, and the element at it is `≥ x`. The proof of correctness is the invariant "everything before `lo` is `< x`, and everything from `hi` on is `≥ x`". On an unsorted range the block structure is missing, and the invariant does not hold, so the answer is meaningless. `upper_bound` is the same with the test "`element ≤ x`".

### Example 3: trying every order with `next_permutation`

Four jobs must be done one after another, and the cost of job `b` right after job `a` is `cost[a][b]`. Find the cheapest order. With few jobs, try them all. `next_permutation` rearranges a range into the next arrangement in dictionary order, and returns `false` after the last one. It is used with a `do … while` loop:

{{code: LNG-17/snippets.cpp region=next-perm}}

The vector `p` starts as `0 1 2 …`, which is the smallest arrangement. Each call produces the next one: `0 1 2`, `0 2 1`, `1 0 2`, `1 2 0`, `2 0 1`, `2 1 0`, then `false`. All `n!` arrangements are visited exactly once. The loop must start from the **sorted** order, or it would stop early and miss the arrangements that come before the start.

For the cost table with the rows `0 5 9`, `5 0 1` and `9 1 0`, the order `0 1 2` costs `5 + 1 = 6`, and the order `1 0 2` costs `5 + 9 = 14`. The minimum is `6`.

The method costs `O(n · n!)`. That is fine for `n ≤ 8` (40,320 arrangements) or `n ≤ 10` (3,628,800), and impossible for `n = 12` (479 million). The same style of brute force is the base for checking a clever solution on small inputs.

### Squeezing, filling and numbering

A few small tools make setup code short:

- `unique(f, l)` moves the first of each run of equal neighbours to the front and returns the new end. It is used with `erase`, and on a sorted range it removes duplicates ([[LNG-15.06]]).
- `iota(f, l, start)` writes `start, start+1, …`. `iota(id.begin(), id.end(), 0)` makes an array of indices, which you can sort by a rule to get the order of the values ([[LNG-15.03]]).
- `partial_sum(f, l, out)` writes the running totals: `5 4 3 1 1` gives `5 9 12 13 14`. It is the prefix-sum array in one call.
- `fill(f, l, x)` sets every element.
- `all_of(f, l, pred)`, `any_of`, `none_of` test a rule over the range.
- `max({a, b, c})` and `min({a, b, c})` take a list of values, so you do not need nested `max(a, max(b, c))`.

### What it costs

All the tools of the table work in a single pass over the range, except the sort (`n log n`) and the binary-search family (`log n`, on a random access range). The one big pitfall is applying a general algorithm to a container that has a better member: `count(s.begin(), s.end(), x)` on a `set` takes `O(n)`, where `s.count(x)` takes `O(log n)`. The same holds for `find` and `lower_bound` on sets and maps.

### Where the picture breaks

In a workshop, a tool that needs a planed board would not work on a rough plank, and you would notice. The library does not notice. This program searches an unsorted vector for the value `4`. In the normal build:

{{code: LNG-17/unsorted-release.run.md}}

The search returns the answer `2`, and the program goes on as if all is well. The value `4` is in fact at index `2` here, by luck, but the function gave no promise. With the checking build, the library tests the precondition and stops:

{{code: LNG-17/unsorted-checking.run.md}}

The message says that the elements are "not partitioned by the value". That is the library's way of saying: the range is not sorted around `4`. It is one more reason to run your tests with the checking flags.

Also, the labels "first" and "last" are misleading for `max_element`. The tool returns the position of the first of equal maxima. It does not tell you how many there are.

### Common mistakes

> [!watch]
> `accumulate` **with** `0`. Symptom: a wrong sum for large values, with no error. Cause: the type of the start value is `int`, so the additions are done in `int`. Fix: `0LL`.

> [!watch]
> `lower_bound` **or** `binary_search` **on an unsorted range.** Symptom: wrong answers that vary with the input, mostly right on small tests. Cause: no sorted block structure. Fix: sort first, and test with `-D_GLIBCXX_DEBUG`.

> [!watch]
> `*max_element(v.begin(), v.end())` **on an empty vector.** Symptom: a crash or garbage. Cause: for an empty range, `max_element` returns `last`, which must not be read. Fix: check `!v.empty()`.

> [!watch]
> **Why did the size stay the same?** `unique` returns a new logical end. The prefix before it contains one element from each consecutive run of equal values. The remaining elements are valid but their values are unspecified. Cut off that tail with `auto last = unique(v.begin(), v.end()); v.erase(last, v.end());`

> [!watch]
> `next_permutation` **from an unsorted start.** Symptom: some arrangements are never tried, and the minimum is wrong. Cause: the loop stops at the last arrangement in dictionary order, and the ones before the start are skipped. Fix: `sort` the range first, or use `iota`.

> [!watch]
> **A general algorithm on a** `set`. Symptom: a correct but slow program. Cause: `find`, `count` or `lower_bound` as free functions walk the set one element at a time. Fix: the members `s.find`, `s.count`, `s.lower_bound`.

> [!watch] **A comparison with** `<=` **in** `sort`. Symptom: a crash on inputs with many equal elements. Cause: `sort` expects "comes strictly before". With `<=` two equal elements would each come before the other, and the loop inside may run out of the array. Fix: always use `<` or `>`, and return `false` for equal elements.


### Check yourself

**Which operation costs the walk?** In a sorted vector and a multiset, find the number of elements strictly below a key. Both containers can locate the boundary quickly. Is the rest equally cheap?

<details class="answer">
<summary>Show the reasoning</summary>

In the vector, subtract the beginning iterator from the lower bound in constant time. In the multiset, use its member lower_bound for the logarithmic search. Counting from begin to that iterator still walks one element at a time. A key above every value exposes the full walk.

</details>

1. **Q1:** What does `accumulate(v.begin(), v.end(), 0.0)` return type-wise for a vector of ints?

<details class="answer">
<summary>Show answer</summary>

A `double`. The type of the start value decides the type of the sum.

</details>

2. **Q2:** In the sorted vector `{2, 2, 5, 5, 5, 9}`, what are `lower_bound(5)` and `upper_bound(5)` as indices?

<details class="answer">
<summary>Show answer</summary>

`2` and `5`. The three `5`s sit at indices `2`, `3` and `4`, and `upper_bound` points one past the last.

</details>

3. **Q3:** How many arrangements does `next_permutation` visit for `n = 5` distinct elements, starting from the sorted order?

<details class="answer">
<summary>Show answer</summary>

`5! = 120`, each exactly once, and then it returns `false`.

</details>

4. **Q4:** Which index does `max_element` report for `{3, 7, 7, 1}`?

<details class="answer">
<summary>Show answer</summary>

`1`, the first of the two `7`s.

</details>

5. **Q5:** What is the cheapest way to ask "is `x` in this set"?

<details class="answer">
<summary>Show answer</summary>

The member `s.count(x)` or `s.find(x) != s.end()`, which cost `O(log n)`. The free `find` would walk the set in `O(n)`.

</details>

### Variants and extensions

- `nth_element(f, nth, l)` puts the element that would be at position `nth` in sorted order there, in `O(n)` on average. Everything before it is not larger, everything after it is not smaller.
- `partial_sort` sorts only the first `k` positions.
- `rotate(f, mid, l)` moves the block `[mid, l)` in front of `[f, mid)`.
- `merge`, `set_union`, `set_intersection` combine two sorted ranges in `O(n + m)`.
- `is_sorted` checks the precondition of the binary-search tools.
- `gcd` **and** `lcm` are in `<numeric>` since C++17.
- **Ranges.** In C++20, `ranges::sort(v)`, `ranges::max_element(v)` and `ranges::lower_bound(v, x)` take the container itself.
- `random_shuffle` is gone in C++17. Use `shuffle(f, l, rng)` with a generator.

### What to practise next

- **Drill 1:** compute the sum of a vector of `10^5` numbers up to `10^9`, with `accumulate` once with `0` and once with `0LL`, and compare the outputs.
- **Drill 2:** for a sorted vector and many queries `[a, b]`, print how many elements lie in the range, using two binary searches per query.
- **Drill 3:** list all arrangements of `{1, 2, 3, 4}` with `next_permutation` and count them.

### Quick recap

- A tool takes a half-open range and returns an iterator, a value, or changes the range in place.
- `accumulate` takes the type of its start value: use `0LL` for sums that may be big.
- On a sorted vector the two bounds take `O(log n)` time. For `1, 1, 3, 4, 5`, the ones occupy indices `[0, 2)`, so there are `2 − 0 = 2`. On a `set`, use the member functions. Its iterators cannot be subtracted.
- `next_permutation` needs a sorted start to visit all arrangements; it costs `O(n · n!)` overall.
- `min_element` and `max_element` return the first of equal values.
- On a `set` or `map`, use the member functions, not the free ones.
