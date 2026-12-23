---
id: SRC-03.02
title: lower_bound and upper_bound
level: L2
hard: false
prereqs: [SRC-03.01, LNG-10.07]
cues: ["how many values are at most x", "count values in [L, R]", "first element not less than x", "where would x be inserted", "first and last occurrence", "nearest value to x", "prefix sums and lower_bound"]
---
> [!story]
> A teacher keeps the exam scores of a class in a sorted list: 41 55 55 55 62 78 90. A student asks "did anyone score 55?". Binary search from [[SRC-03.01]] says yes, at index 2. But the teacher wants more than that:
> - How many students scored exactly 55?
> - How many scored below 60? How many scored 60 or more?
> - How many scored between 50 and 80?
> - What is the score closest to 70?
>
> None of these questions is "find this value". Each one asks **where** something would go in the sorted list: where the 55s start, where they end, where 60 would be inserted. Two library functions answer all of them, each in O(log n): `lower_bound` and `upper_bound`.

### The picture: joining a line ordered by height

> [!picture] A newcomer joining a line ordered by height
> People stand in a line from shortest to tallest. A newcomer of height x wants to join without breaking the order. There are two natural places to stand. **In front of everyone of the same height**: that is the first spot where the person is at least as tall as the newcomer. **Behind everyone of the same height**: that is the first spot where the person is strictly taller. The people of exactly height x stand between those two spots, so the gap between them is how many there are. If nobody has height x, the two spots are the same. If everyone is shorter, the newcomer goes to the very end of the line.
>
> | In the line | In C++ |
> |---|---|
> | The line, shortest to tallest | A sorted vector `a` |
> | The newcomer's height | The value `x` |
> | "In front of everyone my height": first person at least as tall | `lower_bound(a.begin(), a.end(), x)`: first element ≥ x |
> | "Behind everyone my height": first person taller | `upper_bound(a.begin(), a.end(), x)`: first element > x |
> | Number of people exactly my height | `upper − lower` |
> | Number of people shorter than me | `lower` (as an index) |
> | Everyone is shorter: go to the very end | The result is `a.end()`, index n |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

`lower_bound(x)` finds the first position whose element is at least x. `upper_bound(x)` finds the first position whose element is greater than x. Everything before `lower_bound` is smaller than x, everything from `upper_bound` on is greater, and the copies of x sit between them. Most "how many" and "where" questions on a sorted list become one or two of these calls and a subtraction.

### A tiny example by hand

Take a = {1, 3, 3, 3, 5, 8}, with n = 6 and indices 0 to 5. This table was printed by a program that calls both functions:

{{trace: SRC-03/bounds.trace.md}}

Read the row for x = 3. The first element ≥ 3 is the 3 at index 1, and the first element > 3 is the 5 at index 4. The 3s fill indices 1, 2 and 3, and 4 − 1 = 3 copies. For x = 4, which is missing, both answers are index 4: the place between the last 3 and the 5 where a 4 would go. For x = 9, bigger than everything, both answers are 6, which is n: "none of the elements qualifies".

> [!pause] Quick check
> Using only the table, how many elements of a are smaller than 4? How many are at most 3?
>
> <details class="answer">
> <summary>Answer</summary>
>
> lower_bound(4) = 4, so 4 elements are smaller than 4: the 1 and the three 3s. upper_bound(3) = 4, so 4 elements are at most 3. The index returned is always a count of the elements before it.
>
> </details>

![The bounds for 3 stand at index 1 and index 4 and enclose the three copies](img/bounds.svg)

### The precise version

**What the functions return.** Both take a range given by two iterators, a value, and optionally a comparison rule. They return an **iterator** ([[LNG-10.07]]). Subtracting `a.begin()` turns it into an index:

```text
int lower = lower_bound(a.begin(), a.end(), x) - a.begin();   // first index with a[i] >= x, or n
int upper = upper_bound(a.begin(), a.end(), x) - a.begin();   // first index with a[i] >  x, or n
```

On a plain array, pointers play the part of iterators, so Laaksonen writes `lower_bound(array, array+n, x) - array` [[book:CPH:43|(p. 33 printed)]].

**Two more functions.**
- `equal_range(a.begin(), a.end(), x)` returns both iterators at once, as a pair: `.first` is lower and `.second` is upper.
- `binary_search(a.begin(), a.end(), x)` returns only `true` or `false`. It cannot tell you **where** x is. *Elements of Programming Interviews* points out exactly this difference [[book:EPI:45|(p. 41 printed)]].

**The questions they answer.** With lower = lower_bound(x) and upper = upper_bound(x) as indices:

| Question | Answer | Cost |
|---|---|---|
| Is x present? | `lower < n && a[lower] == x` | O(log n) |
| How many copies of x? | `upper − lower` | O(log n) |
| First copy of x | `lower`, if x is present | O(log n) |
| Last copy of x | `upper − 1`, if x is present | O(log n) |
| How many elements are < x? | `lower` | O(log n) |
| How many are ≤ x? | `upper` | O(log n) |
| How many are > x? | `n − upper` | O(log n) |
| How many are in [L, R]? | `upper_bound(R) − lower_bound(L)` | O(log n) |
| Last element < x | index `lower − 1`, if lower > 0 | O(log n) |
| Last element ≤ x | index `upper − 1`, if upper > 0 | O(log n) |
| Closest element to x | `a[lower]` or `a[lower − 1]`, whichever is closer | O(log n) |

*Elements of Programming Interviews* asks for "the interval enclosing k", the first and last occurrence, with [−1, −1] when k is missing [[book:EPI:47|(p. 43 printed)]]. In this table it is `[lower, upper − 1]` when lower < upper, and [−1, −1] otherwise.

**What the range needs.** For `lower_bound(x)` to be correct, the range must be split by x into two parts: first all the elements smaller than x, then all the others. A sorted range is split this way for every x, which is why "the range must be sorted" is the usual rule.

### Why it works

**There is exactly one boundary.** Walk along a sorted array and ask, at each index, "is a[i] ≥ x?". The answers start as "no", and once one answer is "yes", every later answer is "yes": a later element is at least as big. So the answers look like this:

```text
a[i] >= 4 ?    1:no  3:no  3:no  3:no  5:yes  8:yes
```

`lower_bound(4)` is the index of the first "yes". There is only one such boundary, and binary search finds it by looking at the middle and keeping the half that still contains it. [[SRC-03.03]] turns this into a template you can write yourself. `upper_bound` is the same search with the question "is a[i] > x?".

**Why upper − lower counts the copies.** The indices 0 to lower − 1 hold exactly the elements smaller than x. The indices 0 to upper − 1 hold exactly the elements at most x. Take the second group away from the first, and what is left is the indices lower to upper − 1, which hold exactly the elements equal to x. There are upper − lower of them.

**Why not find one copy and walk?** Skiena discusses the obvious alternative: find any copy with an ordinary binary search, then step left and right to the edges of the block [[book:ADM:165|(p. 149 printed)]]. That costs O(log n + s), where s is the number of copies. If every element equals x, s = n and the "fast" count is a linear scan. Two boundary searches cost O(log n) whatever s is. Skiena also describes searching for k − ε and k + ε, values just below and just above k. For integers, lower_bound(k) and upper_bound(k) are exactly those two searches.

### The comparison rule must match the sort

Both functions accept a comparison rule as a last argument. It must be **the same rule the range is sorted by**. A vector sorted in decreasing order needs `greater`:

```text
vector<int> d = {9, 7, 7, 4, 1};                                 // sorted with greater<int>()
lower_bound(d.begin(), d.end(), 7, greater<int>()) - d.begin()   // 1: first element <= 7
upper_bound(d.begin(), d.end(), 7, greater<int>()) - d.begin()   // 3: first element <  7
lower_bound(d.begin(), d.end(), 7) - d.begin()                   // 0: wrong, no rule given
```

These three results come from a real run. Without the rule, the search assumes increasing order and returns index 0, which holds a 9.

The rule must also be consistent: if it says a comes before b and b before c, it must say a comes before c. *Elements of Programming Interviews* warns that an inconsistent rule can make a lookup fail even when the item is present [[book:EPI:45|(p. 41 printed)]].

**The checking build notices an unsorted range.** Calling `lower_bound` on the unsorted {3, 1, 2} in an `-O2` build gives a wrong answer silently: `binary_search` reported that 3 is absent. With `-D_GLIBCXX_DEBUG` ([[LNG-10.06]]), the call stopped with:

```output
Error: elements in iterator range [first, last) are not partitioned by the
value __val.
```

"Not partitioned by the value" is the precise version of "not sorted": the smaller elements do not all come first.

### What it costs

| Operation | Time | Notes |
|---|---|---|
| `lower_bound`, `upper_bound`, `equal_range` on a vector or array | O(log n) | At most about log₂ n + 1 comparisons |
| `binary_search` | O(log n) | Answers only yes or no |
| Sorting first | O(n log n) | Once |
| Inserting x at its `lower_bound` in a vector | O(n) | The later elements shift ([[LNG-10.07]]) |
| `std::lower_bound` on a `set` | O(n) moves | Use the member `s.lower_bound(x)` instead: O(log n) |

The last row is a classic trap. A `set` cannot jump to its middle in one step, so the general `std::lower_bound` makes few comparisons but walks through the elements one by one. The set's own member function uses the tree inside the set. Sets come in the STL toolbox article (LNG-17).

### The code

**Teaching version.** For each query x, the program prints lower, upper, the count, whether x is present, the last index with a value ≤ x, and the element closest to x.

{{code: SRC-03/bounds.teach.cpp region=positions}}

- `lowIt - a.begin()` converts an iterator to an index. When there is no element ≥ x, `lowIt` equals `a.end()`, and the index is n.
- `has` checks `lower < n` **before** reading `a[lower]`. When x is bigger than everything, `a[lower]` would read past the end.
- `last = upper - 1` is −1 when every element is bigger than x. That is a natural "none".

The closest element needs both neighbours of the insertion point:

{{code: SRC-03/bounds.teach.cpp region=nearest}}

The closest element to x is either the first element ≥ x or the last element < x, which sits just before it. Each of those is missing at one end of the array, so the code handles lower = n and lower = 0 separately. On a tie, the code picks the smaller value. A problem statement must say which one it wants.

The program was checked against a version that answers every question by scanning the whole array. It ran on 1,000 random inputs full of repeats, some with no elements, and on 4 hand-made ones.

### A bigger example: which chapter is page p in?

**The task.** A book has n chapters, with given lengths in pages. Pages are numbered from 1 straight through the book. Answer q questions: which chapter contains page p? Both n and q are up to 2·10^5, and each chapter has up to 10^9 pages.

**Step 1: turn lengths into a sorted list.** Keep a running total of the lengths. The running total after chapter i is the number of its last page:

{{code: SRC-03/chapters.teach.cpp region=ends}}

For lengths 12, 30, 8 and 25, the last pages are 12, 42, 50 and 75. A running total of positive numbers increases, so this list is sorted without calling `sort`. The total can reach 2·10^5 × 10^9 = 2·10^14, which needs `long long`.

**Step 2: one search per question.** Page p is in the first chapter whose last page is at least p:

{{code: SRC-03/chapters.teach.cpp region=find}}

With the last pages 12, 42, 50 and 75, the program answered pages 1, 12, 13, 42, 43, 50 and 75 with chapters 1, 1, 2, 2, 3, 3 and 4.

**Who owns page 12?** Chapter 1 ends on page 12. We need the first chapter whose final page is **at least** the requested page. For 12, `lower_bound` stops at 12 and gives chapter 1. Using `upper_bound` skips that equal entry and reaches 42, giving chapter 2 a page too early. Try page 13 and both searches agree. Only a chapter boundary exposes the mistake.

This idea, running totals followed by a search, solves a whole family of problems: "which box holds item k", "which time slot contains minute t", "which interval contains a point". The program was checked against a version that walks through the chapters one by one, on 1,000 random books with up to 10^9 pages per chapter and 3 hand-made ones.

### A second example: pairs within a budget

**The task.** A shop has n items, with prices up to 10^9. You have a gift card worth S and want to buy exactly two different items. How many pairs of items cost at most S together? Here n is up to 2·10^5.

**The slow way.** Try every pair with two nested loops. There are n(n − 1)/2 pairs. For n = 2·10^5 that is 19,999,900,000 pairs, about 2·10^10. At about 10^8 simple steps per second, that is around 200 seconds.

**The key observation.** Fix one item, with price p. Its partner must cost at most S − p. "How many prices are at most some value?" is a question from the table above: it is `upper_bound`. So after one sort, each item needs one search.

**Counting each pair once.** If every item searched the whole array, the pair 3 + 5 would be counted twice, once from each side, and an item could pair with itself. So item i searches only the items after it, from index i + 1 to the end. Each pair is then counted exactly once, from its earlier member.

{{code: SRC-03/pairs.teach.cpp region=count}}

- `upper_bound(first, price.end(), room)` searches only part of the vector. Two iterators can mark any range, as long as that range is sorted, and every piece of a sorted vector is sorted.
- `stop - first` counts the elements from `first` up to, but not including, `stop`: the partners that fit.
- When i = n − 1, `first` equals `price.end()`. The range is empty, the search returns `first` itself, and the count is 0. No special case is needed.
- When price[i] is bigger than S, `room` is negative. No price is that small, the search returns `first`, and the count is again 0.

**A tiny example.** Prices 7 3 12 5 9 and a budget of 15. This table was printed by a copy of the program that logs every round:

{{trace: SRC-03/pairs.trace.md}}

The six pairs are 3 + 5, 3 + 7, 3 + 9, 3 + 12, 5 + 7 and 5 + 9. Watch the "room" column fall as the prices rise: a dearer item leaves less money for its partner. From index 2 on, nothing fits.

**What it costs.** Sorting and then doing `n` binary searches takes `O(n log n)` time in total. At `n = 200,000`, `n log₂ n` is about 3.5 million. If every pair qualifies, the count is `200,000 · 199,999 / 2 = 19,999,900,000`, so store `pairs` in `long long`.

The program was checked against the two-loop version on 1,000 random inputs and 6 hand-made ones, including no items, one item, all prices equal, and three prices of 10^9 with a budget of 2·10^9.

**Easy to change.** Suppose you must also spend at least L, with L ≤ S. The partner must now cost between L − p and S − p, and the [L, R] row of the table gives `upper_bound(S − p) − lower_bound(L − p)` on the same range. A method with two pointers solves the original task in O(n) after the sort; it appears in the two-pointers article (SRC-02). The search version is worth knowing because changes like this one are a one-line edit.

### Where the picture breaks

- **In the line, the newcomer actually joins.** `lower_bound` only finds the spot. Putting x there in a vector is a separate `insert`, and it costs O(n) because everyone behind must shift.
- **People of the same height look different.** The search treats equal values as identical. If you need to tell copies apart, for example equal scores with different names, store pairs and search for a pair.
- **You can see the whole line at once.** The function cannot. It looks at about log₂ n people and works out the spot from those looks alone.

### Mistakes and misconceptions

> [!watch] Reading the element at lower_bound without checking
> When every element is smaller than x, `lower_bound` returns `a.end()`. Reading `*lowIt` or `a[lower]` then reads past the end. Smallest breaking case: a = {1, 2}, x = 5. Check `lower < n` first, as the presence test does.

> [!watch] Using upper_bound where lower_bound is needed, or the reverse
> The two differ exactly when x is present. Smallest breaking case: the chapter example with p = 12, where `upper_bound` answers chapter 2 instead of 1. Ask which question you mean, "≥ x" or "> x", and test the case where x is present.

> [!watch] Searching with one order, sorted with another
> A vector sorted in decreasing order, searched without `greater`, gives nonsense. Smallest breaking case: {9, 7, 7, 4, 1} with x = 7 returned index 0. Pass the same comparison rule to `sort` and to the search.

> [!watch] Forgetting that the result is an iterator
> `int i = lower_bound(a.begin(), a.end(), x);` does not compile, because the result is an iterator, not an int. Subtract `a.begin()`, or use the iterator directly.

> [!watch] Calling std::lower_bound on a set
> It gives the right answer, slowly. Smallest breaking case: 2·10^5 queries on a set of 2·10^5 elements: up to about 4·10^10 steps. Use `s.lower_bound(x)`.

> [!watch] "lower_bound finds x"
> It finds the first element **not less than** x, which may be bigger than x. Smallest breaking case: a = {1, 3, 3, 3, 5, 8}, x = 4: the result points at 5. If you need x itself, check `a[lower] == x`.

> [!watch] Counting [L, R] with the wrong pair
> `upper_bound(R) − lower_bound(L)` counts L ≤ a[i] ≤ R. Using `lower_bound(R) − lower_bound(L)` drops the elements equal to R. Smallest breaking case: a = {5}, L = R = 5: the wrong formula gives 0.

### Check yourself

**An empty block between two equal blocks** Use zero-based positions in [2, 2, 5, 5]. Where do lower_bound and upper_bound stop for 3? What about 5?

<details class="answer">
<summary>Show the reasoning</summary>

Both stop at position 2 for 3, giving an empty range of length zero. For 5 they stop at 2 and 4, giving two matches. Position 4 is a valid boundary past the array. You may subtract it from another boundary in the same array, but you cannot read an element there.

</details>

**1. Predict the output.**
a = {2, 4, 4, 4, 7, 9}. Print `lower_bound(4)` and `upper_bound(4)` as indices, then the same for 5.

<details class="answer">
<summary>Answer</summary>

For 4: 1 and 4, so there are 3 copies. For 5: both are 4, the index of 7, so there are no 5s.

</details>

**2. Compute by hand.**
Using a = {2, 4, 4, 4, 7, 9}, how many elements lie in [3, 8]?

<details class="answer">
<summary>Answer</summary>

upper_bound(8) = 5, the index of 9, and lower_bound(3) = 1, the index of the first 4. So 5 − 1 = 4 elements: 4, 4, 4 and 7.

</details>

**3. Find the bug.**
`int last = lower_bound(a.begin(), a.end(), x) - a.begin() - 1;` is meant to be the index of the last element ≤ x.

<details class="answer">
<summary>Answer</summary>

That is the last element **< x**. If x is present, it skips all the copies of x. The last element ≤ x is at `upper_bound(x) − 1`.

</details>

**4. True or false, with a reason.**
For every sorted array and every x, lower_bound(x) ≤ upper_bound(x).

<details class="answer">
<summary>Answer</summary>

True. Every element > x is also ≥ x. So the first element > x comes no earlier than the first element ≥ x.

</details>

**5. What changes if …**
in the chapter problem, pages were numbered from 0 instead of from 1?

<details class="answer">
<summary>Answer</summary>

Chapter 1 would hold pages 0 to 11, so its last page is 11 and the first page of chapter 2 is 12. The running totals are now the first pages of the **next** chapters: 12, 42, 50, 75. Page p is in the first chapter whose total is **greater than** p, which is `upper_bound(p)`. Changing where numbering starts changes ≥ into >.

</details>

**6. Explain it back.**
In three sentences, explain why upper_bound(x) − lower_bound(x) is the number of copies of x.

<details class="answer">
<summary>Answer</summary>

In a sorted array, the elements smaller than x come first, then the copies of x, then the bigger elements. lower_bound(x) is the number of elements smaller than x, and upper_bound(x) is the number of elements at most x. Their difference counts the elements that are at most x but not smaller, which are exactly the copies of x.

</details>

### Variants and next steps

- **Searching pairs.** To find the first student with a given score in a sorted vector of (score, name) pairs, search for the pair (score, ""). The empty name sorts before every other name.
- **Other languages.** The same two searches exist elsewhere: Python's `bisect_left` and `bisect_right`, and Java's `Collections.binarySearch`, which Halim's book lists next to the C++ functions [[book:CP4-1:178|(p. 148 printed)]].
- **When a full sort is not needed.** *Elements of Programming Interviews* adds a tip: if the work after sorting is cheap, a full sort may be more than you need. Functions such as `nth_element`, in the STL toolbox article (LNG-17), find one position without sorting everything.
- **Write it yourself.** [[SRC-03.03]] builds `lower_bound` and `upper_bound` from one template, so that you can search for "the first yes" in any situation, not only in arrays.
