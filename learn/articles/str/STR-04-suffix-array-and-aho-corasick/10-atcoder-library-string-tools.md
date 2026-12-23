---
id: STR-04.10
title: "AtCoder Library string tools"
level: L6
hard: false
prereqs: [STR-04.09]
cues: ["AtCoder Library", "atcoder::suffix_array", "z_algorithm", "lcp_array", "library string tools", "suffix array of integers"]
---

> [!story] The rented machine
> You need a hole in a concrete wall. You could build a drill. It is wiser to rent one, provided you know three things: which drill bit it needs, in which direction it turns, and what it cannot do.
>
> For strings, the AtCoder Library offers three such machines. They are short to call, fast, and tested by thousands. This section shows how they are used, and what you must know in order not to drill into the water pipe.

### The picture: know the format before you press the button

> [!picture] Three machines and their output
> Most mistakes with a library are not mistakes of the library. One expects a different format.
>
> | When renting | In the library |
> |---|---|
> | the drill | `z_algorithm(s)` |
> | the saw | `suffix_array(s)` |
> | the measuring device for the sawn parts | `lcp_array(s, sa)` |
> | the material | `string` or a `vector` of numbers |
> | the instructions | what stands at the place 0, how long is the result? |

![Know the output format before using a tool.](img/acl.svg)

### The idea in plain words

The functions do what the sections before have shown. The lesson's own code below has the same behaviour for sequences of numbers. So you can read it, test it and compare it with the library.

### A tiny example by hand

{{trace: STR-04/acl.trace.md}}

At the place 0 stands the full length 5, not 0. Some textbooks write 0 there.

> [!pause] Predict first
> What is the suffix array of the sequence 1 2 1 2 1?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The suffixes: `1` (4), `1 2 1` (2), `1 2 1 2 1` (0), `2 1` (3), `2 1 2 1` (1): 4 2 0 3 1.
>
> </details>

Take position 2. The suffix `1 2 1` agrees with the start in three places, and then the suffix ends: 3. At position 1 the first comparison is 2 against 1, so it fails at once: 0.

### The precise version

After `#include <atcoder/string>`:

| Call | Input | Output | Cost |
|---|---|---|---|
| `suffix_array(string s)` | characters | `vector<int>` of the length `n` | `O(n)` |
| `suffix_array(vector<T> s)` | any comparable numbers | the same | `O(n log n)` |
| `suffix_array(vector<int> s, int upper)` | numbers from 0 to `upper` | the same | `O(n + upper)` |
| `lcp_array(s, sa)` | the text and its suffix array, `n ≥ 1` | length `n − 1` | `O(n)` |
| `z_algorithm(s)` | text or numbers | length `n`, `z[0] = n` | `O(n)` |

`lcp[i]` belongs to `sa[i]` and `sa[i + 1]`, exactly as in [[STR-04.02]].

{{code: STR-04/acl.teach.cpp region=solve}}

### Why it works

**The Z function** ([[STR-02.04]]) keeps the window `[left, left + z[left])` that reaches farthest to the right. Inside it, the text equals its own beginning. So the value at `i − left` is a first guess for `i`, cut off at the window's edge. Only beyond the edge are letters compared, and each successful comparison moves the edge: `O(n)`.

**Suffix arrays of numbers** work like those of letters. The only difference: "no letter" must be smaller than every possible number. The code uses `INT_MIN`. After the first round, ranks from 0 on are in use, and `INT_MIN` is still smaller.

**How is the library linear?** It uses the method SA-IS: it sorts only a selection of the suffixes (certain local minima), for which it calls itself with a shorter text, and derives the order of all others in two passes. You do not have to be able to write that. You should know that it exists and that it is about ten times as long as the version with doubling.

**In one breath.** The same functions as before, only with fixed conventions.

**Check on the tiny example.** `z[2] = 3`: from the place 2 on stands 1 2 1, like the beginning ✓.

### What it costs

The library is fast enough for `n = 5·10^5` in a small part of a second. The version with doubling from [[STR-04.01]] took 0.08 to 0.16 seconds for this size in a local run. So for most tasks your own is enough as well.

### Example problem E1: both outputs

> **Problem.** For a sequence of whole numbers, print the z values and then the suffix array.
>
> Limits in the local tests: `n ≤ 12`; values may be negative and large.
>
> Example: a single element gives `1` and `0`.

**From first reading to a plan.** The problem trains the conventions. In a contest you would call the library.

**Testing.** Direct comparison and sorting of the real suffixes. What was tested is the lesson's own code, not the library.

{{code: STR-04/acl.contest.cpp region=snippet}}

### Five short programs with the library

**1. Find a pattern in a text.** `auto z = z_algorithm(p + "#" + t);` The pattern begins in the text wherever `z[|p| + 1 + i] ≥ |p|`.

**2. The number of different substrings.** `n(n + 1)/2` minus the sum of `lcp_array(s, suffix_array(s))`. Three lines.

**3. The longest common substring of `s` and `t`.** Join them with a separator. Among neighbours with places on different sides, take the maximum of the LCP values.

**4. The smallest period.** The smallest `p` with `p + z[p] = n`, otherwise `n`. For 1 2 1 2 1: `p = 2`, since `2 + 3 = 5` ✓.

**5. Compare sequences of numbers.** For example steps between neighbouring values ("the same melody in another key"): form the differences and give them to the functions as a `vector<int>`.

> [!pause] Quick check
> How do you get the LCP value for the predecessor in place of the successor?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `lcp[r − 1]` for `r ≥ 1`. For `r = 0` there is no predecessor.
>
> </details>

**The melody in detail.** Two melodies are the same up to the key if all steps are equal. The notes 3 5 8 5 7 10 2 have the steps 2, 3, −3, 2, 3, −8. In this sequence `2 3` occurs twice, at the places 0 and 3. So the notes 3 5 8 and 5 7 10 are the same tune, once two higher. `suffix_array` of the steps and `lcp_array` find the longest such passage: the maximum is 2 steps, that is, 3 notes. If the two passages must not share a note, the distance of the places must be **larger** than the number of steps: `3 > 2` ✓.

### The first and the fourth program in numbers

**Search.** `ana` in `banana`: the joined text is `ana#banana`, and its Z values are 10 0 1 0 0 3 0 3 0 1. Everything behind the separator belongs to the text. The value 3 stands at the places 5 and 7. Subtract `|p| + 1 = 4`: the pattern begins at 1 and 3 ✓. The last value 1 says that the text ends with `a`, the beginning of a further match that has no more room. If the text continues in a next block, you would go on from there.

**Period.** `abaababaab` has the Z values 10 0 1 3 0 5 0 1 2 0. Look for the smallest `p` with `p + z[p] = 10`. The place 3 gives `3 + 3 = 6`: no. The place 5 gives `5 + 5 = 10`: yes. So the period is 5, and since 5 divides 10, the text is `abaab` twice. If the period does not divide the length, as in `aabaa` with 3, the text is not a whole power.

**Which function for which question?**

| Question | Function |
|---|---|
| compare everything with the **beginning** of the text | `z_algorithm` |
| find **one** pattern | `z_algorithm` |
| order of the pieces | `suffix_array` |
| agreement of any two places | `suffix_array`, `lcp_array`, sparse table |
| repetition, number of different pieces | `suffix_array`, `lcp_array` |

Whoever needs only comparisons with the beginning should not build a suffix array. It would be right, but slower and harder to check.

### Test the conventions once

Before you use a function for the first time, let it work on an example whose result you know by heart. For these three, `banana` is enough:

| Call | Expected |
|---|---|
| `suffix_array("banana")` | 5 3 1 0 4 2 |
| `lcp_array("banana", sa)` | 1 3 0 0 2 |
| `z_algorithm("banana")` | 6 0 0 0 0 0 |
| `z_algorithm("aabaa")` | 5 1 0 2 1 |

If the second row were `0 1 3 0 0 2`, the library would use the other convention, with a leading 0 and the predecessor. Write the result as a comment beside the call. That takes one minute and saves the long search for a shift by one.

This habit is worth more than this library. For each foreign function there are three questions: **what stands at the place 0, how long is the result, and is the end included?**

### Joining texts of numbers

In strings, `#` or `$` serve as separators, and they are smaller than all letters. For numbers choose a value that does not occur, such as −1 if all are at least 0. For several sequences, use different ones: −1, −2, −3. Or push the values up by the number of the sequences and use 0, 1, 2, … as separators. This is necessary for the call with `upper`, which does not allow negative numbers.

**Which call is the best?** For numbers up to about 10^6, the call with `upper` avoids the sorting. For large or negative numbers, the general call compresses them by itself.

### If the library is missing

On AtCoder it is installed. On other judges you must bring the code along. The repository contains a script (`expander.py`) that copies the needed files into your program. Prepare this at home: a finished file with the string functions, tested, with a comment on the conventions.

**Your own replacement** needs about 25 lines: suffix array by doubling, Kasai, Z function. Write it once by heart. Two situations require it: judges with a source limit, and problems for which the array must be changed (rotations, additional keys, early stopping).

### Where the picture breaks

> [!picture] Where the rented machine differs
> A drill makes noise if it is used wrongly. A function returns silently.
>
> | The picture suggests | What is true |
> |---|---|
> | the instructions are the same everywhere | `z[0]` is `n` here, 0 in many books, and undefined in others |
> | the machine does the thinking | the translation of the problem remains your work |
> | rented is always faster than built | for `n ≤ 1000`, sorting with `substr` is often enough |
> | one machine for everything | there is no hash, no Aho–Corasick, no automaton in this library |

### Mistakes and misconceptions

> [!watch] `z[0]` in a maximum
> "The longest repeated beginning" is the maximum over `z[i]` for `i ≥ 1`. With `z[0] = n`, one gets the full length.

> [!watch] Calling `lcp_array` for an empty text
> The library asserts `n ≥ 1`. An empty string, for example after deleting characters, ends the program with a runtime error. `suffix_array` accepts it, so the trouble starts only one line later. Treat `n = 0` before the call.

> [!watch] Passing the suffix array of another text
> `lcp_array(t, suffix_array(s))` compiles, since both are ordinary vectors. If `s` and `t` have different lengths, the program reads outside; if not, the values mean nothing. This often happens after a text was changed. Keep text and array together.

> [!watch] A value above `upper`
> `suffix_array(v, upper)` promises that all values lie between 0 and `upper`. With a value of 10^9 and `upper = 100` an assertion stops the program. Compress the values first, or call the version without `upper`, which sorts them itself.

> [!watch] `long long` values in the version with `int`
> The values 0 and 4294967296 (`2^32`) are different. Stored in a `vector<int>`, both become 0, and the suffix array treats them as equal letters. No warning appears by default. Keep them in a `vector<long long>`: the general call accepts it and compresses the values itself.

> [!watch] A separator that occurs in the text
> You join two texts with `#`, and the second text contains `#` itself. Agreements then run through what you believed to be a border. If any visible character may occur, take `'\x01'`, or use a vector of numbers with a separator above all letters.

> [!watch] Forgetting the joined length
> Two texts of 5·10^5 letters give a joined text of 1,000,001, and all arrays need this size. An array for one text is written past its end. Use vectors with the length of the joined text.

### Check yourself

**1. Compute by hand.** `z_algorithm` of `aabaa`?

<details class="answer">
<summary>Answer</summary>

5 1 0 2 1. At place 3, for instance, `aa` agrees with the beginning, and then the text ends.

</details>

**2. Compute by hand.** The period of `aabaa` by the rule `p + z[p] = n`?

<details class="answer">
<summary>Answer</summary>

`p = 3`: `3 + z[3] = 3 + 2 = 5 = n`. So the text repeats `aab`, the second time cut off.

</details>

**3. Predict.** The length of `lcp_array` for `n = 1`?

<details class="answer">
<summary>Answer</summary>

0. There is one value for each pair of neighbours, and a single suffix has none.

</details>

**4. True or false.** `suffix_array` of a string and of the vector of its character codes give the same result.

<details class="answer">
<summary>Answer</summary>

True, for normal letters. The order of the numbers is that of the characters.

</details>

**5. Find the bug.** A program for the pattern search uses `z_algorithm(p + t)` without a separator and tests `z[|p| + i] == |p|`.

<details class="answer">
<summary>Answer</summary>

Without a separator, `z` can be larger than `|p|`. For `p = a`, `t = aa` it is 2 at the first place. With `>=` it would be right.

</details>

**6. What changes if.** the sequence contains only 0 and 1?

<details class="answer">
<summary>Answer</summary>

Call `suffix_array(s, 1)`. The bound `upper` is the largest value that occurs, and a small one makes counting sort fast.

</details>

**7. Explain it back.** Why does the lesson's code use `INT_MIN` and not −1?

<details class="answer">
<summary>Answer</summary>

The values themselves may be negative, for example −1. The marker for "nothing" has to be smaller than any of them.

</details>

### Change one thing

You want to sort the **rotations** of a sequence with the library. Predict a way.

Write the sequence twice in a row, compute the suffix array, and keep only the entries below `n`. Suffixes of the doubled sequence that begin in the first half start with the rotation. Equal rotations are then ordered by what follows, and this is harmless.

### Quick recap

- `suffix_array`, `lcp_array`, `z_algorithm` in `<atcoder/string>`.
- `z[0] = n`; `lcp` has the length `n − 1` and belongs to `sa[i]`, `sa[i + 1]`.
- For numbers: general call or with `upper`.
- Separators must not occur in the texts.
- Know your own 25-line version for other judges.
