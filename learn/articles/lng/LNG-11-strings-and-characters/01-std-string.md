---
id: LNG-11.01
title: "std::string"
level: L1
hard: false
prereqs: ["LNG-10.01", "LNG-09.02"]
cues: ["std::string", "string indexing", "s.size()", "unsigned underflow", "s.front()", "s.back()", "empty()", "push_back", "pop_back", "single vs double quotes", "string mutation"]
---

> [!story] How many neighbours does an empty word have?
> A program checks adjacent characters with `for (int i = 0; i < s.size() - 1; i++)`. On `"hello"` the upper bound is 4. On an empty string you expect −1, so the loop should stop immediately. Try to predict what the comparison actually sees when the length is unsigned.

In C++, `std::string` stores a resizable sequence of `char` values (`PAPS` §3.8 [[book:PAPS:76|(PAPS, p. 64)]]). Think of it as a specialised `vector<char>` ([[LNG-10.01]]) built specifically for text. You can read and overwrite `s[i]`, ask for its length `s.size()`, append with `push_back` or `+=`, and compare whole words with `==` and `<`.

Yet beginners hit three sharp surprises right away. First, `s.size()` is **unsigned** `size_t`, so subtracting `1` from `0` wraps around to a huge number. Second, single quotes `'a'` mean one `char`, while double quotes `"a"` mean a string literal (`const char[2]`). Third, copying a big `string` into a function costs `O(n)` unless you pass `const string&` ([[LNG-09.02]]).

### The picture

> [!picture] Letter beads on a stretchy necklace
> Imagine spelling a word using square wooden beads threaded onto an elastic cord. Each bead sits at a numbered slot starting at `0`. You can swap any bead for a new letter (`s[2] = 'x'`), snap a new bead onto the right end (`push_back`), or pull the last bead off (`pop_back`).
>
> | On the necklace | In `std::string` |
> |---|---|
> | One wooden letter bead | One `char` element (`'s'`) |
> | Slot numbers starting at `0` | Valid indices `0` through `s.size() - 1` |
> | First and last beads | `s.front()` and `s.back()` (only when `!s.empty()`) |
> | Counting beads on the cord | `s.size()` or `s.length()` (returns unsigned `size_t`!) |
> | Checking whether the cord is bare | `s.empty()` (returns `true` when size is `0`) |
> | Snapping one bead onto the right | `s.push_back('!')` or `s += '!'` |
> | Dropping the rightmost bead | `s.pop_back()` (only when `!s.empty()`) |
> | Reaching past the last bead | Out-of-bounds undefined behaviour! |

![Row of six character boxes indexed 0 to 5 holding s, u, m, m, i, t with s.size() = 6 and valid indices 0..5.](img/string.svg)

Look at `img/string.svg`. For `"summit"`, valid indices run `0` through `5`. Index `6` (`s.size()`) sits **outside** the word!

### Core operations you use every day

Save `int n = (int)s.size();` right away whenever you do arithmetic with the length:

{{code: LNG-11/snippets.cpp region=stringbasics}}

Here is the pocket reference of everyday `std::string` operations:

| Operation | What it does | Time cost | Safety rule |
|---|---|---:|---|
| `string s;` | Empty string `""` | `O(1)` | `s.empty()` is `true` |
| `string s(n, 'x');` | String of `n` copies of `'x'` | `O(n)` | Use single quotes `'x'`, never `"x"` |
| `s.size()` / `s.length()` | Character count | `O(1)` | Cast `(int)s.size()` before subtracting |
| `s.empty()` | `true` if length is `0` | `O(1)` | Check before `front()`, `back()`, `pop_back()` |
| `s[i]` | Read or edit character `i` | `O(1)` | `0 <= i < n` (use `.at(i)` for throwing check) |
| `s.front()` / `s.back()` | First / last character | `O(1)` | UB if string is empty! |
| `s.push_back(c)` | Append one `char` `c` | Amortised `O(1)` | Pass a `char` (`'a'`), not `"a"` |
| `s.pop_back()` | Remove last `char` | `O(1)` | UB if string is empty! |
| `s.clear()` | Empty the string to `""` | `O(1)` | Reuses buffer capacity |
| `s.reserve(n)` | Pre-allocate space for `n` chars | `O(n)` | Prevents repeated grows in loops |

### Single quotes vs double quotes

Never mix `'a'` and `"a"` in C++:
- `'a'` is a `char` — a single 1-byte integer holding ASCII code `97`.
- `"a"` is a **string literal** — an array of 2 bytes: `'a'` followed by a hidden null byte `'\0'`.

Watch what breaks when you confuse them:
- `if (s[0] == "a")` **fails to compile**! `s[0]` is `char`, `"a"` is `const char*`. Write `s[0] == 'a'`.
- `string s(5, "x")` **fails to compile**! Write `string s(5, 'x')`.
- `s.push_back("a")` **fails to compile**! Write `s.push_back('a')` or `s += "a"`.
- `string s = "hello";` works because constructing a `string` expects double quotes.

### Mutability and Short-String Optimisation (SSO)

Unlike Python or Java, C++ `std::string` is **mutable** (`TOUR` §10.2). Writing `s[0] = 'S';` edits the first character straight in place in `O(1)` time without allocating a new string.

Modern compilers also use **Short-String Optimisation (SSO)** (`TOUR` §10.2.1). Strings up to roughly `15` characters (on 64-bit GCC libstdc++) fit right inside the `string` object itself on the stack — **zero heap allocation!** Longer strings automatically switch to a resizable heap buffer. You do not need to manage memory at all.

### Checking `c_str()` and empty-string safety

Occasionally you pass a `std::string` to C-style APIs like `printf("%s\n", s.c_str())` (`TOUR` §10.2). `s.c_str()` returns a read-only pointer to the characters ending with `'\0'`. Remember two rules:
1. Never call `s.c_str()` inside `printf` without `%s` (if `s` contains `%`, `printf(s.c_str())` crashes!).
2. Prefer `cout << s << '\n';` — it handles embedded `'\0'` bytes and needs zero format specifiers!

> [!why] Put the second index in the loop condition
> The loop needs two characters. Call the right one i and the left one i − 1.
>
> - Start with `size_t i = 1`. Continue while `i < s.size()`. Compare `s[i - 1]` with `s[i]`.
> - For lengths 0 and 1, the first test fails. There is no pair. For length 2, it succeeds once and compares positions 0 and 1.
> - The original test subtracts one from an unsigned zero. On a 64-bit size type this wraps to 18,446,744,073,709,551,615. The loop enters and tries to read `s[1]` even though the string is empty.
> - That access has undefined behaviour. A crash is one possible symptom. Seeing a plausible answer is another.
> The revised condition expresses the requirement directly. Only enter when the second character exists ([[LNG-08.05]]).

### What `string` is worth in contest code

- **String vs** `char[]`: unless a rare problem demands ultra-low C tricks, always prefer `std::string` over raw `char s[1000]` arrays. `std::string` resizes automatically, knows its own length in `O(1)`, and avoids fixed-buffer overflows!
- **Passing to functions:** always pass `const string& s` for read-only helpers, or `string& s` to modify in place ([[LNG-09.02]]). Returning a local `string` by value is fast thanks to move semantics (`TOUR` §10.2).
- **Space cost:** one character uses `1` byte. A string of length `10^6` occupies roughly `1 MB` — tiny next to typical `256 MB` contest limits.

### Example 1 · Checking adjacent equal characters safely

**The task.** Read a word `s` (length `0` to `200,000`). Count how many adjacent pairs `(i, i + 1)` hold the same character. For example, `"aabbba"` has equal pairs at indices `0`, `2`, and `3` (total `3`).

{{code: LNG-11/snippets.cpp region=adjequal}}

Walk through the three boundary cases right away:
- `s = ""` (`n = 0`): `0 + 1 < 0` is false. The loop runs `0` times and returns `0`.
- `s = "z"` (`n = 1`): `0 + 1 < 1` is false. The loop runs `0` times and returns `0`.
- `s = "aaa"` (`n = 3`): checks `(0, 1)` and `(1, 2)`. Returns `2`.

Every boundary works without an extra `if (s.empty())` guard because `i + 1 < n` stops cleanly!

### Example 2 · Removing the last `k` characters without underflow

**The task.** Given a string `s` and an integer `k` (`-5 <= k <= 10^5`), remove the last `k` characters from `s`. If `k <= 0`, change nothing. If `k >= s.size()`, leave `s` empty (`""`).

{{code: LNG-11/snippets.cpp region=trimk}}

Notice the two clean guards before `s.resize(...)`:
- `if (k <= 0) return;` ignores zero or negative `k`.
- `if (k >= (int)s.size()) s.clear();` prevents `s.size() - k` from wrapping below zero into a massive unsigned allocation!
- Trace `dropLastK("hello", 2)` → `"hel"`. Trace `dropLastK("hello", 10)` → `""`.

### Understanding `size()`, `capacity()`, `resize()`, and `clear()`

Beginners often confuse `size()` with `capacity()`. Keep them cleanly separate:
- `s.size()` is how many characters currently belong to your word.
- `s.capacity()` is how many characters fit in the current memory buffer before `std::string` must allocate a bigger block.
- `s.clear()` leaves an empty string. Implementations commonly keep the allocation, but the previous characters are gone. If you need the first character of the next case, read that case before calling `s.front()`.
- `s.resize(m)` shrinks `s` if `m < size()`, or pads the end with `'\0'` if `m > size()`. Always pass a fill char `s.resize(m, '.')` when growing!
- `s.assign(m, 'x')` replaces the whole string with `m` copies of `'x'`.

### How `std::string` compares to `vector<char>`

Both hold contiguous bytes in memory and share `[]`, `size()`, `empty()`, `front()`, `back()`, `push_back()`, `pop_back()`, `clear()`, and `reserve()`. `std::string` adds text tools that `vector<char>` lacks: `cin >> s`, `cout << s`, `getline`, `+=` on text literals, `substr`, `find`, and dictionary comparison with `<` and `==`. Whenever your data is text, choose `std::string`.

### A quick note on `s[i]` vs `s.at(i)`

- `s[i]` is **fast** (`O(1)`, zero extra branch) and performs no bounds check. Out-of-range access is undefined behaviour in release builds (caught locally by `-D_GLIBCXX_DEBUG`, [[LNG-01.05]]).
- `s.at(i)` checks `0 <= i < s.size()` at runtime and throws `std::out_of_range` if out of bounds. Keep `s[i]` in contest code and run local tests under `_GLIBCXX_DEBUG`.

### Common `std::string` initialisation patterns

Know all four safe ways to construct a `std::string` on contest day:
- `string empty;` — starts at `""`, length `0`.
- `string word = "summit";` — copies a literal (`size() == 6`).
- `string dots(n, '.');` — builds `n` copies of `'.'` in `O(n)` (for example, initializing a blank canvas row of width `W`).
- `string copy = word;` — makes an independent deep copy. Editing `copy[0]` never touches `word`!

Watch one classic trap when constructing with digits:
- `string a(5, '0');` gives `"00000"`.
- `string b(5, 48);` also gives `"00000"` because ASCII `48` is `'0'`.
- `string c(5, '0' + 3);` gives `"33333"`.
- `string d = "0"; d.reserve(100000);` keeps `d.size() == 1` while reserving space — unlike `d.resize(100000)`, which fills `d` with `99,999` extra `'\0'` bytes!

### Iterating cleanly: index loop vs range-for

Pick the loop style that matches what you need:
- Need the index `i` (comparing neighbours, printing positions, checking boundaries)? Use `int n = (int)s.size(); for (int i = 0; i < n; i++)`.
- Reading every character only? Use `for (char c : s)` — clean and impossible to go out of bounds!
- Modifying every character in place? Use `for (char& c : s)` — without `&`, edits touch only a disposable copy!

### Checking empty strings and `pop_back` in stack-style problems

A `std::string` doubles as a lightning-fast **character stack** (useful for matching brackets or deleting adjacent duplicates!):
- Push: `stk.push_back(c);` (amortised `O(1)`).
- Inspect top: `stk.back()` — **always** guard `!stk.empty()` first!
- Pop: `stk.pop_back();` — **always** guard `!stk.empty()` first!
- Print answer: `cout << stk << '\n';` — zero conversion needed!

### Where the picture breaks

- **Wooden beads stay visible if you drop a string on the floor.** In C++, reading `s[n]` or calling `s.back()` on `""` silently reads garbage memory in release builds. Always compile locally with `-D_GLIBCXX_DEBUG` ([[LNG-01.05]]).
- **On a real necklace, inserting a bead in the middle feels easy.** In `std::string`, inserting or erasing near index `0` shifts every later character right or left — costing `O(n)` time! Appending or popping at the **back** (`push_back` / `pop_back`) is `O(1)`.
- **Wooden letters never flip into numbers.** In C++, every `char` **is** a small integer (ASCII code — [[LNG-11.03]]).

### Seven small failures

> [!watch] Writing `i < s.size() - 1` when `s` can be empty
> An empty string has unsigned size zero. Subtracting one wraps. Start the second index at 1 and test it directly against the size.

> [!watch] Comparing `s[0] == "a"` with double quotes
> Double quotes create a C-string pointer, not a `char`. Always use single quotes `'a'` for single characters.

> [!watch] Calling `s.front()`, `s.back()`, or `s.pop_back()` on an empty string
> All three are undefined behaviour when `s.empty()` is true. Guard with `if (!s.empty())` first.

> [!watch] Passing `string s` by value inside a query loop
> Copying 100,000 characters on each of 100,000 calls moves ten billion characters. A read-only helper can take `const string&` instead.

> [!watch] Calling `s.erase(0, 1)` in a loop from the front
> Erasing index `0` shifts the entire remaining string left, turning a loop into `O(n^2)` TLE. Build a new string forward with `+=` or keep a `start` index!

> [!watch] Writing `string s = 'a';` (single quotes at initialisation)
> `std::string` has no constructor taking a lone `char`! Use `string s(1, 'a');` or `string s = "a";`.

> [!watch] Expecting `s[s.size()]` to be safe in all loops
> For a C++20 string, reading `s[s.size()]` gives the null terminator. It is outside the text. Writing a nonzero character there is undefined, as is reading farther ahead. Use `push_back` to extend the string.

### Check yourself

**1. For** `string s = "summit";`, **what are** `s.size()`, `s[0]`, `s.front()`, `s.back()`, **and** `s[5]`?

<details class="answer">
<summary>Count characters starting from index `0`</summary>

`s.size()` is `6`. `s[0]` and `s.front()` are both `'s'`. `s.back()` and `s[5]` are both `'t'`.

</details>

**2. Why does the adjacent-pair loop enter on an empty string?** Consider `for (int i = 0; i < s.size() - 1; i++)`.

<details class="answer">
<summary>Remember the return type of `s.size()`</summary>

The unsigned bound wraps to the largest value of its type. The very first comparison of adjacent characters tries to read index 1, which is past even the terminator.

</details>

**3. Fix each broken line:**
- (a) `if (s[0] == "A")`
- (b) `string line = 'x';`
- (c) `s.push_back("!");`

<details class="answer">
<summary>Match single quotes for `char`, double quotes for `string`</summary>

(a) `if (s[0] == 'A')`. (b) `string line(1, 'x');` or `string line = "x";`. (c) `s.push_back('!');` or `s += "!";`.

</details>

**4. Why is** `string(100000, 'a')` **fast, whereas calling** `s.insert(s.begin(), 'a')` `100000` **times is slow?**

<details class="answer">
<summary>Think about shifting existing characters in memory</summary>

`string(100000, 'a')` allocates once and writes `100,000` chars (`O(n)`). Inserting at the front shifts every existing char right on every step: `1 + 2 + ... + n ≈ 5 * 10^9` moves (`O(n^2)` TLE)!

</details>

**5. You write** `for (char c : s) { c = 'X'; }` **expecting to overwrite every letter in** `s`. **What does** `s` **contain afterward?**

<details class="answer">
<summary>Is `c` a copy or a reference to `s[i]`?</summary>

`s` is completely unchanged! Without `&`, `c` is a disposable copy. Write `for (char& c : s) c = 'X';` ([[LNG-09.02]]).

</details>

**6. How many bytes does a string of length** `200,000` **take in memory, and does SSO store it on the stack?**

<details class="answer">
<summary>Compare `200,000` against SSO's ~15-character limit</summary>

Roughly `200 KB` (`1` byte per character). It far exceeds SSO's ~15-char inline buffer, so `std::string` stores the characters on the heap automatically.

</details>

### Change one thing

Suppose you need to **remove** the last `k` characters of `s` safely (even if `k >= s.size()`, leaving `""`). What is the cleanest 1-line check?

Write `if (k >= (int)s.size()) s.clear(); else s.resize(s.size() - k);`! (Even simpler than looping `pop_back()` `k` times — and guarded against unsigned underflow when `k > s.size()`!)
