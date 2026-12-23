---
id: LNG-18.02
title: "Erasing one copy from a multiset"
level: L3
hard: false
prereqs: [LNG-18.01]
cues: ["erase one copy from a multiset", "multiset erase removes all copies", "erase(s.find(x))", "multiset count is slow", "sliding window maximum and minimum with a multiset", "window range", "remove the element that leaves the window", "a bag of numbers with duplicates", "smallest and largest of a changing collection", "multiset begin and rbegin", "equal_range", "erase an iterator not a value", "why did my window shrink", "multiset versus map of counts", "erase(end()) is undefined"]
---

> [!story] The weather station that forgot too much
> A weather station records one temperature a day. Every day it reports the **range** of the last 3 days: the highest reading minus the lowest. The programmer keeps the last 3 readings in a `multiset`. When a new day arrives she adds the new reading, and she removes the reading from 3 days ago. The range is then the last element minus the first.
>
> She tests it on the readings 5, 5, 5, 7, 5, 5. The first range is 0, as expected. On day 4 the new reading is 7 and the old reading 5 goes out. The range should be 7 − 5 = 2. Her program prints 0.
>
> The bug is one word. She wrote `window.erase(5)`. In a multiset, `erase(5)` removes **every** 5, not one. The window held two other 5s that were supposed to stay, and they vanished. The window now held only the 7, and the range of a single value is 0.
>
> The fix is a different call: `window.erase(window.find(5))`. That removes one 5 and leaves the others.

A multiset is the right tool when numbers may repeat and you need the smallest, the largest or the neighbours of a changing collection. It has one famous trap, which this section is built around: the difference between erasing a **value** and erasing an **element**.

### The picture: a jar of marbles

> [!picture] A jar of marbles
> A jar holds marbles in different colours, with several of the same colour: red, red, red, blue. You can reach into the jar and take out **one marble** of a given colour. Or you can tip out **every marble of that colour**. Both are reasonable things to do, but they have different names, and if you say the wrong one, the jar ends up with the wrong contents. A marble you take out is a particular marble in your hand; "all the reds" is a whole group.
>
> | In the jar | In the multiset |
> |---|---|
> | the jar | `multiset<int>` |
> | a marble | one element (a copy of a value) |
> | take one red marble | `s.erase(s.find(x))`, erase by **iterator** |
> | tip out every red | `s.erase(x)`, erase by **value** |
> | "is there a red marble?" | `s.find(x) != s.end()` |
> | "how many reds?" | `s.count(x)`, which counts one by one |
> | the lightest and heaviest marble | `*s.begin()` and `*s.rbegin()` |

![A jar holding R R R B. One arrow, erase of find R, leads to R R B. A second arrow, erase of R, leads to B with every red gone.](img/jar.svg)

### The idea in plain words

A `set` stores each value at most once. A `multiset` stores as many copies as you insert, and keeps all of them in order, with equal values side by side. It has the same functions as a set: `insert`, `find`, `lower_bound`, `upper_bound`, `begin`, `end`. It differs in three ways.

1. `insert` **never refuses.** Insert 5 three times and the multiset holds three 5s.
2. `erase` **has two forms.** `s.erase(x)` takes a **value** and removes every element equal to x. It returns how many it removed. `s.erase(it)` takes an **iterator** and removes exactly that one element. It returns an iterator to the next element.
3. `find(x)` **returns one copy.** It returns an iterator to one element equal to x, or `end()` if there is none. For plain numbers it does not matter which copy, because they are all the same.

To take away one copy of x, find it and erase the iterator: `s.erase(s.find(x))`. If you are not sure x is there, check first, because `erase(s.end())` is undefined behaviour.

### A tiny example by hand

A program ran these calls on an empty multiset. Each row shows the real contents after the call.

{{trace: LNG-18/multiset.trace.md}}

Step 5 removes one 5, so two 5s stay. Step 6 is `erase(5)`: it removes both remaining 5s at once and reports "2 removed", leaving only the 7. The two calls look almost the same on the page, and they act very differently.

### The precise version

**Taking one copy or all of them.** The two forms, wrapped in functions you can reuse:

{{code: LNG-18/snippets.cpp region=ms-erase}}

`takeOne` returns `false` if there is no copy to take, so it also works as a check. `takeAll` returns the number of copies removed. The cost of `s.erase(x)` is O(log n + k), where k is the number of copies removed: finding the first copy takes log n steps, and then each removed element takes constant time.

**Counting copies.** `s.count(x)` also costs O(log n + k): it visits every copy. This is cheap for a few copies but slow if one value appears 10^5 times and you ask often. If you only need to know whether x is present, use `find`. If you need counts of many values, a `map<int,int>` that stores the count directly is faster. If the data is fixed, count with two bounds on a sorted vector.

{{code: LNG-18/snippets.cpp region=ms-count}}

Notice that the vector version subtracts the two bounds as positions in constant time, which is possible only because a vector's iterators can jump.

**The extremes.** The smallest element is `*s.begin()`, and the largest is `*s.rbegin()`. To remove one of them, erase the iterator:

{{code: LNG-18/snippets.cpp region=ms-ends}}

`popLargest` uses `prev(s.end())` because `end()` is one past the last element, so you must step back once to reach the last. `rbegin()` is also available for reading, but you cannot pass a reverse iterator to `erase` directly.

**A range of equal elements.** `s.equal_range(x)` returns the pair `(lower_bound(x), upper_bound(x))`. Every copy of x lies in `[first, second)`. You can erase only the first copy with `s.erase(s.lower_bound(x))` after checking it equals x, or count the copies with `distance(first, second)` (which is O(k), the same cost as `count`).

**What an iterator tells you.** After `erase(it)`, the iterator `it` is dead. Do not read it again. The call returns the next valid iterator, so a loop that erases while walking should use that return value. All other iterators into the multiset stay valid.

### Why it works

Inside, a multiset is the same balanced tree as a set, except that "equal" elements are allowed to live in the tree side by side. The tree orders by the comparison `<`, and equal elements land next to each other: a new copy of x is inserted after the existing copies.

`erase(x)` needs a function that finds the whole group of equal elements, because it must remove all of them. It finds the first copy with a `lower_bound` search (log n steps) and walks forward while the elements are equal, removing each one. That is the O(k) part.

`erase(it)` has nothing to find: the iterator already points at the node. It only has to unlink the node and rebalance the tree, which costs O(1) on average and O(log n) in the worst case.

**Check on the trace.** In step 5, `find(5)` points at some 5; `erase` of that iterator removes one element and the size goes from 4 to 3. In step 6, `erase(5)` finds both remaining 5s, removes them, and returns the number removed, 2. The size goes from 3 to 1. The multiset holds {7}, which is what the trace printed.

### What it costs

| Operation on a `multiset` of n elements | Time |
|---|---|
| `insert` | O(log n) |
| `find`, `lower_bound`, `upper_bound` | O(log n) |
| `erase(iterator)` | O(1) amortised, O(log n) worst |
| `erase(value)` with k copies | O(log n + k) |
| `count(value)` with k copies | O(log n + k) |
| `*begin()`, `*rbegin()` | O(1) |

Memory is the same as a set: about 40 bytes per element. For a sliding window that holds k elements at a time, the multiset stays at size k, so memory is O(k).

A `priority_queue` is about five times faster than a multiset when you need only the smallest or only the largest element, and you never remove from the middle: Laaksonen's experiment gave about 6 s for the priority queue against about 31 s for the multiset at 16 million operations [[book:GCP:82|(p. 68)]]. The multiset earns its higher cost when you need **both ends**, or the **neighbours** of a value, or to remove an element that is not at an end.

### Example problem E1: the range of every window

> **Problem.** You are given n numbers and a window length k. Take every window of k neighbouring numbers. For each window, compute (largest − smallest). Print the sum of all these differences over the n − k + 1 windows.
>
> Limits: n up to 2·10^5, k between 1 and n, values between −10^9 and 10^9.

**Plan.**
1. Keep the numbers of the current window in a multiset.
2. Slide the window one step: insert the new number, then remove the number that has left. Because the values may repeat, remove **one copy**: `erase(find(x))`.
3. Once the window has k numbers, add `*rbegin() − *begin()` to the total.
4. One difference can be as large as 10^9 − (−10^9) = 2·10^9, and the sum of up to 2·10^5 of them is about 4·10^14, which does not fit in an `int`. Add into a `long long`, and cast one operand before subtracting so that the subtraction is done in 64 bits too.

{{code: LNG-18/windowrange.teach.cpp region=solve}}

The erase line is the whole lesson: it takes the old value out with `erase(window.find(a[i - k]))`. With `erase(a[i - k])` the weather station's bug appears: on the input `3 2` followed by `5 5 5`, the third insert makes the window {5, 5, 5}, the erase empties it, and the next read is on an empty multiset.

Each step costs O(log k), so the whole run is O(n log k): about 2·10^5 × 17 = 3.4 million steps.

The program was checked against a brute-force program that scans each window directly, on 1,000 random small inputs and 8 hand-made inputs. The hand-made ones include k = 1, k = n, windows of identical numbers, a decreasing array, and values at plus and minus 10^9. The random inputs were weighted towards many duplicates, because duplicates are where the one-copy rule matters.

**Contest version.** A common variant keeps a `map<int,int>` from value to count instead of a multiset. Adding a value increments its count, and removing a value decrements it and deletes the key when it reaches 0. The smallest key is `begin()->first` and the largest is `rbegin()->first`. Counting is then O(1) per value, and erasing a "copy" cannot go wrong, because there are no copies: only a counter.

{{code: LNG-18/windowrange.contest.cpp region=snippet}}

This version passed the same 1,000 random and 8 edge inputs. Both versions run in O(n log k). The map version is slightly faster in practice when there are many duplicates, because it holds fewer nodes.

### Where the picture breaks

- **Marbles of one colour are identical.** Elements of a multiset are identical only if the ordering sees no difference. If you store a `pair<int,string>` ordered by the number only, two elements with the same number but different strings are different objects. Then `find(x)` may return either, and `erase(find(x))` may remove the wrong one. Make the order include everything that matters.
- **A jar has no order.** A multiset does. That is why the smallest and the largest are cheap to read.
- **You can see inside a jar.** You cannot change an element of a multiset in place: elements are `const`, because changing a value would break the order. To change a value, erase the old one and insert the new one.
- **Tipping out the reds is a physical act you can undo.** `erase(x)` is not undoable. Once a copy is gone, you must insert it again.

### Mistakes and misconceptions

> [!watch] Erasing by value when you meant one copy
> `s.erase(5)` removes every 5. The smallest case that shows it is a multiset {5, 5}: after `erase(5)` it is empty, and you wanted {5}. To remove one, write `s.erase(s.find(5))`.

> [!watch] Erasing find(x) when x is missing
> `s.find(x)` returns `end()` when x is absent, and `erase(end())` is undefined behaviour. Check `it != s.end()` first, or be sure from the logic that x is in the multiset (a value that you inserted a moment ago, say).

> [!watch] Using a set when copies matter
> A `set` ignores a second insert of the same value. If you slide a window over 5, 5, 5, a set holds one 5, and the first erase empties it. Use a multiset.

> [!watch] Calling count on a heavily repeated value
> `count(x)` walks every copy. With 10^5 copies and 10^5 calls that is 10^10 steps. Keep a `map<int,int>` of counts instead.

> [!watch] Using an iterator after erase
> After `s.erase(it)`, the iterator `it` is invalid. Use the iterator that `erase` returns, or take a new one with `find`.

> [!watch] Reading the extremes of an empty multiset
> `*s.begin()` on an empty multiset reads `end()`. Check `!s.empty()` first. In a sliding window this matters only at the start, so compute the range only once the window is full.

> [!watch] int overflow in the sum
> The range of one window can be 2·10^9, and the sum of many is bigger. Cast to `long long` before subtracting and add into a `long long`.

### Check yourself

**The last two tickets** A multiset holds ticket prices 5, 5 and 8. A buyer takes one ticket priced 5. Which erase call leaves a second buyer able to pay 5?

<details class="answer">
<summary>Show the reasoning</summary>

Calling `tickets.erase(5)` removes both copies. Find one iterator with `auto it = tickets.find(5)`, then use `if (it != tickets.end()) tickets.erase(it);`. The remaining values are 5 and 8. Try the same request three times. The third search should leave the 8 untouched.

</details>

**1. Predict the result.**
`multiset<int> m = {4, 4, 4, 9};` After `m.erase(4);`, what is `m.size()`? After the same start and `m.erase(m.find(4));`, what is `m.size()`?

<details class="answer">
<summary>Show answer</summary>

1 for the first call (all three 4s are removed, only the 9 stays). 3 for the second (one 4 is removed, leaving two 4s and the 9).

</details>

**2. Find the bug.**
A student keeps the numbers of a sliding window in a multiset and writes `w.erase(a[i - k]);` to remove the number that left. On input `n = 4, k = 2, a = 3 3 3 3` the answer should be 0. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

At i = 2 the window holds {3, 3, 3} after the insert, and `erase(3)` removes **all three**, including the one inserted a moment ago. The window is now empty, and the next read of `*begin()` or `*rbegin()` is on an empty multiset, which is undefined behaviour. Fix: `w.erase(w.find(a[i - k]));`.

</details>

**3. Choose the call.**
You want to know whether the multiset contains the value 8 at all. Which is better, `count(8) > 0` or `find(8) != end()`, and why?

<details class="answer">
<summary>Show answer</summary>

`find(8) != end()`. It stops at the first copy and costs O(log n). `count(8)` visits every copy and costs O(log n + k).

</details>

**4. Complexity.**
A window of k = 10^5 numbers slides over n = 2·10^5 numbers, all equal to 7. How many elements does `erase(7)` remove at the first slide, and what would `erase(find(7))` remove?

<details class="answer">
<summary>Show answer</summary>

`erase(7)` removes all 10^5 copies in a single call, which is also a bug (the window is now empty). `erase(find(7))` removes exactly one.

</details>

**5. Rewrite.**
Replace the multiset in the window program by a `map<int,int>`. Which line removes the value that leaves the window, and when is the key erased?

<details class="answer">
<summary>Show answer</summary>

`if (--cnt[a[i - k]] == 0) cnt.erase(a[i - k]);`. The count is reduced by one, and the key is erased only when the count reaches 0, so the smallest and largest keys are always values that are really in the window.

</details>

**6. Design.**
You need the median of a sliding window. Why is `multiset` alone not enough, and what small addition would do?

<details class="answer">
<summary>Show answer</summary>

A multiset gives the extremes in O(1) but not the k/2-th element: walking there with `next(begin, k/2)` costs O(k). Keep an extra iterator that always points at the median and move it by one step on each insert and erase, or use the order-statistics tree of [[LNG-18.08]].

</details>

### Variants and extensions

- **Descending multiset.** `multiset<int, greater<int>>` keeps the largest first, so `begin()` is the maximum.
- **Remove the k smallest.** Loop `k` times with `s.erase(s.begin())`. Each is O(1) amortised.
- **Two multisets.** One holds the smaller half and one the larger half. This keeps a median in O(log n) per update.
- **A monotonic deque.** The sliding window minimum and maximum have an O(n) method with a deque. It is taught later, and the multiset version is the one to write first because it is hard to get wrong.

### What to practise next

- **Drill 1:** insert 5 three times into a multiset and write what each of `erase(5)`, `erase(find(5))` and `erase(lower_bound(5))` leaves behind.
- **Drill 2:** write `windowrange` without looking, then test it on `3 2 / 5 5 5`.
- **Drill 3:** change the window program to print the **median** range, using only the multiset, and count how many steps the median costs.

### Quick recap

- A multiset keeps duplicates in sorted order. `insert` always adds a copy.
- `erase(x)` removes **all** copies of x and returns how many. `erase(it)` removes exactly one element.
- To take one copy: `s.erase(s.find(x))`, after making sure x is there.
- `count(x)` is O(log n + copies). Use `find` to test presence, or a `map<int,int>` for counts.
- The smallest is `*begin()`, the largest is `*rbegin()`. Never read them on an empty multiset.
- A map of counts is a strong alternative when you do not need to treat copies as separate objects.
