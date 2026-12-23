---
id: GRD-03.08
title: "Greedy on strings"
level: L8
hard: false
prereqs: [GRD-03.07]
cues: ["greedy on strings", "smallest subsequence", "monotonic stack", "lexicographic order", "remove k digits"]
---

> [!story] The name plate
> A sign has the number `1432219` on it. Three digits must be pried off. The rest stays in the same order. Which three should go, so that the remaining number is as small as possible?
>
> There are 35 ways here. For a sign with 100,000 digits there are too many to count. But a person with a good eye does it almost without thinking: go from left to right, and whenever a smaller digit follows, the larger one before it was a mistake.

### The picture: pry off what is too large

> [!picture] A smaller letter pushes out larger ones
> Each new letter looks back. As long as the letter before it is larger and removals are left, that letter goes.
>
> | On the sign | In the program |
> |---|---|
> | the letters that still hang | a stack |
> | the last letter hung up | the top of the stack |
> | prying it off | a pop |
> | removals left | `drop` |
> | the finished sign | the first `k` letters of the stack |

![Each letter is hung up once and taken off at most once](img/strings.svg)

### The idea in plain words

When two strings of equal length are compared, the **first** difference decides. So the first place is worth more than everything after it together. That makes strings a good field for greedy: make the first place as good as possible, then the second, and so on. The art is to know which choices still leave a valid rest.

### A tiny example by hand

Take `cba` and keep `k = 2` letters, so one may go.

{{trace: GRD-03/strings.trace.md}}

`c` is hung up. `b` is smaller, so `c` goes, and the only removal is used. `a` is smaller than `b`, but no removal is left. The result is `ba`.

> [!pause] Predict first
> Why is the result not `a` followed by something, although `a` is the smallest letter?
>
> <details class="answer">
> <summary>Answer</summary>
>
> After `a` nothing follows, and two letters are needed. A letter can be first only if enough letters come after it.
>
> </details>

Now the number `1432219` with three removals, so `k = 4`:

| read | removed | stack | removals left |
|:---:|:---:|:---|:---:|
| 1 | | 1 | 3 |
| 4 | | 1 4 | 3 |
| 3 | 4 | 1 3 | 2 |
| 2 | 3 | 1 2 | 1 |
| 2 | | 1 2 2 | 1 |
| 1 | 2 | 1 2 1 | 0 |
| 9 | | 1 2 1 9 | 0 |

The result is `1219`.

### The precise version

A **subsequence** of `s` is what remains when some letters are removed and the order is kept. We look for the smallest one of length `k` in dictionary order.

1. `drop = n − k` letters may go.
2. For each letter `c`: while the stack is not empty, `drop > 0` and the top is larger than `c`, remove the top and lower `drop`.
3. Push `c`.
4. At the end keep only the first `k` letters.

{{code: GRD-03/strings.teach.cpp region=solve}}

Step 4 matters when removals are left over. For `123` and `k = 2`, nothing is ever popped, and the stack is `123`. The surplus goes at the end: `12`.

The comparison is strict. Equal letters stay: for `221` and `k = 2`, popping the first 2 for the second 2 would waste a removal.

### Why it works

**In one breath.** Replacing a larger letter by a smaller one in an earlier place always wins, whatever comes later.

**In more detail.** Suppose the stack ends with `x`, the next letter is `c < x`, and a removal is left. Compare all solutions that begin with the letters below `x`.

- If a solution keeps `x` next, its next letter is `x`.
- Otherwise `x` can be removed and `c` put in its place. This is possible: one removal is available, and the letters after `c` are enough, because removing `x` still leaves `n − drop ≥ k` letters in total.

The second solution has the smaller letter in the first place where they differ. So no best solution keeps `x`, and removing it is right.

If `c ≥ x`, removing `x` would put a letter that is not smaller in its place. When `c = x`, the result would be the same letter at the cost of one removal, and with fewer removals nothing can get better. So `x` stays for now.

If removals are left at the end, no letter in the stack is followed by a smaller one. Removing a letter from the middle would then bring a letter forward that is at least as large. So the last letters are the ones to cut.

**Check on the tiny example.** Among all subsequences of `cba` of length 2, namely `cb`, `ca`, `ba`, the smallest is `ba`. ✓

### What it costs

Each letter is pushed once and popped at most once. So there are at most `2n` steps in total, though a single letter may cause many pops: `O(n)` time and memory. The direct way, "find the smallest letter that can be next, `k` times", costs `O(n·k)`.

### Example problem E1: the sign

> **Problem.** Given a string and a number `k`, print the smallest subsequence of length `k` in dictionary order.
>
> Limits in the local tests: short strings over a few letters.
>
> Example: `1432219` with `k = 4` gives `1219`.

**From first reading to a plan.** "Remove", "keep the order" and "smallest" point to a monotone stack. Read whether letters are removed or kept: removing `r` means `k = n − r`.

**Testing.** All subsequences of short strings over three letters are compared. A small alphabet is important, since it produces many equal letters. Edge cases: `k = n`, where nothing may go, and `k = 1`, where the smallest letter wins.

{{code: GRD-03/strings.contest.cpp region=snippet}}

### Each letter exactly once

A related problem: from `s`, keep each **different** letter exactly once, so that the result is as small as possible. For `bcabc` the answer is `abc`.

The stack works again, but the number of removals is replaced by another test. The top `x` may be removed for a smaller `c` only if `x` **occurs again later**. Also skip `c` if it is already in the stack.

For `bcabc`: push `b`, push `c`. At `a`, `c` occurs later, so it goes; `b` too. Push `a`, then `b`, then `c`. For `cbac`: push `c`, then `b` removes `c` (it occurs again), then `a` arrives. `b` does not occur again, so it stays. The result is `bac`.

### Merging two strings

You have two strings and build a new one by always taking the first letter of one of them. The result should be as small as possible. With different first letters, take the smaller. With **equal** ones, look further: take from the string whose whole **rest** is smaller, where the end of a string counts as larger than any letter.

For `ba` and `bb`: both begin with `b`. The rest `ba` is smaller, so take from the first. The result is `babb`. The other choice would give `bbab` or worse.

Comparing the rests letter by letter costs `O(n)` each time and `O(n²)` in total. With a suffix array of the two strings joined together, each comparison takes one step ([[STR-04]]).

> [!pause] Quick check
> Why does the end of a string count as large when you want the smallest result?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Take `b` and `ba`. From the first you get `bba`. From the second you get `bab`, because its `a` becomes available. The shorter string has no continuation to offer, so treat its end as larger than every letter.
>
> </details>

### Building a string place by place

A general scheme for "print the smallest string with property X":

For each place, try the letters from small to large. For each, ask: **can the rest still be completed?** Take the first letter for which the answer is yes.

The question about the rest is the real work. For "length `n`, digit sum `s`, smallest number", it is a simple count: after choosing a digit, the remaining sum must be between 0 and 9 times the remaining places. For harder properties, prepare the answers with a DP.

### Where the picture breaks

> [!picture] Where the sign differs
> The stack works because of the dictionary order and removals that all cost the same.
>
> | The picture suggests | What is true |
> |---|---|
> | you may rearrange the letters | then sorting is the whole answer |
> | each removal costs the same | with costs per letter you need a DP |
> | "largest" is another problem | only the comparison is turned round |
> | a smaller number means a smaller string | only for equal lengths; `9` is smaller than `10` as a number but larger as a string |

### Mistakes and misconceptions

> [!watch] Removing the `r` largest digits
> For `1432219` with three removals, the largest digits 9, 4 and 3 give `1221`. The right answer is `1219`. The 9 at the end does little harm; an early 2 does more.

> [!watch] Popping equal letters
> With `>=` in place of `>`: for `112` with one removal, the first 1 is popped for the second, and the result is `12` instead of `11`.

> [!watch] Forgetting to cut at the end
> For `123` with `k = 2` the stack holds three letters. Without `substr(0, k)` the program prints `123`.

> [!watch] Ignoring leading zeros
> For the number `10200` with one removal, the string result is `0200`. As a number that is 200. If the statement speaks of numbers, strip leading zeros and print `0` if nothing is left.

> [!watch] Popping without checking `drop`
> For `cba` with `k = 2`, the program would pop `c` and `b` and end with `a`: too short. The rest must always be long enough.

> [!watch] Comparing only the first letters when merging
> For `ba` and `bb`, taking from the second when the first letters are equal gives `bbab`, although `babb` is possible. The difference may lie far behind the first letter.

> [!watch] Building the result with `s = s + c` in a loop
> Each such line copies the whole string, which makes `O(n²)`. Use `push_back` or `+=`.

### Check yourself

**1. Compute by hand.** `bacab` with `k = 3`.

<details class="answer">
<summary>Answer</summary>

`aab`. Two letters may go. `b` goes for `a`. `c` is pushed and goes for the second `a`. Then `b` is pushed.

</details>

**2. Predict.** `aaaa` with `k = 2`.

<details class="answer">
<summary>Answer</summary>

`aa`. Nothing is popped, since the comparison is strict. The end is cut off.

</details>

**3. True or false.** The result for `k` is always the beginning of the result for `k + 1`.

<details class="answer">
<summary>Answer</summary>

False. For `cba`, `k = 1` gives `a` and `k = 2` gives `ba`.

</details>

**4. Find the bug.** To get the **largest** subsequence, a learner sorts the letters in falling order and prints the first `k`.

<details class="answer">
<summary>Answer</summary>

The order of the letters in `s` must be kept. For `132` with `k = 2`, the answer is `32`, which happens to agree. For `123` it is `23`, not `32`.

</details>

**5. What changes if.** you want the largest number after removing `r` digits?

<details class="answer">
<summary>Answer</summary>

Remove the last kept digit while it is **smaller** than the new one and removals are left. For the largest number, a large digit must stand as far in front as possible.

</details>

**6. Explain it back.** Why is a smaller first letter worth any price in the later letters?

<details class="answer">
<summary>Answer</summary>

The dictionary order looks at the first difference only. Whatever comes after it no longer counts.

</details>

### Change one thing

You have two numbers written as digit lists and want the largest number of `k` digits, taken from both, keeping the order inside each list. Predict the steps.

Try every split `k = i + j`. Take the largest subsequence of length `i` from the first list and of length `j` from the second. Merge the two so that the result is as large as possible. Keep the best over all splits.

### Quick recap

- In dictionary order the first difference decides, so work from left to right.
- A monotone stack removes larger letters as long as removals are left.
- Use a strict comparison, and cut the end if removals are left over.
- "Each letter once": remove only what occurs again later.
- The general scheme: smallest letter for which the rest can still be completed.
- When two candidates begin with the same letter, compare everything that follows, not only the next one.
