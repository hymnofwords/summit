---
id: LNG-11.06
title: "Cutting pieces with substr"
level: L1
hard: false
prereqs: ["LNG-11.05"]
cues: ["substr", "substr pos len", "inclusive range L R", "s.find", "string::npos", "all occurrences overlapping", "out_of_range", "substring copy cost"]
---

> [!story] Slicing five characters instead of stopping at index five
> Take positions 2 through 5 inclusive in `"algorithm"`. The letters should be `"gori"`. A programmer writes `s.substr(2, 5)` and gets `"gorit"`. Why did the t at position 6 slip in?
>
> {{code: LNG-11/substr-bug.cpp region=bug}}

{{trace: LNG-11/substr-bug.run.md}}

The second argument of `substr` is a **count**. Four positions run from 2 through 5, so use `s.substr(2, 4)`. In a language with a half-open slice, the same positions run from 2 up to but excluding 6. Python would use `s[2:6]`. The three numbers 4, 5 and 6 describe the length, last included position and first excluded position respectively.

### The picture

> [!picture] A sliding paper cutout with a fixed width
> Imagine holding a small cardboard window cut exactly `4` letters wide (`len = 4`). You slide its left edge to slot `2` (`pos = 2`) over the printed word `"algorithm"`. Four letters show through the opening: `g, o, r, i`. If the cutout hangs past the right edge of the word, C++ stops at the last letter instead of crashing!
>
> | On the paper cutout | In `s.substr(pos, len)` |
> |---|---|
> | Left edge of the opening | `pos` (`0 <= pos <= s.size()`) |
> | Width of the opening | `len` (default: `string::npos`, meaning "to the end") |
> | Inclusive range `[L, R]` (`0`-based) | `s.substr(L, R - L + 1)` |
> | Cutout hanging past right edge | Clamped silently to end of `s` (**safe!**) |
> | Left edge strictly past end (`pos > s.size()`) | Throws `std::out_of_range` (**crash!**) |
> | One copy of the visible letters | Returns a brand-new `std::string` (`O(len)` time) |

![Array of 9 characters "algorithm" with a highlighted window starting at pos = 2 with length len = 4 capturing "gori".](img/substr.svg)

Look at `img/substr.svg`. Count the highlighted boxes: `2, 3, 4, 5` — length `5 - 2 + 1 = 4`.

### Fixing the story bug

Use `R - L + 1` whenever converting a `0`-based inclusive range `[L, R]` into `substr`:

{{code: LNG-11/substr-fixed.cpp region=fixed}}

{{trace: LNG-11/substr-fixed.run.md}}

And remember two useful defaults of `substr`:
- `s.substr(pos)` (one argument) takes everything from `pos` straight to the end (`s.substr(4)` on `"algorithm"` gives `"rithm"`).
- `s.substr(s.size())` is **legal** and returns `""`! Only `pos > s.size()` throws `std::out_of_range`.

### Finding substrings with `s.find(pat, start)`

`CP4-1` §1.5 task 2 [[book:CP4-1:61|(CP4-1, pp. 31–32)]] asks for **every** `0`-based starting index where pattern `P` appears in text `T` (including **overlapping** matches like `"aba"` inside `"ababa"` at indices `0` and `2`!).

`s.find(pat, pos)` searches from index `pos` rightward and returns either the first matching index or the special constant `string::npos` (meaning "not found"):

{{code: LNG-11/findall.teach.cpp region=findall}}

> [!pause] Trace `findOccurrences("ababa", "aba")` by hand
> Why did line 10 pass `pos + 1` instead of `pos + pat.size()`?

{{trace: LNG-11/findall.run.md}}

Look at the difference between `pos + 1` and `pos + pat.size()`:
- `pos + 1` finds **overlapping** matches (`"aba"` in `"ababa"` → `0` and `2`).
- `pos + pat.size()` finds **non-overlapping** matches (`"aba"` in `"ababa"` → `0` only).

Always check the problem wording (*"overlapping"* vs *"disjoint / non-overlapping"*) before picking the next start offset!

Both `findall.teach.cpp` and `findall.contest.cpp` agreed across 1,000 random `(text, pat)` pairs and 5 edge cases (`"ababa"/"aba"`, `"aaaa"/"aa"`, missing match `-1`, pattern longer than text, and case mismatch `"AbAbA"/"aba"`).

### Prefix and suffix checks (C++20!)

Before calling `substr` just to check the start or end of a word, use C++20's zero-copy built-ins:
- `s.starts_with("pre")` — checks prefix in `O(len)` with **zero** allocation!
- `s.ends_with(".cpp")` — checks suffix cleanly without worrying about `s.size() < 4` underflow!
- Older judges (C++17): `s.size() >= p.size() && s.compare(0, p.size(), p) == 0`.

> [!why] Why `s.substr(L, R - L + 1)` copies `O(len)` and can quietly cause `O(n^2)` TLE
> Each call to `s.substr(i, m)` allocates (for `m > 15`) and copies `m` characters into a fresh `std::string`.
>
> - On a single call (`s.substr(2, 4)`), copying `4` bytes takes nanoseconds — totally free.
> - Inside a nested loop (`for i = 0..n` calling `s.substr(i, n / 2)`), total copied bytes reach $n \cdot (n/2) = \frac{n^2}{2}$! At `n = 100,000`, that is `5 * 10^9` bytes (**TLE**).
> - Two fixes: either compare characters directly by index (`s[i + k] == p[k]`), or use zero-copy `std::string_view` ([[LNG-11.10]]!).

### What it costs

| Operation | Time | Extra memory |
|---|---|---:|
| `s.substr(pos, len)` | `O(min(len, n - pos))` | `O(min(len, n - pos))` |
| `s.find(pat, pos)` | Worst case `O(n * m)` (fast in practice on random text) | `O(1)` |
| `s.starts_with(pre)` / `s.ends_with(suf)` | `O(len)` | `O(1)` (no copy!) |

*(Warning on `s.find`: on adversarial inputs like `T = "aaa...ab"` and `P = "aaa...ab"`, naive `find` can approach `O(n * m)`! For guaranteed `O(n + m)` matching on `n, m = 10^5`, KMP and the Z-function arrive in `STR-02`.)*

### Example 2 · Checking prefixes, suffixes, and slicing without off-by-one bugs

Suppose you read file names like `"solution.cpp"`, `"notes.txt"`, or `"a"`. Check each rule cleanly:
- **Check prefix:** `s.starts_with("sol")` (C++20) → `true` for `"solution.cpp"`, `false` for `"a"`. Zero allocation, zero crash on short strings!
- **Check suffix:** `s.ends_with(".cpp")` (C++20) → `true` for `"solution.cpp"`, `false` for `"a"`.
- **Strip extension** (when `s.ends_with(".cpp")`): `s.substr(0, s.size() - 4)` → `"solution"`. Because `ends_with(".cpp")` already guaranteed `s.size() >= 4`, subtracting `4` can never underflow!

Compare that with a buggy naive check `s.substr(s.size() - 4) == ".cpp"`: on `s = "a"` (`size = 1`), `1 - 4` wraps around to `18446744073709551613` and throws `std::out_of_range`!

### Tracing `s.find` with `pos + 1` vs `pos + pat.size()`

Test both updates on `text = "aaaa"`, `pat = "aa"`:

| Update rule | Positions visited | Count | Meaning |
|---|---|---:|---|
| `pos = text.find(pat, pos + 1)` | `0, 1, 2` | `3` | Overlapping matches allowed |
| `pos = text.find(pat, pos + pat.size())` | `0, 2` | `2` | Disjoint (non-overlapping) matches |

Always underline *"overlapping"* vs *"non-overlapping"* in the problem statement before writing that single line!

### Extracting a word around a delimiter using `find` + `substr`

Suppose `line = "user=clay;role=admin"`. Extract the value after `'='` up to `';'`:
1. Find `size_t eq = line.find('=');` (index `4`).
2. Find `size_t semi = line.find(';', eq + 1);` (index `9`).
3. Length of `"clay"` is `semi - (eq + 1) = 9 - 5 = 4`.
4. Call `line.substr(eq + 1, semi - eq - 1)` → `"clay"`!
5. If `semi == string::npos`, pass `line.substr(eq + 1)` (takes everything to the end!).

That `find` + `substr` pair handles almost every key-value, URL, email, and tag-parsing task in L1–L2 contests cleanly.

### Quick reference: inclusive `[L, R]` vs `substr`

| What you have | Exact call |
|---|---|
| First `k` characters | `s.substr(0, k)` |
| Last `k` characters (guard `k <= n`) | `s.substr(n - k)` |
| Characters from `pos` to the end | `s.substr(pos)` |
| Inclusive `0`-based `[L, R]` | `s.substr(L, R - L + 1)` |
| Inclusive `1`-based `[L, R]` | `s.substr(L - 1, R - L + 1)` |
| Drop first `1` and last `1` (`n >= 2`) | `s.substr(1, n - 2)` |

### Checking `substr` bounds by hand before submitting

Walk down three tiny questions on any `s.substr(pos, len)` call:
1. Can `pos` ever be negative or `> (int)s.size()`? Clamp or guard `pos <= n` first!
2. Is the second argument a **length**, not an end index? For `0`-based inclusive `[L, R]`, verify `R - L + 1` on `L == R` (must equal `1`!).
3. If `s.substr(i, m)` sits inside a loop, can `n * m` exceed `10^8`? If yes, switch to direct index comparisons or `std::string_view` ([[LNG-11.10]]).

### Replacing or erasing a slice with `s.replace` and `s.erase`

`std::string` shares the exact same `(pos, len)` contract across its editing methods (`TOUR` §10.2):
- `s.erase(pos, len)` deletes `len` characters starting at `pos` (`O(n)` because later chars shift left!).
- `s.replace(pos, len, newStr)` replaces the slice starting at `pos` of length `len` with `newStr` (which can be shorter, longer, or empty!).
- Check `TOUR` §10.2's example idea: changing the first `5` letters of `"Hello World"` with `s.replace(0, 5, "Hi")` gives `"Hi World"`. Notice `newStr` does not need the same length as `len`!
- Avoid calling `erase` or `replace` near index `0` inside a `10^5`-step loop — build a fresh output string with `+=` instead ([[LNG-11.05]]).

### Common `s.find` overloads

`s.find` searches for more than multi-character substrings:
- `s.find('x')` finds the first single character `'x'` (faster than `s.find("x")`!).
- `s.rfind('x')` searches **from the right** and returns the **last** occurrence (or `string::npos` if missing).
- `s.find_first_of("aeiou")` finds the first index holding **any** vowel.
- `s.find_last_not_of(" \t\r\n")` finds the last non-whitespace character — handy for trimming trailing spaces!

### Finding the first and last occurrence of a character cleanly

Suppose a task asks for the span between the **first** and **last** `'a'` in `s`:
1. `size_t first = s.find('a');`
2. If `first == string::npos`, print `-1` (no `'a'` exists!).
3. `size_t last = s.rfind('a');`
4. The inclusive slice runs `[first, last]` with length `last - first + 1`!
5. Print `s.substr(first, last - first + 1)`.

Check on `"banana"`: `first = 1`, `last = 5`, length `5 - 1 + 1 = 5` → `"anana"`. Check on `"cat"`: `first = 1`, `last = 1`, length `1` → `"a"`. Check on `"dog"`: `first == string::npos` → prints `-1`.

### Handling `s.substr` when building all substrings (watch `O(n^3)`!)

A classic beginner brute-force loop generates every substring `s[l..r]` of a string of length `n`:
- Number of substrings `(l, r)` with `0 <= l <= r < n`: $n(n + 1)/2$.
- Calling `s.substr(l, r - l + 1)` inside that double loop copies `O(r - l + 1)` characters per substring.
- Total work across all substrings sums to $O(n^3)$!
- Check the concrete budget ([[LNG-08.02]]):
  - `n = 100`: `~170,000` characters copied — instant.
  - `n = 500`: `~21,000,000` characters copied — fine (tight).
  - `n = 5,000`: `~20,000,000,000` characters copied — **TLE**!

Whenever `n >= 1000`, avoid calling `s.substr` inside nested loops. Compare characters in place, maintain a sliding window/hash (`STR-02`), or switch to zero-copy `std::string_view` ([[LNG-11.10]]).

### Safe slicing helper habits

- Always write `int n = (int)s.size();` before computing `n - k` or `R - L + 1`.
- Write `s.substr(pos)` (one arg) instead of `s.substr(pos, s.size() - pos)` when slicing to the end.
- Always check `if (pos != string::npos)` after `s.find(...)`. Passing `string::npos` into `s.substr` throws `std::out_of_range`.

### Extracting every non-empty word between spaces using `find`

You can also split text with `find` instead of `stringstream`:
1. Start `size_t i = 0;`.
2. Skip spaces: `while (i < s.size() && s[i] == ' ') i++;`.
3. Stop if `i == s.size()`.
4. Find end: `size_t j = s.find(' ', i);`.
5. If `j == string::npos`, emit `s.substr(i)` and stop. Else emit `s.substr(i, j - i)` and set `i = j + 1`.

Trace on `"  hi  bye"`. Skip two spaces. Slice `"hi"` (`len = 2`). Skip two spaces. Slice `"bye"` (to end). Zero empty tokens appear!

Compare this `find` loop against `stringstream`. `find` works cleanly for **any** custom delimiter (`','`, `';'`, `':'`, `'|'`). It skips repeated delimiters automatically when you add the skip loop.

### Checking `npos` safely in one line

Always declare `size_t pos = s.find(pat);`. Never store it in `int` before checking `pos != string::npos`. On 64-bit systems, `string::npos` truncates to `-1` in `int` — which breaks silently if a string could ever exceed `2 * 10^9` bytes, and triggers `-Wconversion` warnings.

### Where the picture breaks

- **Sliding a cardboard cutout past the right edge leaves blank table.** In C++, `len` running past the end is clamped silently (`s.substr(7, 99)` on `"algorithm"` returns `"hm"`). Yet starting `pos` past `s.size()` (`s.substr(20, 3)`) throws `std::out_of_range` and crashes!
- **A cardboard cutout never copies the ink.** `s.substr(...)` allocates and copies a brand-new `std::string`. Changing the returned copy does **not** touch `s`.

### Seven small failures

> [!watch] Treating `s.substr(L, R)` like Python's `s[L:R]`
> In `substr-bug.cpp`, `s.substr(2, 5)` printed `"gorit"` (5 chars), not `"gori"` (indices 2..5). Always pass **length** `R - L + 1`!

> [!watch] Calling `s.substr(pos)` when `pos > s.size()`
> Throws `std::out_of_range` (Runtime Error). Guard `if (pos <= (int)s.size())` first.

> [!watch] Checking `if (s.find(p) >= 0)` (always TRUE!)
> `s.find` returns **unsigned** `size_t`! `string::npos` is `18446744073709551615`, which is **always** `>= 0`! Always write `!= string::npos` (never `>= 0` or `!= -1` under `-Wsign-compare`).

> [!watch] Using `pos + pat.size()` when overlapping matches count
> On `"aaaa"` searching for `"aa"`, `pos + 2` finds only `0, 2` instead of `0, 1, 2`. Use `pos + 1` for overlapping matches!

> [!watch] Calling `s.substr(n - k)` when `k > n` (unsigned underflow)
> When `s = "hi"` and `k = 5`, `s.size() - 5` wraps around to `18446744073709551613`, throwing `out_of_range`! Guard `int start = max(0, (int)s.size() - k);`.

> [!watch] Calling `s.find("")` in a `pos + 1` loop
> Empty pattern `""` matches at **every** index `0..n` — always guard `if (pat.empty()) return;` first.

> [!watch] Calling `s.substr(0, k)` to check a prefix inside a tight loop
> Allocates a copy every step. Use `s.starts_with(pre)` (C++20) or compare characters directly!

### Check yourself

**1. On** `string s = "algorithm";`**, what does each call return?**
- (a) `s.substr(2, 4)`
- (b) `s.substr(4)`
- (c) `s.substr(7, 100)`
- (d) `s.substr(9)`

<details class="answer">
<summary>Remember: first arg is start index, second arg is length (clamped at end)</summary>

(a) `"gori"`. (b) `"rithm"`. (c) `"hm"` (clamped to end). (d) `""` (`pos == s.size()` is legal!).

</details>

**2. Why is** `if (s.find("xyz") >= 0)` **a catastrophic bug in C++?**

<details class="answer">
<summary>Check the signedness of `size_t` and `string::npos`</summary>

`s.find` returns unsigned `size_t`. So `string::npos` (`~1.8e19`) is strictly `>= 0`, making the `if` condition **always true** even when `"xyz"` is missing! Write `if (s.find("xyz") != string::npos)`.

</details>

**3. What does** `findall.teach.cpp` **print on** `text = "aaaa"`**,** `pat = "aa"`**? What if we change** `pos + 1` **to** `pos + pat.size()`?

<details class="answer">
<summary>Check overlapping vs non-overlapping matches</summary>

With `pos + 1`: `0 1 2` (overlapping). With `pos + pat.size()`: `0 2` (non-overlapping).

</details>

**4. You have** `1`**-based inclusive indices** `L = 3, R = 6` **in** `"algorithm"`**. Write the exact** `substr` **call.**

<details class="answer">
<summary>Shift `L` down by `1`, compute length `R - L + 1`</summary>

`s.substr(L - 1, R - L + 1)` → `s.substr(2, 4)` → `"gori"`.

</details>

**5. Does** `s.substr(10, 2)` **on** `"algorithm"` **(length** `9`**) return** `""` **or crash?**

<details class="answer">
<summary>Compare `10` with `s.size() == 9`</summary>

It **crashes** (throws `std::out_of_range`) because `pos = 10 > 9`. Only `pos == 9` returns `""`.

</details>

**6. Check** `s = "cat"`**,** `k = 5`**. What does** `s.substr(max(0, (int)s.size() - k))` **return?**

<details class="answer">
<summary>Trace signed subtraction before `max`</summary>

`3 - 5 = -2`, `max(0, -2) = 0`, so `s.substr(0)` safely returns `"cat"`.

</details>

### Change one thing

Suppose Example 1 must search **case-insensitively** (so `"aba"` matches inside `"AbAbA"` at `0` and `2`). What is the cleanest fix?

Make lowercase copies `string tl = toLowerAll(text), pl = toLowerAll(pat);` ([[LNG-11.04]]) **once** before the `find` loop, then search `tl.find(pl, pos)`. Original `text` and `pat` stay untouched!
