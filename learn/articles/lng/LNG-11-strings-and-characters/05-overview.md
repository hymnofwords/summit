---
id: LNG-11.05
title: "Joining strings with +="
level: L1
hard: false
prereqs: ["LNG-11.04"]
cues: ["+=", "s = s + c O(n^2)", "amortised O(1)", "push_back", "reserve", "building strings in loops", "concatenation TLE"]
---

> [!story] How many times do you copy the first letter?
> A filter keeps the letters in a string of 200,000 characters. Compare `out = out + ch;` with `out += ch;`. Both give the same word. Suppose every character is a letter. When the last one arrives, why should we have to copy the previous 199,999 all over again?

Count the characters in each new result. With `s = s + ch;`, the first letter appears in every successive result. With spare capacity, `s += ch;` leaves the first letter in place. That difference grows with the length of the output.

### The picture

> [!picture] Adding a brick onto a wall vs rebuilding the whole wall
> Imagine building a long brick wall one brick at a time:
> - `out += ch;` places one new brick onto the **right end** of the wall you already built. One brick, one step.
> - `out = out + ch;` knocks down your entire wall, builds a brand-new wall copy with all previous bricks **plus** the new brick, and throws the old wall away! By brick `200,000`, you have carried `20,000,000,000` **bricks**!
>
> | At the building site | In C++ | Work on step `k` | Total for `n` steps |
> |---|---|---:|---:|
> | Laying one brick on the end | `out += ch;` or `out.push_back(ch);` | Amortised `O(1)` | `O(n)` |
> | Rebuilding the entire wall | `out = out + ch;` | `O(k)` full copy! | `O(n^2)` |
> | Ordering enough space up front | `out.reserve(n);` | One allocation | Zero reallocations |

![Building ABCD creates prefixes of lengths 1, 2, 3 and 4. Appending with spare capacity adds one letter per step.](img/append.svg)

The important size is the number of characters you keep. If only one letter survives the filter, there is no long prefix to copy. A line made entirely of letters exposes the difference.

### Example 1 · Filtering letters cleanly in `O(n)`

Use `out.reserve(s.size());` (optional speed polish) and `out += ch;`:

{{code: LNG-11/snippets.cpp region=filteralpha}}

And compare the tiny demo `append-fast.cpp`:

{{code: LNG-11/append-fast.cpp region=append}}

{{trace: LNG-11/append-fast.run.md}}

Notice what `out +=` accepts on the right-hand side:
- One `char`: `out += '!';` (fast, amortised `O(1)`).
- A C-string literal: `out += "abc";` (appends `3` chars in `O(3)`).
- Another `std::string`: `out += other;` (appends `other.size()` chars in `O(other.size())`).

Contrast `push_back`: `out.push_back('!');` accepts **only** a single `char` (never `"abc"` or another `string`). Both `out += ch;` and `out.push_back(ch);` run at the exact same speed.

### Combining two strings once (outside a loop)

Outside a loop — say joining `first + " " + last` once — `+` is perfectly fine (`TOUR` §10.2)! Check the exact types allowed by `+`:
- `string + string` → **OK**
- `string + "literal"` → **OK**
- `"literal" + string` → **OK**
- `string + 'c'` → **OK**
- `"hello" + "world"` → **compile error!** Neither side is a `std::string` (both are raw `const char*` pointers!).
- `"hello" + 5` → **BUG (pointer arithmetic, NOT** `"hello5"`**!)** Unlike Java/Python, C++ treats `"hello" + 5` as shifting a pointer 5 bytes forward! (`PAPS` §3.8.1 [[book:PAPS:76|(PAPS, p. 64)]]). To append a number, write `s + to_string(5)` ([[LNG-11.09]]).

> [!why] Why `out += ch;` is amortised `O(1)` even when the buffer fills up
> You might wonder: *"Doesn't `out` have to copy all its characters whenever it runs out of space?"* It may need to copy them, but the new buffer usually has room for many more characters. To see why that helps, suppose capacity doubles each time, as in the model from [[LNG-10.02]]. The exact growth factor depends on the implementation.
>
> - For an illustrative starting capacity of 16, a doubling buffer copies 16 old characters when adding character 17, then 32 when adding character 33.
> - Stop at 40 letters. Those two growths copied 48 old characters. The other 40 writes placed the new letters.
> - In general the old lengths form a geometric sum below twice the final nonzero length. Including the new writes still gives linear work.
> - Building a fresh prefix every time produces lengths from 1 to n. Their sum is `n(n + 1) / 2`. Doubling n roughly quadruples that work.

### How much text gets written?

| Letters kept | Total length of fresh prefixes | New letters appended | Old letters moved if capacity doubles |
|---:|---:|---:|---:|
| 100 | 5,050 | 100 | 112 |
| 5,000 | 12,502,500 | 5,000 | 8,176 |
| 50,000 | 1,250,025,000 | 50,000 | 65,520 |
| 200,000 | 20,000,100,000 | 200,000 | 262,128 |

The last column starts at capacity 16 and counts only old characters copied during growth. These are calculated counts for the model. The standard library can use a different starting capacity and growth factor.

Prepending with `out = ch + out;` also builds a new string every time. To build the answer backwards, append each character and reverse the finished string once. The reverse adds one linear pass.

### Watch for string `+` hidden inside `cout` or helper calls

Even without `=`, writing `out = out + "a" + "b";` or building a huge chain inside a loop creates temporary strings. Compare:
- **Slow inside loop:** `ans = ans + t;` (copies all of `ans` every round).
- **Fast inside loop:** `ans += t;` (moves only `t.size()` characters into the end of `ans`!).
- **Fastest when only printing:** do not concatenate into `ans` at all — just stream `cout << piece;` directly into the output buffer ([[LNG-03.02]])!

### What it costs

Appending `n` characters with `+=` takes `O(n)` **total time** and `O(n)` **memory** (at most `2n` bytes before final size). Adding `out.reserve(n);` up front avoids even the doubling reallocations — helpful when `n = 10^6` and memory/time limits are tight.

### A subtle bug with `+=` on `int`!

Because `char` is an integer, C++ **allows** `s += 65;` — and appends ASCII character `65` (`'A'`), **not** the two characters `"65"`! Always write `s += to_string(65);` when you want digits of a number.

### Example 2 · Joining many words cleanly with a separator

**The task.** Given a `vector<string> parts` and a separator `sep` (such as `", "`), join them into one string with **no trailing separator**. Total output length can reach `10^6`.

{{code: LNG-11/snippets.cpp region=joinwords}}

Walk through the two smart lines in `joinWith`:
- Pre-computing `est` and calling `out.reserve(est);` allocates the final buffer **once**, preventing every mid-loop doubling copy.
- Checking `if (i > 0) out += sep;` inserts the separator strictly **between** items, never after the last item (`{"red", "green", "blue"}` → `"red, green, blue"`).
- On an empty vector (`parts.empty()`), the loop runs `0` times and cleanly returns `""`.

### Capacity growth: watching doubling happen

Suppose you start with an empty `string s;` and append `100` characters one by one with `s += 'a';`. Typical 64-bit GCC libstdc++ grows capacity roughly like this:

| Length `s.size()` | Approx. `s.capacity()` | Reallocated? |
|---:|---:|---|
| `0 .. 15` | `15` (SSO inline buffer) | No (stack!) |
| `16` | `30` (first heap buffer) | Yes (copies `15` chars) |
| `31` | `60` | Yes (copies `30` chars) |
| `61` | `120` | Yes (copies `60` chars) |
| `100` | `120` | No (`20` spare slots left) |

Across `100` appends, only **three** heap allocations happen! Across `200,000` appends, fewer than **15** reallocations happen! Compare that to `s = s + 'a';`, which executes `200,000` **allocations** and copies `20,000,000,000` characters.

### Comparing all four ways to build a string

| Method | Appends | Best for |
|---|---|---|
| `s += c;` or `s.push_back(c);` | `O(n)` total | Building forward char by char |
| `s += piece;` | `O(total)` | Appending whole words or separators |
| `s.append(k, 'x');` | `O(k)` | Adding `k` copies of `'x'` at once |
| `cout << piece;` directly | `O(total)`, `O(1)` RAM | When you only print and never inspect `s` |

Notice `s.append(k, 'x');` (or `s += string(k, 'x');`) avoids even writing a tiny inner `for` loop when repeating one character `k` times!

### Note on `out += out` (self-append)

Self-append is valid. Starting from `"ab"`, one `s += s;` produces `"abab"`. Starting from one byte, 30 doublings require 1 GiB just for the resulting characters.

### Building a repeated pattern without `O(n^2)` surprises

Suppose you want `k` copies of `"ab"` (`k = 100,000`, final length `200,000`).
- `string s; for (int i = 0; i < k; i++) s = s + "ab";` builds results of lengths 2, 4, …, 200,000. Their lengths sum to `k(k+1) = 10,000,100,000`.
- `string s; s.reserve(2 * k); for (int i = 0; i < k; i++) s += "ab";` appends 200,000 characters with space reserved for all of them.
- If only the output matters, `for (int i = 0; i < k; i++) cout << "ab";` uses constant extra space. It still makes 100,000 output calls.

### Appending into `string` inside a nested loop (check total output size!)

Whenever an outer loop runs `n` times and appends inside an inner loop, check the **total** characters appended across the whole run ([[LNG-08.02]]):
- If the statement bounds `sum of |s| <= 10^6`, then `out += s;` finishes effortlessly in a few milliseconds (`O(sum)`).
- Appending 100,000 bytes 100,000 times requires 10 billion bytes for the final string. Check the memory and output limits before choosing a construction method.

### Using `shrink_to_fit()`? Almost never needed in contests

If a temporary string grew to `10^6` bytes and you then call `s.clear();`, it keeps its capacity ready for reuse. That saves heap allocations on later test cases. Calling `s.shrink_to_fit();` is useful only in rare tight-memory tasks where you hold thousands of strings after shrinking them.

### When to use `ostringstream` vs `s += ...`

Sometimes you build a mixed string containing words, ints, and decimals (like `"id=42,score=3.50"`).
- **For normal contest output:** stream straight to `cout << "id=" << id << ",score=" << fixed << setprecision(2) << score << '\n';`. Zero extra string needed!
- **When you need the formatted text in memory:** use `ostringstream oss;` and `oss << ...;`, then read `oss.str()`.
- **When appending characters or words in a tight loop:** plain `s += ch;` (with `s.reserve(n)`) is much faster than `ostringstream`!

### Removing the last few characters before appending more

Suppose you build a comma-separated list in `ans`:
- **Clean way (preferred):** check `if (i > 0) ans += ", "; ans += parts[i];`. Zero trailing comma ever appears.
- **Alternative:** always append `ans += parts[i]; ans += ", ";`, then pop twice at the end (`if (ans.size() >= 2) { ans.pop_back(); ans.pop_back(); }`).
Notice the `if (i > 0)` version is safer because it cannot forget to guard an empty list!

When writing a string-building helper, ask one fast question before submitting: *"Is `s = s + ...` hiding inside any loop?"* Changing that one line to `s += ...` prevents an entire class of hidden `O(n^2)` timeouts! And remember: `out.reserve(n);` is purely a speed hint — it never changes `out.size()` or the characters inside `out`, and it never forces you to know the exact final length in advance.

### Where the picture breaks

- **Adding bricks onto a real wall never runs out of land.** In C++, `std::string`'s buffer occasionally runs out of room and moves to a larger block — invalidating any pointer, iterator, or `string_view` pointing into the old buffer ([[LNG-11.10]]!).
- **You can nail a plank onto either end of a real fence equally fast.** In `std::string`, appending at the **back** (`+=`) is amortised `O(1)`, while prepending at the **front** (`ch + s`) is `O(n)`. Always build backward and reverse once!

### Seven small failures

> [!watch] Writing `out = out + ch;` inside a loop
> Rebuilding every prefix of length 1 through 50,000 produces 1,250,025,000 characters across all results. Use `out += ch;` or `out.push_back(ch);` to extend one string.

> [!watch] Writing `out = ch + out;` to build a string in reverse
> Prepending shifts every existing character right (`O(n^2)`). Append with `+=` and call `reverse(out.begin(), out.end());` once after the loop!

> [!watch] Writing `s += 42;` expecting `"42"`
> One character is added, `'*'`, since 42 is its ASCII code. The compiler accepts it, because an `int` can become a `char`. With `s += 7;` you do not even see anything on the screen. Use `s += to_string(42);`.

> [!watch] Writing `"hello" + "world"` with two string literals
> Fails to compile (`invalid operands of types 'const char[6]' and 'const char[6]'`). Wrap one as `string("hello") + "world"` or use `"hello"s + "world"`.

> [!watch] Writing `"hello" + 2` expecting `"hello2"`
> Pointer arithmetic shifts past `'h'` and `'e'`, giving `"llo"` (or UB if offset exceeds length)! Write `string("hello") + to_string(2)`.

> [!watch] Calling `s.push_back("ab")` with double quotes
> `push_back` accepts a single `char` only. Use `s += "ab";` for multi-character strings.

> [!watch] Holding an iterator or `string_view` across `s += ...`
> If `+=` triggers a buffer reallocation, the old pointer/view dangles into freed memory! Re-read or `reserve` enough capacity first.

### Check yourself

**1. Why does** `out += ch;` **scale better than** `out = out + ch;` **over 200,000 iterations?**

<details class="answer">
<summary>Count total characters copied over `n = 200,000` steps</summary>

`out = out + ch;` copies the entire string on every step (`n(n+1)/2 ≈ 2 * 10^10` copies, `O(n^2)`). With `out += ch;` and the doubling model, growth copies fewer than `2n` old characters. Writing the n new characters takes another n steps. The total is linear.

</details>

**2. You want to build a string of length** `n` **from right to left (for example, digits of an integer). How do you keep it** `O(n)`?

<details class="answer">
<summary>Avoid prepending at index `0`</summary>

Append to the back with `out += ch;` (amortised `O(1)`), then call `reverse(out.begin(), out.end());` once after the loop (`O(n)`).

</details>

**3. What does** `string s = "hi"; s += 65;` **produce?**

<details class="answer">
<summary>Remember ASCII code `65`</summary>

`"hiA"`! `65` converts to `char` (`'A'`). Use `s += to_string(65);` for `"hi65"`.

</details>

**4. Why does** `string bad = "ab" + "cd";` **fail to compile while** `string ok = string("ab") + "cd";` **compiles?**

<details class="answer">
<summary>Check the types on both sides of `+`</summary>

`"ab"` and `"cd"` are raw `const char*` arrays, which have no `+` operator. Converting the left side to `std::string` enables string concatenation.

</details>

**5. What happens if you call** `s += s;` **inside a loop running** `40` **times starting from** `s = "a"`?

<details class="answer">
<summary>Compute $2^{40}$ bytes</summary>

After 40 doublings from one byte, the final string alone would need 1 TiB. Compare that with the memory limit.

</details>

**6. What is the difference between** `s += 'x'` **and** `s.push_back('x')`?

<details class="answer">
<summary>Check what types each accepts</summary>

For a single `char`, they do the exact same amortised `O(1)` append. `+=` additionally accepts strings and string literals (`s += "xyz"`), while `push_back` takes only one `char`.

</details>

### Change one thing

Suppose you need to concatenate `m` strings whose **total** length across all `m` strings is `10^6`, separated by `", "` (comma + space, no trailing comma). Write it in `O(total)` without copying `ans` repeatedly.

Reserve `ans.reserve(total + 2 * m);` if known, then loop `for (int i = 0; i < m; i++) { if (i > 0) ans += ", "; ans += parts[i]; }`. Every character of every word enters `ans` exactly once — pure linear time!
