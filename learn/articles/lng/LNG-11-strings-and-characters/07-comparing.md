---
id: LNG-11.07
title: "Comparing strings"
level: L1
hard: false
prereqs: ["LNG-11.06"]
cues: ["lexicographical comparison", "string < string", "numeric string comparison", "9 > 10", "case-insensitive compare", "ASCII order Z < a", "sorting strings", "const char* == literal"]
---

> [!story] Why C++ insists `"9"` is larger than `"10"`
> A problem reads two huge positive integers (up to 100 digits long, too big for `long long`!) as strings `a = "9"` and `b = "10"`, and asks for the larger number. This 1-line comparison prints `9`!
>
> {{code: LNG-11/num-cmp-bug.cpp region=bug}}

{{trace: LNG-11/num-cmp-bug.run.md}}

Strings compare **character by character from left to right** using ASCII codes (**lexicographical** / dictionary order, `TOUR` §10.2). At index `0`, `'9'` (ASCII `57`) beats `'1'` (ASCII `49`), so C++ stops right there and declares `"9" > "10"` — completely ignoring string length!

### The picture

> [!picture] Looking up two words in a printed dictionary
> Imagine checking which of two words appears earlier in a dictionary. You put a finger on letter `0` of both words and slide right until the two letters **differ**. The first mismatch decides immediately — length never matters unless one word finishes first (in which case the shorter word comes first, like `"ab"` before `"abc"`).
>
> | In the dictionary | In C++ (`<`, `<=`, `==`, `>`) | Example |
> |---|---|---|
> | First differing letter decides | Compare ASCII codes left to right | `"apple" < "apricot"` (`'p' < 'r'`) |
> | Shorter prefix comes first | When no mismatch before end, smaller `.size()` wins | `"ab" < "abc"` |
> | Same letters and same length | `a == b` is `true` | `"cat" == "cat"` |
> | Capital section sits *before* lowercase | ASCII `'Z'` (`90`) `<` `'a'` (`97`)! | `"Zebra" < "apple"` (**surprise!**) |
> | Digits compare as letters, not numbers | `'9'` (`57`) `>` `'1'` (`49`)! | `"9" > "10"` (**trap!**) |

![Two aligned pairs: "apple" vs "apricot" mismatching at index 2 where p < r, and "ab" vs "abc" where shorter prefix is smaller.](img/compare.svg)

Try the pairs `"9"` and `"10"`, then `"09"` and `"10"`. Padding one string changes the dictionary comparison even though the quantities stay the same. The statement has to tell you whether these are numbers or labels.

### Fixing numeric string comparison (for huge positive integers)

For two non-negative integer strings with **no leading zeros** (`"0"`, `"9"`, `"10"`, `"1000..."`):
1. If their **lengths differ**, the shorter string is strictly smaller!
2. If their **lengths match**, lexicographical `<` matches numerical `<` digit for digit!

{{code: LNG-11/num-cmp-fixed.cpp region=fixed}}

{{trace: LNG-11/num-cmp-fixed.run.md}}

And the reusable comparator helper from `snippets.cpp`:

{{code: LNG-11/snippets.cpp region=numcmp}}

*(What if leading zeros **are** allowed, like `"007"` vs `"7"`? Strip leading zeros first while keeping at least one digit `"0"`! What if **negative** numbers appear? Compare signs first; if both are negative, reverse the comparison because `"-10" < "-9"`!)*

### Case-insensitive comparison

Because `'Z'` (`90`) sits below `'a'` (`97`) in ASCII, `"Zebra" < "apple"` is `true`! When a problem says *"ignore letter case"*, lowercase both copies first ([[LNG-11.04]]), then compare with `==` or `<`.

Also note a quick C++ bonus: comparing a `std::string` directly against a literal (`s == "yes"`, `"yes" == s`) works cleanly (`TOUR` §10.2)! Never compare two **raw** C-string literals (`"ab" == "ab"` compares memory addresses, NOT characters!).

### Example 2 · Handling leading zeros and negative numbers in `numericLess`

Suppose two integer strings may contain **leading zeros** (`"007"` vs `"12"`) or a **minus sign** (`"-10"` vs `"-9"`). Clean them in two tiny steps before comparing lengths:
1. Write a helper `stripZeros(string s)`: find the first index `i` where `s[i] != '0'`. If none exists, return `"0"`. Otherwise return `s.substr(i)`.
2. Handle signs first:
   - Negative `<` non-negative is always `true` (after normalising `"-0"` to `"0"`!).
   - Both non-negative: compare `stripZeros(a)` vs `stripZeros(b)` by length first, then `<`.
   - Both negative: strip `'-'` from both, strip zeros, and **flip** the comparison (`numericLess(absB, absA)`).

Check all four tricky pairs:
- `"007"` vs `"12"` → `"7"` (len 1) vs `"12"` (len 2) → `"007" < "12"` (`true`).
- `"000"` vs `"0"` → `"0"` vs `"0"` → equal (`false` for `<`).
- `"-10"` vs `"-9"` → flips `"9" < "10"` → `"-10" < "-9"` (`true`).
- `"-0"` vs `"0"` → both normalise to `"0"` → equal!

### Sorting strings by custom rule: shortest first, then alphabetical

Sometimes a statement says: *"sort words by length ascending, breaking ties alphabetically."* Notice that **exact same** two-line comparator (`numericLess`!) solves it directly!
- Compare `a.size() != b.size()` first → shorter word wins.
- On equal length, fall back to `a < b` → dictionary order wins.
- Always pass `const string& a, const string& b` into `sort` so zero copies happen across `n log n` comparisons!

### Subtle test: `"ab" == "ab\0"` (embedded null bytes)

Unlike C-strings (which stop at the first `'\0'`), `std::string` stores its exact `.size()` and compares **all** bytes including embedded `'\0'`. So two `std::string`s are equal if and only if they have the same length and match at every index `0..n-1`.

### Sorting a list of strings

`CP4-1` §1.5 task 4 [[book:CP4-1:62|(CP4-1, p. 32)]] tokenises a sentence into `vector<string> tokens` and calls `sort(tokens.begin(), tokens.end())` to sort them into dictionary order. The smallest word sits at `tokens[0]`!

Keep an eye on **time cost** when sorting `n` strings of length `L`:
- Each comparison takes up to `O(L)` time.
- Sorting takes `O(n * L * log n)` in the worst case (when many strings share long prefixes).
- For `n = 10^4` short words (`L = 10`), that is effortless (`~10^6` ops).

> [!why] Why length-first + `<` equals exact numeric order (no leading zeros)
> Take two non-negative integers `A` and `B` written in base 10 with no leading zeros.
>
> - If `A` has fewer digits than `B` (say $d_A < d_B$), then $A \le 10^{d_A} - 1 < 10^{d_A} \le 10^{d_B - 1} \le B$. So $A < B$ always!
> - If `A` and `B` have the **same** digit count $d$, let position $i$ be the **leftmost** digit where they differ. Every higher place value matches, so the digit at position $i$ carries weight $10^{d - 1 - i}$, which is strictly larger than the maximum possible sum of all remaining lower digits ($10^{d - 1 - i} - 1$).
> - Therefore, the smaller ASCII digit (`'0'..'9'` sit in ascending order `48..57`!) strictly gives the smaller integer!

### What it costs

| Comparison | Worst-case time | Best-case time |
|---|---|---:|
| `a == b` | `O(n)` (checks `size()` first!) | `O(1)` when lengths differ |
| `a < b` | `O(min(|a|, |b|))` | `O(1)` when first chars differ |
| `numericLess(a, b)` | `O(|a|)` | `O(1)` when lengths differ |

Notice `a == b` is **instant** whenever `a.size() != b.size()` — it returns `false` without reading a single character!

### Watch out: `std::string::compare()` returns `0` for EQUAL!

Avoid using `a.compare(b)` directly inside `if` statements unless you remember C's `strcmp` convention:
- `a.compare(b) < 0` means `a < b`.
- `a.compare(b) == 0` means `a == b` (falsey in `if (a.compare(b))`!!).
- `a.compare(b) > 0` means `a > b`.

Plain `a < b` and `a == b` are far clearer and impossible to invert by mistake!

### Finding the lexicographically smallest or largest string in a list

Given `vector<string> words` (non-empty), find the dictionary-first word in one linear pass (`O(total chars)`):
1. Start `int bestIdx = 0;` (storing the **index** avoids copying the winning string on every update!).
2. For `int i = 1; i < (int)words.size(); i++`, check `if (words[i] < words[bestIdx]) bestIdx = i;`.
3. Print `words[bestIdx]`.

Notice why storing `bestIdx` beats `string best = words[0];`: if `words` holds `10^5` strings in descending order, copying `best = words[i]` repeatedly can still allocate memory, while updating `int bestIdx = i;` copies **4 bytes**!

### Checking exact equality vs prefix equality vs subsequence

Three English phrases sound similar and mean completely different code:
- **Equal (**`a == b`**):** same length, every index matches (`"abc" == "abc"`).
- **Prefix (**`a.starts_with(b)`**):** `b` sits right at index `0` of `a` (`"abc"` starts with `"ab"`).
- **Substring (**`a.find(b) != string::npos`**):** `b` appears contiguously anywhere inside `a` (`"abc"` contains `"bc"`).
- **Subsequence:** characters of `b` appear in order inside `a` (possibly with gaps, `"ac"` in `"abc"` — solved by one greedy pointer pass!).

Always confirm which of the four the statement asks for before writing your comparison!

### Comparing fixed-width strings (dates and times!)

Notice one wonderful bonus of lexicographical order: `YYYY-MM-DD` **dates and** `HH:MM:SS` **times** compare **identically** as strings and chronologically! `"2026-01-09" < "2026-01-10"` and `"08:05" < "12:00"` both work directly with `<` — as long as every field is **zero-padded** to the exact same width (`"09"`, never `"9"`!).

### Finding the common prefix of two strings (`O(min)`)

Many string tasks ask for the **longest common prefix (LCP)** of `a` and `b`:
1. Compute `int limit = (int)min(a.size(), b.size());`.
2. Advance `int k = 0; while (k < limit && a[k] == b[k]) k++;`.
3. The longest common prefix is `a.substr(0, k)` (length `k`).

Check `"flower"` and `"flow"`: `k` stops at `4`, returning `"flow"`. Check `"dog"` and `"racecar"`: `k` stops at `0`, returning `""`. Notice `a < b` right after computing `k` reduces to **one check**: if `k == limit`, compare `a.size() < b.size()`; else compare `a[k] < b[k]`!

### Sorting words ignoring leading zeros or case

Whenever a custom rule transforms a string (`stripZeros`, `toLowerAll`), remember **two speed tips**:
- For **small** `n` (`<= 10^4`): computing the helper inside the comparator is short and clean.
- For **large** `n` (`>= 10^5`): precompute the key once per word. Store `pair<string, string>` = `{key, original}` and sort that vector. Each transform runs `n` times instead of `n log n` times! Zero extra heap allocations happen during `sort`.

### Subtle rule: strict weak ordering for `sort` comparators

Any comparator passed to `std::sort` must return `false` when `a` and `b` are equal (`cmp(x, x) == false`). Use strict `<`, never `<=`! Writing `return a.size() <= b.size();` crashes `std::sort` with out-of-bounds memory corruption on equal-length words. (Full comparator rules arrive in `LNG-15`.)

### Comparing prefixes with `compare()` safely

Sometimes you want to compare `s[i..i+m-1]` against `t` without copying a substring (`s.substr(i, m)`). Use `s.compare(i, m, t) == 0`! Zero bytes allocated, `O(m)` time, and safe even inside a tight loop.

### Quick check: tie-breaking rules when sorting strings

Contest statements describe sorting strings in three common ways:
- **"Alphabetical / lexicographical order":** default `sort(v.begin(), v.end())`.
- **"By length, then alphabetical":** check `a.size() != b.size()` first, then `a < b`.
- **"By frequency descending, then alphabetical":** compare `freqA != freqB` with `>`, then `a < b` with `<`.

Always state the tie-breaker explicitly inside your comparator so equal-length words stay predictable! Remember to test equal words (`a == b`) in your head and confirm your comparator returns `false` on both `(a, b)` and `(b, a)`.

### Where the picture breaks

- **Real dictionaries ignore capital letters ("apple" comes before "Zebra").** C++ `<` compares raw ASCII codes, putting **all** uppercase letters (`'A'..'Z'`, `65..90`) before **every** lowercase letter (`'a'..'z'`, `97..122`)!
- **People read** `"9"` **and** `"10"` **as numbers immediately.** C++ compares `'9'` against `'1'` unless you check `.size()` first.
- **In a dictionary,** `"é"` **sits next to** `"e"`. In ASCII/UTF-8, non-ASCII bytes are `> 127` and sort after `'z'` (or negative under signed `char`!).

### Seven small failures

> [!watch] Using `<` directly on numeric strings (`"9" > "10"`)
> In `num-cmp-bug.cpp`, `"9"` beat `"10"`. Check `a.size() != b.size()` first (after stripping leading zeros).

> [!watch] Assuming `"apple" < "Zebra"` in ASCII
> `'Z'` (`90`) is strictly less than `'a'` (`97`), so `"Zebra" < "apple"` is `true`! Lowercase both copies for case-insensitive ordering.

> [!watch] Writing `if (a.compare(b))` thinking it means `a == b`
> `compare()` returns `0` when equal (just like `strcmp`). Use `if (a == b)`.

> [!watch] Forgetting leading zeros in numeric string comparison
> `"009"` has length `3 > 2 = "10".size()`, wrongly beating `"10"`! Strip leading zeros (keeping `"0"` for zero) before comparing lengths.

> [!watch] Forgetting negative signs in numeric string comparison
> `"-10"` is smaller than `"-9"`, the **opposite** of unsigned comparison! Handle signs before length.

> [!watch] Writing `if ("abc" == "abc")` on two raw literals
> Compares pointer addresses, not text (compilers may merge or separate them). Make at least one side `std::string`.

> [!watch] Passing `string a, string b` by value into a `sort` comparator
> Copies both strings on every single comparison inside `sort` (`O(n * L * log n)` allocations → TLE!). Always write `const string& a, const string& b`!

### Check yourself

**1. Evaluate each comparison in C++ (ASCII order):**
- (a) `"ab" < "abc"`
- (b) `"apple" < "apricot"`
- (c) `"Zebra" < "apple"`
- (d) `"9" < "10"`

<details class="answer">
<summary>Check first mismatch, then prefix rule, then ASCII codes</summary>

(a) `true` (shorter prefix). (b) `true` (`'p' < 'r'`). (c) `true` (`'Z' = 90 < 'a' = 97`). (d) `false` (`'9' = 57 > '1' = 49`)!

</details>

**2. Fix** `"00042"` **vs** `"100"` **using** `numericLess`**. What step is missing from** `snippets.cpp`?

<details class="answer">
<summary>Compare lengths before and after stripping leading `'0'`s</summary>

Strip leading zeros first (leaving `"0"` if all digits were zero): `"00042"` → `"42"` (len `2`), `"100"` (len `3`). Now `2 < 3`, so `"42" < "100"` (`true`).

</details>

**3. What does** `string("cat").compare("cat")` **return?**

<details class="answer">
<summary>Recall the `strcmp` return convention</summary>

`0`, which means equal. Inside an `if`, write `==` instead, because `0` counts as false.

</details>

**4. Why must a custom comparator for** `sort(v.begin(), v.end(), cmp)` **take** `const string& a, const string& b` **instead of** `string a, string b`?

<details class="answer">
<summary>Think about how many times `sort` calls `cmp`</summary>

`sort` calls `cmp` roughly `n log n` times. Passing by value copies both strings on every comparison; `const string&` passes two 8-byte addresses in `O(1)`.

</details>

**5. Compare** `"-2"` **and** `"-10"` **as integers using string helpers. Which is smaller?**

<details class="answer">
<summary>Remember negative magnitude flips the order</summary>

`"-10"` is strictly smaller than `"-2"`. When both start with `'-'`, flip the result of `numericLess(b_abs, a_abs)`.

</details>

**6. How fast is** `a == b` **when** `a` **has length** `100,000` **and** `b` **has length** `99,999`?

<details class="answer">
<summary>Ask what `operator==` checks first</summary>

`O(1)`! It checks `a.size() == b.size()` first and immediately returns `false` without scanning any characters.

</details>

### Change one thing

Suppose you want to **sort** a `vector<string> words` **case-insensitively** (while keeping each word's original capitalisation when printed). How do you keep it fast?

Pass `const string& a, const string& b` to your comparator, loop `i = 0..min(a.size(), b.size()) - 1` comparing `tolower((unsigned char)a[i])` vs `tolower((unsigned char)b[i])` without allocating lowercase copies, and return `a.size() < b.size()` on a prefix tie! (Notice zero heap allocations per comparison!)
