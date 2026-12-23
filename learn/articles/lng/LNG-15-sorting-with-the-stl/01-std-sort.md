---
id: LNG-15.01
title: "std::sort"
level: L1
hard: false
prereqs: [CON-01, LNG-10.02]
cues: ["std::sort", "sort(v.begin(), v.end())", "half-open range", "sort an array", "sort a string", "ranges::sort", "O(n log n)", "median", "sort a part of a vector", "is_sorted"]
---

### Which days had the lowest takings?

A shop took `50, 10, 40, 10, 30` pounds from Monday to Friday. The owner asks two questions. What was the middle amount? Which days earned the least?

Sort the amounts and you get `10, 10, 30, 40, 50`. The middle amount is `30`. Now point to Tuesday. Which `10` was it? The sorted numbers alone cannot tell you. We need a way to keep the day attached as the amount moves.

C++ gives you `sort` to do the rearranging. You decide what moves together. First we will sort the amounts. Then we will sort whole records to answer the second question.

> [!picture]
> **Everyday picture: a helper with two bookmarks.** A long shelf of books stands in a library. You give a helper two bookmarks. The first goes *in front of* the first book to be arranged. The second goes *behind* the last one. The helper puts the books between the bookmarks in order. Books outside the bookmarks are not touched, and the helper never leaves the marked stretch.
>
> | In the library | In C++ |
> |---|---|
> | The shelf | a `vector`, an array or a `string` |
> | The first bookmark | the first iterator, `v.begin()` |
> | The second bookmark, behind the last book | the end iterator, `v.end()` |
> | "Put them in order" | `sort(first, last)` |
> | Books outside the bookmarks stay | elements outside the range are not touched |
> | Two bookmarks at the same place | an empty range: nothing to do |
> | The shelf now holds the new order | sorting happens **in place**, nothing is returned |

![Seven values; sorting from begin to begin plus four orders only the first four](img/range.svg)

### The idea in plain words

`sort(a, b)` takes two places in a sequence and puts everything from `a` up to, but not including, `b` into increasing order. That is all. It changes your container and returns nothing.

The two places are called **iterators**. For now, think of an iterator as a bookmark. `v.begin()` is the bookmark in front of the first element, and `v.end()` is the one right behind the last element. The next section on this topic and [[LNG-17]] say more about them. Here you only need those two.

The end is **exclusive**: the element at `b` is not part of the range. This is called a *half-open range*, and the whole library uses it. It has a pleasant property. The range from `a` to `b` has exactly `b − a` elements, and two ranges `[a, b)` and `[b, c)` fit together without a gap or an overlap.

### The precise version

The function lives in the header `<algorithm>`. With `#include <bits/stdc++.h>` you already have it. The usual calls look like this:

{{code: LNG-15/snippets.cpp region=sort-forms}}

Go through the five forms one by one.

1. `sort(v.begin(), v.end())` sorts the whole vector. This is the call you will write most often.
2. `sort(part.begin(), part.begin() + 3)` sorts the first three elements only. You can add a number to an iterator of a vector to move it forward. The other two elements stay where they were.
3. `sort(a, a + 4)` sorts a plain array of four elements. The name `a` itself works as the start. `a + 4` is the place behind the last element.
4. `sort(word.begin(), word.end())` sorts the characters of a string. The word `"monkey"` becomes `"ekmnoy"`.
5. `ranges::sort(v)` is the C++20 form for a whole container. It saves the two iterators. It needs `-std=c++20`, which this course uses throughout.

The order is increasing: the smallest element first. Equal elements end up next to each other. For `{4, 2, 5, 3, 5, 8, 3}` the result is `{2, 3, 3, 4, 5, 5, 8}`.

What can be sorted? Anything that has a `<`. Numbers go by value. Strings go in alphabetical order, with capital letters before small ones, because the character codes decide. Pairs and tuples go from left to right ([[LNG-14.04]]). Your own structs go by the `operator<` that you give them ([[LNG-14.05]]). If there is no `<`, the compiler stops with the "no match for `operator<`" message from that section.

The container must allow jumping to any position in constant time. That is true for `vector`, `array`, `string`, `deque` and plain arrays. It is not true for `list`, `set` and `map`. A `list` has its own member function, `l.sort()`. A `set` is sorted all the time, so it needs no call.

> [!why]
> **Why the end of a range is exclusive.** Take the range `[a, b)`, with `a` included and `b` left out. It holds exactly `b − a` elements, with no `+1` or `−1` to remember. An empty range is `[a, a)`, so there is no special case for "nothing to sort". Two neighbouring ranges `[a, b)` and `[b, c)` meet at `b` with no gap and no overlap, so splitting a job in two parts needs only one new point. And `v.end()` can be a place that holds no element at all, which a "last element included" rule could not express for an empty vector. Check with `v.begin() + 3`: the range from `begin()` to there holds `3` elements, and the element at that place is the fourth, which stays out.

### Example 1: the middle value

For the shop's five days, two amounts sit on either side of `30`. What if the shop also opens on Saturday and takes `20`? Now the sorted amounts are `10, 10, 20, 30, 40, 50`. There are two middle values. The owner chooses the **lower median**, the left one, so the answer is `20`.

{{code: LNG-15/snippets.cpp region=median}}

The function takes the vector **by value**, which makes a copy. That is on purpose. The caller's vector stays in its original order, and only the copy is sorted. If you want to sort the caller's data, take a reference and drop the copy.

Count from zero. For five days the middle index is `2`. For six days the middle indices are `2` and `3`, and we want `2` again. The expression `(n − 1) / 2` gives `4 / 2` or `5 / 2`. Both give `2` with integer division. This needs at least one day.

The median depends on position in sorted order. Sorting gives you every position. If you only want one, `nth_element` can do less work. We will return to it below.

### Example 2: the sum of the largest values

You have `n` numbers and want the sum of the `k` largest. The natural plan: put the largest in front, then add up the first `k`. That needs the *decreasing* order, which the next section shows. For now, here is the same idea in increasing order. Sort, then add the **last** `k`:

```text
sort(a.begin(), a.end());
long long sum = 0;
for (int i = n - k; i < n; ++i) sum += a[i];
```

With `a = {2, 9, 4, 7}` and `k = 2`, the sorted list is `{2, 4, 7, 9}`. The loop adds positions `2` and `3`: `7 + 9 = 16`.

Two small details decide whether this is right. The sum must be a `long long` when the numbers may be large. And the loop starts at `n − k`, which is correct for `k = 0` (nothing is added) and for `k = n` (everything is added). Test both ends before you trust it.

### What sorting does to the positions

Back to the five weekdays. Number Monday `1` through Friday `5`. Before sorting, put each amount beside its day number, as in [[LNG-14.02]].

| Order | First | Second | Third | Fourth | Fifth |
|---|---|---|---|---|---|
| As recorded | `(50, 1)` | `(10, 2)` | `(40, 3)` | `(10, 4)` | `(30, 5)` |
| By amount, then day | `(10, 2)` | `(10, 4)` | `(30, 5)` | `(40, 3)` | `(50, 1)` |

Read from the left while the amount is `10`. The day numbers are `2` and `4`, so **Tuesday and Thursday** tied for the lowest takings. The next amount is `30`. Can another `10` appear later? No. That would put a smaller amount after a larger one.

Look for these phrases in a statement: "print the original indices", "the day on which", "which student". Each one says that the position matters after the sort.

### What it costs

The C++ standard requires `sort` to run in `O(n log n)` time. The exact method depends on the compiler, but it is always one of the fast ones. The program below counts how often the comparison is called while sorting a shuffled list:

{{code: LNG-15/calls.cpp}}

{{code: LNG-15/calls.run.md}}

For `n = 10^6`, the count is about `2.4 · 10^7`. Compare it with `n · log₂ n`, which is about `2.0 · 10^7`. So the number of comparisons is a little above `n log₂ n`, as it should be. A full second on a judge allows roughly `10^8` simple operations, so sorting a million numbers takes a small fraction of it. Even `n = 10^6` strings of moderate length are usually fine.

The memory cost is small: the sort works in place, apart from a little stack for its recursion.

When the values are small whole numbers, there is something even faster: **counting sort**. You count how often each value occurs in an array indexed by the value, and then write the values out in order. It runs in `O(n + c)` for values up to `c`. Both of your books mention it ([[LNG-15.06]] builds the idea with sorting and scanning). Use `sort` first. Switch only when the input size makes you.

### Where the picture breaks

The helper in the library knows the books and can ask which goes first. `sort` knows nothing about your data except what `<` tells it. If `<` is unsuitable, the order will be unsuitable, and no warning appears.

Also, a helper works at a pace that depends on the shelf. `sort` takes about `n log n` steps whatever the order of the input. A list that is already sorted is no faster to sort, in practice, than a shuffled one. Do not rely on a "nearly sorted" shortcut.

### Common mistakes

> [!watch]
> **The second bookmark one too far.** Symptom: a crash or strange values in a plain array. Cause: `sort(a, a + n + 1)` includes one element behind the end. Fix: the end is `a + n`, one past the last element.

> [!watch]
> **The second bookmark one too early.** Symptom: the last element is in the wrong place. Cause: `sort(a, a + n - 1)` leaves out the last element. Fix: the end is exclusive, so use `a + n`.

> [!watch]
> **Sorting a** `list` **or a** `set`. Symptom: a very long error with "no match for `operator-`". Cause: those containers do not allow jumping to any position. Fix: use `l.sort()` for a `list`. A `set` is already in order.

> [!watch]
> **Expecting a result.** Symptom: `auto s = sort(v.begin(), v.end());` does not compile. Cause: `sort` returns nothing and changes the container itself. Fix: call it as a statement, or sort a copy first.

> [!watch] Losing the original positions
> The smallest amount stood on day 3. After sorting it is at place 0, and you print day 0. Sort pairs (amount, day), or a list of days with a comparison that looks at the amounts.

> [!watch]
> **Sorting inside a loop that runs many times.** Symptom: time limit exceeded. Cause: `n` calls of `sort`, each costing `n log n`, give `n² log n`. Fix: sort once before the loop, or keep a `set` that stays in order.

> [!watch] **Sorting a parallel list alone.** Symptom: names no longer fit their amounts. Cause: `sort(amount.begin(), amount.end())` moves only this vector, and `name` keeps its old order. Fix: put both values into a pair or struct and sort that, or sort a list of positions.


### Check yourself

1. **Q1:** What does `sort(v.begin() + 1, v.end())` leave untouched?

<details class="answer">
<summary>Show answer</summary>

For a nonempty vector, `v[0]` stays untouched. The first iterator points one position past it. With one element the range is empty and valid. For an empty vector, guard the call because even forming `v.begin() + 1` goes past the end.

</details>

2. **Q2:** After `string s = "banana"; sort(s.begin(), s.end());`, what is `s`?

<details class="answer">
<summary>Show answer</summary>

The result is `"aaabnn"`. The word contains three copies of `a`, one `b` and two copies of `n`. Sorting rearranges the six characters in the original string and keeps all duplicates.

</details>

3. **Q3:** A vector holds 10 elements. What is `v.end() - v.begin()`?

<details class="answer">
<summary>Show answer</summary>

`10`. The half-open range from `begin()` to `end()` has exactly as many elements as the difference.

</details>

4. **Q4:** The statement asks for "the index of the smallest element after sorting by value". What must you do before the sort?

<details class="answer">
<summary>Show answer</summary>

Store each value together with its index, for example in a `pair<int, int>`, and sort the pairs. After a plain sort of the values, the indices are lost.

</details>

5. **Q5:** About how many comparisons does `sort` need for `n = 1000`?

<details class="answer">
<summary>Show answer</summary>

Roughly `n · log₂ n`, which is about `10,000`. The measured count above was 11,877.

</details>

6. **Q6:** `v = {9, 4, 7, 1}`. What is `v` after `sort(v.begin(), v.begin() + 2);`?

<details class="answer">
<summary>Answer</summary>

`{4, 9, 7, 1}`. Only the positions 0 and 1 belong to the range, because the second bookmark is excluded.

</details>

### Variants and extensions

- **Checking order.** `is_sorted(v.begin(), v.end())` tells you whether a range is already in order. It is handy in `assert`s while you test.
- **Only the first few.** `partial_sort(v.begin(), v.begin() + k, v.end())` puts the `k` smallest in front, in order, and leaves the rest in no particular order. It is faster than a full sort when `k` is small.
- **Only the middle.** For `0 ≤ k < n`, `nth_element(v.begin(), v.begin() + k, v.end())` puts the right value at index `k` in linear time on average. Values on the left are at most that value, and those on the right are at least that value. Neither side needs to be sorted.
- **Sorting a slice by value.** Because iterators can be moved, you can sort any slice: `sort(v.begin() + l, v.begin() + r)` sorts the positions `l` to `r − 1`.
- **Strings and words.** To sort the words of a sentence, read them into a `vector<string>` and sort that.

### What to practise next

- **Drill 1:** read `n` numbers and print them in increasing order, separated by spaces, with no space at the end.
- **Drill 2:** print the lower median of `n` numbers, and also the upper median.
- **Drill 3:** read a word and print `YES` if its letters, once sorted, equal the letters of a second word, which means they are anagrams.

### Quick recap

- `sort(first, last)` puts the range from `first` up to, but not including, `last` into increasing order.
- Use `v.begin(), v.end()` for a vector, `a, a + n` for an array and `ranges::sort(v)` in C++20.
- Both forms change the range. `std::sort` returns nothing. `std::ranges::sort(v)` returns the end iterator. Save a copy if the original order matters.
- Cost: about `n log₂ n` comparisons, fast enough for `n` up to a few million.
- The original positions are lost, so store them with the values when they matter.
