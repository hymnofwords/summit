---
id: LNG-11.10
title: "string_view"
level: L3
hard: false
prereqs: ["LNG-11.09", "LNG-09.02", "LNG-09.03"]
cues: ["string_view", "std::string_view", "non-owning view", "zero-copy substring", "dangling string_view", "sv literal", "not null-terminated", "string_view vs const string&", "remove_prefix remove_suffix"]
---

> [!story] The zero-copy slice that outlived its own string
> A C++17 developer replaces `string` return values with `std::string_view` to avoid heap allocations. They write a helper returning a slice of a local string:
>
> {{code: LNG-11/dangling-view.cpp region=bug}}
>
> The local string owns those characters. It is destroyed when `badSlice()` returns. The view still describes six positions, but reading them has undefined behaviour. It might even appear to print the right word. Return an owning string, or take a view of storage that the caller keeps alive.

`std::string_view` (C++17) is a lightweight, read-only, non-owning slice over characters. Those characters may live in a `std::string`, a literal `"hello"`, or a `char[]` buffer (`TOUR` §10.3). Calling `sv.substr(pos, len)` allocates zero bytes and runs in `O(1)`. You must obey one rule. **The owning string must stay alive and unmodified while any view points to it.**

*(Note: this section is **L3**. Lifetime rules pay off most in parsers, recursion, and string algorithms in `STR-01` and `STR-02`. For L1 tasks, `const string&` already covers almost every need safely.)*

### The picture

> [!picture] A cardboard viewing frame placed over an open book
> Imagine cutting a rectangular window out of thin cardboard and laying it over one paragraph on a book page. The cardboard frame **does not own or photocopy** the printed words — it only remembers two tiny facts: *where the paragraph starts* (`ptr`) and *how many letters fit inside the opening* (`len`). Sliding the frame right (`remove_prefix`) or narrowing it from the right (`remove_suffix`) is instant and free. Yet if someone **closes and burns the book** (`local` goes out of scope!), the empty frame shows only thin air!
>
> | Cardboard frame | In `std::string_view` | Cost |
> |---|---|---:|
> | Two numbers on the frame (`start`, `width`) | `(const char* ptr, size_t len)` — `16` bytes total | `O(1)` |
> | Copying the frame to a friend | Pass `string_view sv` **by value** (not `const&`!) | `O(1)` |
> | Narrowing from the left | `sv.remove_prefix(k)` | `O(1)` (moves `ptr`, shrinks `len`) |
> | Narrowing from the right | `sv.remove_suffix(k)` | `O(1)` (shrinks `len`) |
> | Cutting a smaller sub-window | `sv.substr(pos, len)` | `O(1)` (NO allocation, NO copy!) |
> | Editing a letter through the frame | **Disallowed** (read-only view) | Compile error |
> | Passing the frame to a C API needing `'\0'` | **Unsafe!** View may NOT be null-terminated! | UB / over-read |
> | Keeping the frame after the book is destroyed | **Dangling** `string_view` | Immediate UB! |

![Underlying std::string buffer "algorithm" owned by main, with a lightweight string_view holding pointer to g and length 4 without copying characters.](img/view.svg)

Look at `img/view.svg`. `slice` stores only a pointer to `'g'` and length `4`. It never allocates on the heap and never copies a single character.

### Example 1 · Zero-copy slicing and `"..."sv` literals

Watch `view-demo.cpp` pass both a zero-copy slice of a `std::string` **and** a compile-time `"summit"sv` literal into the exact same `countVowels(string_view sv)` function:

{{code: LNG-11/view-demo.cpp region=view}}

{{trace: LNG-11/view-demo.run.md}}

Notice the `"sv"` suffix (`using namespace std::literals::string_view_literals;`, `TOUR` §10.3):
- Calling `countVowels("summit")` constructs a `string_view` from `const char*` and calls `strlen("summit")` to find its length.
- Calling `countVowels("summit"sv)` knows the length `6` at **compile time** — zero scan!
- Calling `countVowels(string_view(owner).substr(2, 4))` slices `"gori"` in `O(1)` time and **0 bytes** allocated! Compare `owner.substr(2, 4)`, which allocates/copies a new `std::string`.

### Passing `string_view` by value (NOT `const string_view&`!)

In [[LNG-09.02]], we learned to pass `std::string` by `const string&`. `std::string_view` **flips that rule!**
- A `string_view` is only **16 bytes** (two machine words: pointer + length — the size of two registers!).
- Passing `string_view sv` **by value** lets the compiler pass both words directly in CPU registers with zero extra indirection.
- Passing `const string_view&` adds an unnecessary pointer-to-a-pointer hop!

### Example problem E1 · Split a line with unquoted comma separators

**The task.** A log file delivers `n` comma-separated fields on one line of total length `200,000` (for example, `"one,two,three"`). Split the line into individual fields without allocating a single new `std::string`. Scan or compare every field in `O(total)` time and tiny memory.

Using `std::string::substr` creates `n` separate `std::string` objects. That can trigger up to `n` heap allocations. Using `std::string_view`, `splitView` returns a `vector<string_view>` holding only `(pointer, length)` slices into the original owning line:

{{code: LNG-11/snippets.cpp region=splitview}}

Trace `splitView("one,two,three", ',')`:
- `pos = 0`: `find(',', 0)` hits index `3`. Push `sv.substr(0, 3)` (`"one"`). Move `pos = 4`.
- `pos = 4`: `find(',', 4)` hits index `7`. Push `sv.substr(4, 3)` (`"two"`). Move `pos = 8`.
- `pos = 8`: `find(',', 8)` returns `string_view::npos`. Push `sv.substr(8)` (`"three"`). Stop!

Count heap allocations for the tokens themselves: **zero**. Only the small `vector<string_view>` buffer grows at `16` bytes per token. Every field comparison (`vp[1] == "two"`) runs directly against the original line's bytes.

**Check the lifetime contract.** Keep the original `string line` alive and unmodified while using `vp`. On the next loop round (`while (getline(cin, line))`), clear or discard `vp` before reading the next line!

**Edge cases to verify on** `splitView`:
- `""` (empty input): returns `{""}` (one empty field). Guard `if (sv.empty()) return {};` if empty lines mean zero fields.
- `"a,b,"` (trailing comma): pushes `"a"`, `"b"`, then `""`.
- `"solo"` (no comma): returns `{"solo"}` directly.
- `",,,"` (all commas): returns four empty views `{"", "", "", ""}`.

### Example 2 · Case-insensitive prefix check with zero copies

Look at `startsWithIgnoreCase` in `snippets.cpp`:

{{code: LNG-11/snippets.cpp region=viewslice}}

Notice why `string_view` beats `const string&` here (`TOUR` §10.3):
1. Calling `startsWithIgnoreCase(myString, "sum")` creates **zero temporary** `std::string` **objects**! With `const string&`, passing `"sum"` would silently construct a temporary `std::string` every call!
2. Calling `startsWithIgnoreCase(string_view(big).substr(pos), "sum")` checks any suffix of `big` in `O(prefix.size())` with **zero allocations**!
3. The same function accepts `std::string`, `const char*`, `"..."sv`, and sliced sub-views seamlessly.

### Comparing `string_view` vs `const string&` vs `string`

| Feature | `string` (value) | `const string&` | `string_view` (value) |
|---|---|---|---|
| Owns the characters? | **Yes** | No (borrows `std::string`) | No (borrows *any* char buffer) |
| Cost to pass to function | `O(n)` copy | `O(1)` (8 B ref) | `O(1)` (16 B registers) |
| Cost of `.substr(pos, len)` | `O(len)` copy | `O(len)` copy | `O(1)` zero-copy! |
| Guaranteed null-terminated? | **Yes** (`c_str()`) | **Yes** (`c_str()`) | **No!** (never pass `.data()` to `printf %s`!) |
| Safe to pass a `"literal"` without allocation? | Allocates (unless SSO) | Allocates (unless SSO) | **Yes — zero allocation!** |
| Safe to return from function? | **Yes** (moves/owns) | Only if referencing caller/global | **Only** if backing storage outlives caller! |
| Mutable characters? | **Yes** | No | No |
| Safe with `stoi` / `stoll`? | **Yes** | **Yes** | **No** (no overload; use `std::from_chars`!) |

### The `remove_prefix` / `remove_suffix` superpower for parsing

In CP parsing and recursion (`STR-01`, `ADH-07`), passing `string_view` down a parser eliminates hundreds of substring copies:
- `sv.remove_prefix(k)` advances the left edge by `k` chars in `O(1)` (leaving the underlying `std::string` completely untouched!).
- `sv.remove_suffix(k)` pulls the right edge left by `k` chars in `O(1)`.
- **Safety warning:** unlike `substr`, `remove_prefix(k)` does **not** clamp if `k > sv.size()` — calling `remove_prefix(10)` on a 4-char view is **undefined behaviour**! Always guard `min(k, sv.size())` first.

Notice also **how** `remove_prefix` **behaves with** `string_view`: modifying `sv` moves *only that view's window*, never the characters and never any other `string_view` pointing to the same string!

### Five lifetime traps to watch for

1. **Returning a** `string_view` **to a local** `std::string` (`dangling-view.cpp`). Fix: return `std::string` whenever a function creates new text.
2. **Storing a** `string_view` **to a temporary expression.** In `string_view bad = getName() + "!";`, the temporary dies at `;`. `bad` dangles on the next line.
3. **Mutating the owning** `std::string` **after taking a view.** `owner += "...";` may reallocate memory. Every old view into `owner` becomes invalid.
4. **Assuming** `sv.data()` **ends with** `'\0'`. For `owner = "algorithm"` and `sv = "gori"`, `printf("%s", sv.data())` prints `"gorithm"`. Use `cout << sv` instead.
5. **Passing** `string_view` **to** `std::stoi`. `std::stoi` rejects `string_view`. Use `std::from_chars(sv.data(), sv.data() + sv.size(), val)` from `<charconv>`.

> [!why] Why `sv.substr(pos, len)` is `O(1)` while `s.substr(pos, len)` is `O(len)`
> Compare the machine work on a string of length `n = 200,000` with `pos = 1000, len = 100000`:
>
> - `s.substr(1000, 100000)` (`std::string`): asks the heap for `100,001` bytes. It copies `100,000` bytes and writes `'\0'`. Cost: `O(len)` time and `O(len)` memory.
> - `sv.substr(1000, 100000)` (`std::string_view`): checks `pos <= sv.size()`. It sets `new_ptr = sv.ptr + 1000` and `new_len = min(100000, sv.size() - 1000)`. Cost: `O(1)` time and `0` bytes allocated!
> - Taking 100,000 owning slices of 100,000 characters copies ten billion characters. Taking the same views updates a pointer and length per slice. Reading all the characters through those views would still take ten billion character visits.

### What it costs

- **Size of object:** `16` bytes on 64-bit platforms (1 pointer + 1 `size_t`).
- **Slicing / prefixing / suffixing:** `O(1)` time, `0` **bytes** allocated.
- **Comparison (**`sv1 == sv2`**):** `O(1)` when sizes differ, `O(n)` worst case (same as `std::string`).
- **Searching (**`sv.find(p)`**):** same interface as `std::string`, returns `string_view::npos` when missing.

### Quick decision rule: which type should my function parameter take?

1. Need to **modify** the caller's string? → `string& s`.
2. Need to **store/own** a copy, or call `c_str()` / `stoi`? → `const string& s` (or `string s` if moving).
3. Need **read-only inspection** or **zero-copy substrings** from `string` / literal / slice? → `string_view sv` (by value!).
4. Returning **newly constructed** text from a function? → `std::string` (never `string_view`!).

### C++20 extras on `string_view`

Under `-std=c++20` (Summit's standard), `string_view` supports the same clean prefix/suffix checks as `std::string`:
- `sv.starts_with("pre")` — `O(len)`, zero copy.
- `sv.ends_with(".in")` — `O(len)`, zero copy.
- `sv.contains("sub")` arrives in **C++23** (on C++20, stick to `sv.find("sub") != string_view::npos`).

Also note range-based `for` loops and `.at(i)`:
- `for (char ch : sv)` works identically to `std::string` (`TOUR` §10.3).
- `sv[i]` performs **no bounds check** (UB if out of range!).
- `sv.at(i)` checks bounds and throws `std::out_of_range` (handy during local debugging).

### Where the picture breaks

- **A cardboard frame over a printed page cannot move words around.** `string_view` is read-only. To lowercase letters in place, take `string&` instead (or `std::span<char>` in C++20, `TOUR` §10.3).
- **A cardboard window shows where the frame stops.** Passing `sv.data()` to `printf("%s")` ignores the right edge. It reads into the rest of the buffer until it hits a random `'\0'`.
- **The owner can change while still alive.** If an append reallocates the string, old views dangle. If the characters are overwritten in place, a valid view shows the new text. Copy the slice when you need a snapshot.

### When `string_view` matters on real contests

On most L1–L2 problems, `const string&` and index loops (`l`, `r`) already finish inside 1 second. Reach for `string_view` when **two** conditions hold together:
1. You pass **many substrings** (`10^5+`) into read-only helpers (parsers, recursive matchers, custom comparators, CSV splitters).
2. The owning buffer (`string line` or `vector<string> lines`) stays alive and untouched for the entire pass.

Check one extra bonus. `string_view` works as a lookup key in `std::map` and `std::unordered_map` (with transparent comparators in C++20). You can search a dictionary for a substring without allocating a temporary `std::string`. Full details appear in `LNG-18` and `STR-01`.

### Trimming whitespace from a `string_view` in `O(1)`

Suppose a log line holds leading and trailing spaces: `"   ok   "`. Trim both ends with zero byte copies!
1. While `!sv.empty() && isspace((unsigned char)sv.front())`, run `sv.remove_prefix(1);`.
2. While `!sv.empty() && isspace((unsigned char)sv.back())`, run `sv.remove_suffix(1);`.
3. Result: `"ok"`. Zero allocations. The original `line` stays untouched!

Always guard `!sv.empty()` before calling `front()`, `back()`, `remove_prefix(1)`, or `remove_suffix(1)`. On `"   "`, both loops stop cleanly at `sv == ""`.

### Checking `std::from_chars` example trace

Suppose `sv = "12345"`. Run `int val = 0; auto res = from_chars(sv.data(), sv.data() + sv.size(), val);`.
- `res.ec` equals `errc{}` (no error).
- `res.ptr` equals `sv.data() + 5` (whole view consumed).
- `val` equals `12345`.

Now test `"42x"`. `res.ptr` stops at `'x'`, before the end. Reject it! Now test `"99999999999999"`. `res.ec` equals `errc::result_out_of_range`. Reject it cleanly with zero exceptions.

### Checking `string_view` with `sort` and `unique`

Suppose you split a `200,000`-character log line into `vector<string_view> tokens` with `splitView`. Want to count how many **distinct** tokens appeared?
1. Run `sort(tokens.begin(), tokens.end());`. Comparing two `string_view`s compares characters directly with zero copies.
2. Walk adjacent pairs (`i = 0..n - 1`): count whenever `i == 0 || tokens[i] != tokens[i - 1]`.
3. Total heap allocations for all distinct comparisons: **zero**.

Read the line, create views, sort and use them **before reading another line into the same string**. Reusing the string can overwrite or relocate the characters. If tokens must survive several lines, give them storage that lasts that long.

### One last rule: never store `string_view` inside a `struct` for temporary text

Watch this sneaky call chain:
- You write `struct Entry { string_view name; };`.
- A caller builds `Entry e{ getTitle() };` where `getTitle()` returns a temporary `std::string`.
- At the semicolon `;`, the temporary `std::string` dies. `e.name` immediately dangles!
- **Rule of thumb:** use `string_view` for **function parameters** (short-lived borrowing). Use `std::string` for `struct` **members and return values** (long-lived ownership).

### Fast integer parsing directly from a `string_view`

Suppose your `splitView` returns `"12345"` and you want an `int` without copying into a `std::string` for `stoi`:
- Call `std::from_chars(sv.data(), sv.data() + sv.size(), val);` (from `<charconv>`).
- Zero heap allocation. Zero locale overhead. Runs roughly **5× to 10× faster** than `stoi` or `stringstream`.
- Check `res.ec == errc{} && res.ptr == sv.data() + sv.size()` to reject overflow or trailing junk like `"42x"`.

### Seven small failures

> [!watch] Returning a `string_view` pointing to a local `std::string`
> In `dangling-view.cpp`, `local` dies the instant `badSlice()` returns, leaving the caller with a dangling pointer (UB). Always return `std::string` when creating text inside a function.

> [!watch] Binding `string_view` to a temporary expression (`string_view v = a + b;`)
> `a + b` creates a temporary `std::string` destroyed at the `;`! Store it in `string full = a + b;` first, then take a view of `full`.

> [!watch] Passing `sv.data()` to `printf("%s", ...)` or C APIs expecting `'\0'`
> Slices from `.substr()` or `.remove_suffix()` are **NOT null-terminated**! Printing `sv.data()` over-reads straight into the rest of the underlying buffer. Use `cout << sv`.

> [!watch] Using `sv` after appending to the owning `std::string` (`s += ...`)
> If `s += ...` reallocates `s`'s heap buffer, every `string_view` into `s` dangles into freed memory! Finish mutating `s` before creating views.

> [!watch] Calling `sv.remove_prefix(k)` when `k > sv.size()`
> Unlike `substr(pos)` (which throws) or `len` (which clamps), `remove_prefix(k)` with `k > sv.size()` is silent **undefined behaviour**! Guard `min(k, sv.size())` first.

> [!watch] Passing `const string_view&` instead of `string_view` by value
> `string_view` is only 16 bytes (pointer + length). Pass it **by value** so it travels straight in CPU registers.

> [!watch] Checking `sv.data()` directly instead of `sv.empty()` when default-constructed
> A default-constructed `string_view sv;` has `sv.data() == nullptr` and `sv.size() == 0`. Always check `sv.empty()` before indexing `sv[0]` or `sv.front()`.

### Check yourself

**1. What is the time and memory cost of** `sv.substr(1000, 100000)` **on a** `string_view` **compared to** `s.substr(1000, 100000)` **on a** `std::string`?

<details class="answer">
<summary>Ask whether bytes are copied onto the heap</summary>

`string_view::substr` is `O(1)` **time and** `0` **bytes allocated** (just shifts pointer and updates length). `std::string::substr` is `O(100000)` **time and** `~100 KB` **allocated** (copies every character).

</details>

**2. Why is** `string_view bad() { string s = "hello"; return string_view(s).substr(0, 2); }` **undefined behaviour?**

<details class="answer">
<summary>Track the lifetime of `s` when `bad()` returns</summary>

`s` is a local variable destroyed on return. The returned `string_view` points into reclaimed dead memory (dangling view). Return `std::string` instead!

</details>

**3. Suppose** `string owner = "algorithm";` **and** `string_view sv = string_view(owner).substr(2, 4);`**. What does** `cout << sv` **print, and why is** `printf("%s", sv.data())` **broken?**

<details class="answer">
<summary>Ask whether a `'\0'` sits right after index `5` (`'i'`)</summary>

`cout << sv` respects `sv.size()` (`4`) and prints `"gori"`. `printf("%s", sv.data())` ignores length and reads until `'\0'`, printing `"gorithm"`!

</details>

**4. Should a function parameter be** `string_view sv` **or** `const string_view& sv`?

<details class="answer">
<summary>Compare `16` bytes against an `8`-byte pointer indirection</summary>

Pass `string_view sv` **by value** (`16` bytes fits directly in two CPU registers, avoiding pointer indirection).

</details>

**5. What happens if you run** `string a = "hi", b = "yo"; string_view v = a + b; cout << v;`?

<details class="answer">
<summary>Ask when the temporary `string` produced by `a + b` dies</summary>

**Dangling view (UB)!** `a + b` produces a temporary destroyed right at `;`. Save `string c = a + b; string_view v = c;` instead.

</details>

**6. What happens if you call** `sv.remove_prefix(10)` **on** `string_view sv = "abc";`?

<details class="answer">
<summary>Compare `remove_prefix` bounds safety against `substr`</summary>

**Undefined behaviour**! `remove_prefix` does **not** clamp or throw. Guard with `sv.remove_prefix(min(k, sv.size()));`.

</details>

### Change one thing

Suppose you want to **split** a `string_view` on commas into a `vector<string_view>` **with zero heap allocations for the tokens** (great for parsing `200,000` CSV tokens inside a tight time limit!). How do you write it using `find` and `substr`?

Loop `size_t pos = 0;` while `true`: find `size_t comma = sv.find(',', pos);`. If `comma == string_view::npos`, push `sv.substr(pos)` and `break;`. Otherwise push `sv.substr(pos, comma - pos)` and advance `pos = comma + 1;`. Every token in `vector<string_view>` costs `O(1)` with zero string copies — just keep the original owning `line` alive until you finish reading `tokens`!
