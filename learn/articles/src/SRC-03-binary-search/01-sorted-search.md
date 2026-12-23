---
id: SRC-03.01
title: Binary search in a sorted array
level: L2
hard: false
prereqs: [LNG-10]
cues: ["is x in the sorted array?", "many queries on a fixed list", "n up to 2·10^5 and q up to 2·10^5", "find a value fast", "sorted input", "O(log n) per query"]
---
> [!story]
> A friend thinks of a whole number from 1 to 100. You may ask questions of one kind: "Is it bigger than x?" The answer is always a plain yes or no.
>
> You could ask "bigger than 1?", then "bigger than 2?", then "bigger than 3?", and so on. If the number is 100, that takes 99 questions.
>
> Or you could ask "bigger than 50?" first. Whatever the answer, fifty numbers are gone after one question. Then you ask about the middle of what is left, and again, and again. Played this way, the game never needs more than 7 questions, because each question halves what is left and 2⁷ = 128 is more than 100.
>
> That second strategy is **binary search**. It is one of the most useful ideas in all of programming, and one of the easiest to get subtly wrong. This section builds it carefully, proves that it works, and counts exactly how fast it is.

### The picture: a paper dictionary

> [!picture] Looking up a word in a paper dictionary
> To find the word "otter", you do not start reading at "aardvark". You open the book near the middle and see "lemon". Because the words are in alphabetical order, and "otter" comes after "lemon", the whole left half of the book cannot contain it. You let go of that half, keep the right half between your fingers, and open it in the middle again. Each opening throws away half of the pages that are left. Very soon you are down to one page.
>
> | In the dictionary | In binary search |
> |---|---|
> | The pages, in alphabetical order | The sorted array `a` |
> | The word you want | The target value |
> | The pages still held between your fingers | The range `a[lo..hi]` still in play |
> | Opening the held pages in the middle | Looking at `a[mid]` |
> | "Otter comes after lemon, let go of the left part" | `lo = mid + 1` |
> | "Otter comes before the word here, let go of the right part" | `hi = mid - 1` |
> | The word is on this page | `a[mid] == target` |
> | Your fingers close on nothing | `lo > hi`: the target is not there |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

If a list is sorted, one look at the middle element tells you which half the target must be in. Throw the other half away and repeat on the half that is left. Every look halves the list, so even a list of a million elements needs at most 20 looks. If the part that is left becomes empty, the target is not in the list.

### A tiny example by hand

Take these ten numbers, sorted, with indices 0 to 9:

```text
index:  0  1  2   3   4   5   6   7   8   9
a:      2  5  8  12  16  23  38  56  72  91
```

At the start, the whole array is in play: lo = 0 and hi = 9. Each round looks at the middle index, `mid = lo + (hi − lo) / 2`, where `/` rounds down for these non-negative numbers. The two tables below were printed by a program that runs the search and logs every round:

{{trace: SRC-03/search.trace.md}}

Read the first table slowly. In round 1 the middle is index 4, holding 16. Since 16 < 23 and the array is sorted, every element at index 4 or before is at most 16, so none of them can be 23. The search keeps only indices 5 to 9. In round 2 the middle is index 7, holding 56, which is too big, so indices 7 to 9 go. Round 3 finds 23 at index 5.

The second table searches for 40, which is not in the array. The range keeps shrinking until lo = 7 and hi = 6. Then the range is empty, so there is nowhere left for 40 to be. Four looks were enough to prove that 40 is missing, without reading the other six numbers.

> [!pause] Quick check
> In round 2 of the search for 23, why is it safe to set hi = 6 rather than hi = 7?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Round 2 has already looked at a[7] = 56, and 56 is not 23. Everything to the right of index 7 is even bigger, because the array is sorted. So index 7 and everything after it can be thrown away, which leaves indices up to 6.
>
> </details>

![Three rounds of a search for 23: sixteen is too small, fifty-six is too big, then 23 is found](img/halving.svg)

### The precise version

**The task.** You are given an array a[0..n−1] of n ≥ 0 numbers, sorted in increasing order, and a target value t. Return an index p with a[p] = t, or −1 if t is not in the array. Bentley states the task this precisely in *Programming Pearls* before writing a line of code [[book:PEARLS:47|(p. 34 printed)]]. Being exact about the input and the output is the first defence against bugs.

**What the search keeps track of.** Two indices, lo and hi. The part still in play is a[lo..hi], with **both ends included**. This book writes ranges this way, as the notation page explains.

**The promise.** At the start of every round this statement is true:

> If t is anywhere in the array, then it is in a[lo..hi].

Bentley calls it "mustbe(lo, hi)". A statement that stays true round after round is called a **loop invariant**. The whole algorithm is built around keeping it true:
1. **Start.** Set lo = 0 and hi = n − 1. The range is the whole array, so the promise holds.
2. **Empty range.** If lo > hi, the range holds nothing. By the promise, t is nowhere. Return −1.
3. **Look at the middle.** Set mid = lo + (hi − lo) / 2. It always lands between the two ends: lo ≤ mid ≤ hi.
4. **Three cases.**
   - a[mid] = t: return mid.
   - a[mid] < t: every element from a[lo] to a[mid] is at most a[mid], so it is smaller than t. If t is anywhere, it is in a[mid+1..hi]. Set lo = mid + 1.
   - a[mid] > t: by the mirror argument, t can only be in a[lo..mid−1]. Set hi = mid − 1.
5. Go back to step 2.

**What the search needs from the data.**
- **The array must be sorted** by the same order the comparisons use. On an unsorted array the conclusion "everything to the left is smaller" is false, and the search can miss an element that is there.
- **Reaching any index must take one step.** A vector or an array gives that ([[LNG-10.01]]). A linked list does not, because reaching the middle means walking past half of it.

**Linear search, for comparison.** Without sorting, the only safe method is to look at every element: the library function `find` does exactly that. Laaksonen's handbook points out that on unsorted data this O(n) scan is the best possible [[book:CPH:41|(p. 31 printed)]]. An element you have not looked at could be the target, and nothing about the other elements tells you where it is.

### Why it works

The promise gives a proof in three parts. This is the method Bentley uses on the same loop [[book:PEARLS:50|(p. 37 printed)]], and it works for any loop:
1. **It holds at the start.** With lo = 0 and hi = n − 1, the range is the whole array, and t, if present, is in the array.
2. **Each round keeps it.** If a[mid] < t, then a[lo..mid] are all smaller than t, so moving lo to mid + 1 throws away only elements that cannot be t. The case a[mid] > t is the mirror image.
3. **At the end it gives the answer.** The loop stops in one of two ways. Either a[mid] = t, and mid is a correct answer. Or the range is empty, and the promise says t is in an empty range, so t is not in the array.

**The loop always stops.** Each round either returns or removes at least the element a[mid] from the range, because the new range is a[mid+1..hi] or a[lo..mid−1]. A range of n elements can lose an element only n times. So the loop runs at most n rounds, and in fact far fewer. Bentley reports that missing this argument, and writing a loop that never stops, was the most common error among the professional programmers in his classes.

**The contract.** The proof assumed one thing: the array is sorted. That assumption is the function's **precondition**. What it guarantees, "returns an index of t, or −1 if t is absent", is its **postcondition**. Bentley calls this style programming by contract [[book:PEARLS:53|(p. 40 printed)]]. If a caller breaks the precondition by passing an unsorted array, the function owes nothing: the answer may be wrong. That is why the teaching code below writes the needs of the function in its comment, and checks the promise lo ≤ mid ≤ hi with `assert`.

### How many looks

Every look that does not find t keeps at most half of the range. Here is the exact count. A range of size s shrinks to at most ⌊s/2⌋, because the middle element is removed and the bigger side has at most ⌊s/2⌋ elements. Starting from n, after k looks at most ⌊n/2ᵏ⌋ elements are left. That reaches 0 after ⌊log₂ n⌋ + 1 looks. Here log₂ n answers the question "how many times do I double 1 to reach n?", so log₂ 1024 = 10.

This program measured the worst case directly. For each size n, it searched for every element of an array and every gap between elements, and recorded the most looks any search needed:

{{trace: SRC-03/looks.trace.md}}

The measured worst case matches ⌊log₂ n⌋ + 1 on every row. The numbers are worth remembering:

| Elements | Looks at most |
|---:|---:|
| 1,000 | 10 |
| 1,000,000 | 20 |
| 1,000,000,000 | 30 |

Skiena makes the same point with the game "twenty questions": a dictionary has between 50,000 and 200,000 words, so twenty yes-or-no questions are enough to find any word in it [[book:ADM:164|(p. 148 printed)]].

### What it costs

| Operation | Time | Notes |
|---|---|---|
| One binary search | O(log n) | At most ⌊log₂ n⌋ + 1 looks |
| One linear search | O(n) | Needed when the data is not sorted |
| Sorting first | O(n log n) | Once, before all the searches |
| q searches, with a sort first | O(n log n + q log n) | The usual contest situation |
| q searches, linear | O(n · q) | Too slow when n and q are both large |
| Memory | O(1) extra | Only lo, hi and mid |

Sorting costs more than one linear search. So for **one** search in unsorted data, scanning is better. Binary search pays off when the same data is searched many times, or when the input already comes sorted.

### The code

**Teaching version.** The function returns an index of the target, or −1.

{{code: SRC-03/search.teach.cpp region=search}}

- `hi = (int)a.size() - 1` makes the range a[0..n−1]. The `(int)` matters: for an empty vector, `a.size() - 1` without it wraps around to a huge unsigned number ([[LNG-10.06]]). With it, hi = −1, so the loop does not run and the function returns −1. That is the right answer for an empty array.
- `while (lo <= hi)` runs while the range holds at least one element. With both ends included, the range a[lo..hi] holds hi − lo + 1 elements, which is positive exactly when lo ≤ hi.
- `mid = lo + (hi - lo) / 2` is the middle. It is written this way, not as `(lo + hi) / 2`, for a reason explained under "Mistakes and misconceptions".
- Each branch either returns or moves one end **past** mid. That is what makes the loop finish.

**Contest version.** The same loop, written inline:

{{code: SRC-03/search.contest.cpp region=snippet}}

Both versions were checked on 1,000 random inputs and 4 hand-made ones against a program that looks at every element. The tests included empty arrays, one element, targets below the first and above the last element, and values near ±4·10^18.

### A bigger example: registered badges

**The task.** A conference has n registered badge numbers, given in no particular order. At the door, q badges are scanned. For each scan, print "yes" if it is registered and "no" otherwise. Both n and q are up to 2·10^5, and badge numbers go up to 10^18.

**The slow way.** Compare each scan with every registered badge:

{{code: SRC-03/badges.slow.cpp region=slow}}

That is up to n · q = 4·10^10 comparisons. At the planning figure of about 10^8 simple steps per second, that is around 400 seconds. Far too slow.

**The fast way.** Sort the badges once, then binary search for each scan:

{{code: SRC-03/badges.teach.cpp region=fast}}

At `n = q = 200,000`, `n log₂ n` is about 3.5 million, and the searches inspect at most `q × 18 = 3.6` million positions. These counts explain the advantage over scanning. Elapsed time also depends on the machine, the comparisons and input costs.

**Measured.** On this machine, with n = q = 100,000 and no scanned badge registered (the worst case for the slow way), the slow program took about 3.1 seconds. The fast one took about 0.2 seconds, and most of that was reading the input. With 2·10^5 of each, the slow way would take about four times longer, around 12 seconds.

The fast program was checked against the slow one on 1,000 random inputs and 3 hand-made ones, including an empty list, repeated badges and the badge 10^18.

### Where the picture breaks

- **A person does not open a dictionary exactly in the middle.** Looking for "otter", you open near the "o" words, because you know roughly where they are. That method, which guesses the position from the value, is called interpolation search. It can be faster on evenly spread data, but on unevenly spread data it can be much slower. Binary search always looks exactly in the middle, and that is what guarantees at most 20 probes for a sorted list of up to one million elements, regardless of how the values are distributed.
- **A dictionary page holds many words.** In the array, one look reads one element.
- **A dictionary does not change.** If elements are inserted into an array, the array must stay sorted for the next search to work. Keeping a collection sorted while inserting needs other structures, which come later.

### Mistakes and misconceptions

> [!watch] Searching an unsorted array
> Binary search on unsorted data does not fail loudly: it silently answers "not found" for elements that are there. Smallest breaking case: a = {3, 1, 2}. Target 1 is found by luck, because it sits in the middle. Target 3 gives mid = 1 and a[1] = 1 < 3, so the search moves right and never sees the 3 at index 0. Sort first, or make sure the input is promised to be sorted.

> [!watch] Computing mid as (lo + hi) / 2
> If lo and hi are `int` values and lo + hi passes 2,147,483,647, the sum overflows. That is undefined behaviour. With lo = 1,500,000,000 and hi = 2,000,000,000, a normal `-O2` build printed mid = −397,483,648, a negative index. The checking build stopped with "Illegal instruction". Smallest breaking case: any search whose bounds are large `int` values, which happens when you search over numbers rather than array indices. Write `lo + (hi - lo) / 2`. Several of the books write `(a+b)/2` or `(l+u)/2`, because their indices are small, but the safe form costs nothing. Sannemo notes that Java's own library binary search carried this bug for years [[book:PAPS:197|(p. 185 printed)]].

> [!watch] Writing while (lo < hi) with both ends included
> With the range a[lo..hi] including both ends, a one-element range has lo = hi. The condition `lo < hi` is false there, so the last candidate is never looked at. Smallest breaking case: a = {7}, target 7: the loop does not run, and the function answers −1. The condition must match the way the range is written. [[SRC-03.03]], on a template that never goes off by one, covers this in depth.

> [!watch] Setting lo = mid or hi = mid in this version
> After a[mid] < t, the element a[mid] is known to be wrong. Keeping it with `lo = mid` means the range may stop shrinking. Smallest breaking case: a = {1, 2}, target 2. Then lo = 0, hi = 1, mid = 0, a[0] < 2, lo = mid = 0 again: the loop never ends. Move past mid with `mid + 1` and `mid - 1`.

> [!watch] Expecting the first copy when there are repeats
> If the target appears several times, this search returns **some** copy, not necessarily the first. Smallest breaking case: a = {4, 4, 4}, target 4: it returns index 1, the middle. For the first or last copy, use the searches of [[SRC-03.02]].

> [!watch] Sorting inside the loop
> Sorting before every query turns O(log n) per query into O(n log n) per query, worse than scanning. Smallest breaking case: any input with many queries. Sort once, before the first search.

> [!watch] "Binary search is always faster than a scan"
> For a single search in unsorted data, the sort costs more than the scan. For tiny arrays the difference does not matter. Binary search wins when many searches share one sorted array.

### Check yourself

**1. Predict the output.**
Run the search on a = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91} for the target 91. List the values of mid in order.

<details class="answer">
<summary>Answer</summary>

mid = 4 (16 < 91, so lo = 5), then mid = 7 (56 < 91, so lo = 8), then mid = 8 (72 < 91, so lo = 9), then mid = 9 (91 found). Four looks, which matches ⌊log₂ 10⌋ + 1 = 4.

</details>

**2. Compute by hand.**
What is the largest number of looks the search needs on an array of 5,000,000 elements?

<details class="answer">
<summary>Answer</summary>

2²² = 4,194,304 ≤ 5,000,000 < 2²³ = 8,388,608, so ⌊log₂ 5,000,000⌋ = 22 and the search needs at most 23 looks.

</details>

**3. Find the bug.**
`int lo = 0, hi = n; while (lo <= hi) { int mid = lo + (hi - lo) / 2; … }`

<details class="answer">
<summary>Answer</summary>

hi starts at n, which is not a valid index. When the target is bigger than every element, lo moves up until mid = n, and the code reads a[n], one past the end. With both ends included, hi must start at n − 1.

</details>

**4. True or false, with a reason.**
If binary search answers −1, the target is certainly not in the array, provided the array is sorted.

<details class="answer">
<summary>Answer</summary>

True. The search answers −1 only when the range is empty. The promise "if t is anywhere, it is in a[lo..hi]" was kept by every round, so t is in an empty range, which means it is nowhere. Without the "sorted" condition the promise breaks, and the statement is false.

</details>

**5. What changes if …**
the array is sorted in **decreasing** order, such as {91, 72, 56, …, 2}?

<details class="answer">
<summary>Answer</summary>

The two moves swap. If a[mid] < t, the target must be to the **left**, where the values are bigger, so hi = mid − 1. If a[mid] > t, set lo = mid + 1. The idea is unchanged: one look tells you which half cannot contain t.

</details>

**6. Explain it back.**
In three sentences, explain why binary search on n elements stops after at most about log₂ n looks.

<details class="answer">
<summary>Answer</summary>

Each look that does not find the target removes the middle element and the whole side that cannot hold the target. That leaves at most half of the range. Halving n repeatedly reaches 0 after ⌊log₂ n⌋ + 1 steps, so the search cannot take more looks than that.

</details>

### Variants and next steps

- **The recursive form.** Skiena writes the same search as a function that calls itself on the half that is left [[book:ADM:164|(p. 148 printed)]]. It does the same looks, in the same order. The loop is preferred in contests because it is shorter and uses no extra memory.
- **A name.** Halim's book notes that binary search is sometimes called "decrease and conquer" rather than "divide and conquer", because it keeps only one half and never combines results [[book:CP4-1:178|(p. 148 printed)]].
- **Searching by position, not by value.** "Where would 40 go?", "where do the 3s start?" and "how many values are at most 50?" are all answered by `lower_bound` and `upper_bound` in [[SRC-03.02]].
- **A loop that never goes off by one.** [[SRC-03.03]] turns binary search into one template that finds the first "yes" in any row of "no … no yes … yes", with a simpler proof.
