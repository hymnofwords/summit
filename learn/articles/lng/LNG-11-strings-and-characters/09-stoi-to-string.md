---
id: LNG-11.09
title: "stoi / to_string"
level: L1
hard: false
prereqs: ["LNG-11.08", "LNG-04.02"]
cues: ["stoi", "stoll", "to_string", "stringstream", "out_of_range", "invalid_argument", "trailing junk 42x", "leading zeros", "huge 100-digit integer as string"]
---

> [!story] A twelve-digit order ID
> A shop reads `"123456789012"` and calls `stoi`. The value is too large for a 32-bit int. The conversion throws `std::out_of_range`. Before changing the type, ask what the shop does with the ID. Would it ever add two IDs? Would `"007"` and `"7"` identify the same order?

32-bit `int` stops at `2,147,483,647` (10 digits, [[LNG-04.02]]). `stoi` throws `std::out_of_range` the instant the number crosses that ceiling — and even `stoll` throws once a string passes `9.22 * 10^18` (19 digits)!

Converting cleanly between text and numbers means picking the right tool: `stoi` / `stoll` / `stod` for normal ranges, `to_string` for going the other way, `stringstream` for mixed text-and-number parsing (`PAPS` §3.8.1 [[book:PAPS:76|(PAPS, pp. 64–65)]]), and **keeping digits as a** `std::string` whenever a number exceeds 19 digits!

### The picture

> [!picture] Translating between a printed label and a calculator
> Think of `"123"` as a **printed price sticker**, and `123` as the **number typed into a calculator**. You cannot add two printed stickers together (`"12" + "34"` glues them into `"1234"`, not `46`!). `stoi` / `stoll` types a sticker into the calculator. `to_string` prints the calculator screen back onto a fresh sticker.
>
> | Task | Tool | Example |
> |---|---|---|
> | Sticker → `int` (up to `2.1 * 10^9`) | `stoi(s)` | `stoi("42") == 42` |
> | Sticker → `long long` (up to `9.2 * 10^18`) | `stoll(s)` | `stoll("123456789012") == 123456789012LL` |
> | Sticker → `double` | `stod(s)` | `stod("3.14") == 3.14` |
> | Calculator → sticker | `to_string(x)` | `to_string(-7) == "-7"` |
> | Mixed words & integers | `stringstream` | `chk >> x && chk.eof()` |
> | 100-digit integer | Keep as `std::string`! | Use `s[i] - '0'` and [[LNG-11.07]] `numericLess` |

![Bidirectional conversion diagram showing string "12345" converting to int/long long via stoi/stoll and back via to_string.](img/convert.svg)

Keep identifiers as strings when their spelling matters. For arithmetic, compare the permitted range with the destination type. Digit count alone cannot distinguish 2147483647 from 2147483648, yet only the first fits a signed 32-bit integer.

### Example 1 · `stoll`, `to_string`, and `stringstream` token checking

Look at `convert-demo.cpp`:

{{code: LNG-11/convert-demo.cpp region=convert}}

{{trace: LNG-11/convert-demo.run.md}}

Notice the sneaky trap in `stoi("42abc")`! By default, `stoi("42abc")` **silently returns** `42` **and ignores** `"abc"`! It does **not** throw an error!

Look at how `parseIntStrict` in `snippets.cpp` catches trailing junk like `"42x"`:

{{code: LNG-11/snippets.cpp region=parseint}}

Trace `parseIntStrict`:
- `"42"`: `ss >> v` succeeds (`42`), `ss >> extra` fails (nothing left) → returns `true`, `out = 42`.
- `"42x"`: `ss >> v` succeeds (`42`), `ss >> extra` reads `'x'` → returns `false`!
- `"abc"`: `ss >> v` fails immediately → returns `false`!
- `"  -7  "`: `ss >> v` skips blanks and reads `-7`, `ss >> extra` skips trailing blanks and fails → returns `true`, `out = -7`!

Use `size_t idx = 0;` and `int v = stoi(s, &idx);` to learn where a successful parse stopped. For `"12kg"`, v is 12 and idx is 2. Checking `idx == s.size()` rejects the trailing unit. It still allows leading whitespace and a sign. If the input must contain only digits, check that rule separately.

### Three quirks of `stoi`, `stoll`, and `to_string`

1. **Leading zeros in base 10:** `stoi("007")` returns `7` (base 10 by default, **not** octal `07`!). Watch out if you pass `base = 0` (`stoi("08", nullptr, 0)` treats `"08"` as broken octal!). Always leave the default `base = 10` (or pass `10` explicitly).
2. `to_string` **on** `char`: `to_string('a')` does **not** return `"a"`! It promotes `'a'` to `int` `97` and returns `"97"`! To turn a single `char c` into a `string`, write `string(1, c)`.
3. With the C++20 toolchain here, `to_string(3.5)` normally gives `"3.500000"` in the default C locale. Stream manipulators affect the stream. To choose the displayed precision, use `cout << fixed << setprecision(k) << x` ([[LNG-03.07]]).

> [!why] Why the same digits can fit one type and exceed another
> Decimal digits bound the required bit width:
>
> - Signed 32-bit `int` holds up to `2,147,483,647` (10 digits, first digit at most `2`).
> - Signed 64-bit `long long` holds up to `9,223,372,036,854,775,807` (19 digits, first digit at most `9`).
> - Unsigned 64-bit `unsigned long long` (`stoull`) holds up to `18,446,744,073,709,551,615` (20 digits).
> - Above 20 digits (common in CP digit problems: *"given $n \le 10^{100000}$"*), **no** built-in integer type holds $n$! Read `string s;`, process digits with `s[i] - '0'`, and remember modular/sum tricks (for example, `sum of digits` works effortlessly on `10^5`-digit numbers!).

### What it costs

| Conversion | Time | Throws on error? |
|---|---|---|
| `stoi(s)` / `stoll(s)` | `O(digits)` | **Yes** (`invalid_argument`, `out_of_range`) |
| `to_string(x)` | `O(digits)` | No |
| `stringstream` (fresh per token) | `O(digits)` (slightly slower setup) | No (returns stream `bool`) |
| Single digit `c - '0'` / `'0' + d` | `O(1)` (1 instruction!) | No |

Note on `stringstream` speed: constructing `stringstream` inside a `10^6`-iteration loop is noticeably slower than `stoll` or manual `x = x * 10 + (c - '0')`! Use `stringstream` for small text parsing (`<= 10^5` lines); use manual digit arithmetic or `stoll` in hot loops.

### Converting a single digit vs an entire string

Compare converting one digit character `'7'` into `7`:
- **Fast & idiomatic:** `int d = c - '0';` (1 CPU instruction).
- **Wasteful:** `int d = stoi(string(1, c));` (constructs a string, parses base 10, checks overflow!).

And going the other way (`7` → `'7'`):
- **Fast & idiomatic:** `char c = (char)('0' + d);`.
- **When appending a multi-digit integer to a string:** `s += to_string(x);` (never `s += x;`!).

### Example 2 · Computing `N mod m` for a 100,000-digit integer

**The task.** Read an integer `N` with up to `100,000` digits (far beyond `long long`!) and a small modulus `m` (`1 <= m <= 10^9`). Print $N \bmod m$.

{{code: LNG-11/snippets.cpp region=bigmod}}

Trace `bigMod("1234", 9)`:
- Start `rem = 0`.
- `'1'`: `(0 * 10 + 1) % 9 = 1`.
- `'2'`: `(1 * 10 + 2) % 9 = 3`.
- `'3'`: `(3 * 10 + 3) % 9 = 6`.
- `'4'`: `(6 * 10 + 4) % 9 = 64 % 9 = 1`.
- Check: `1234 = 137 * 9 + 1`. Exact match!

Notice `rem < m <= 10^9`, so `rem * 10 + 9` reaches at most `10^10` — well inside signed 64-bit `long long` (`9.22 * 10^18`)! Never compute `bigMod` using `int` for `rem`, because `10 * 10^9` overflows 32 bits!

### Converting between bases (`stoi` with a third parameter)

`stoi(s, nullptr, base)` and `stoll(s, nullptr, base)` support any base from `2` **to** `36`!
- Binary string to integer: `stoll("1101", nullptr, 2)` → `13`.
- Hex string to integer: `stoll("ff", nullptr, 16)` → `255`.
- Always pass `10` explicitly when strings may contain leading zeros (`"008"`), and never pass `0` unless you actually want C-style auto-base detection (`0x` hex, `0` octal).

Going the other way (integer → binary string): loop `while (x > 0) { bits += (char)('0' + (x % 2)); x /= 2; }`, handle `x == 0 → "0"`, and call `reverse(bits.begin(), bits.end());` once ([[LNG-11.08]]).

### Safe `stoi` wrapper when bad input is possible

If an input token might not be a valid integer (or might overflow `int`), check with `try / catch` or use `parseIntStrict` (`stringstream`). On contest problems where input is guaranteed valid and within `long long`, direct `stoll(s)` is concise, fast, and crystal clear.

### Manual `string` → `long long` (zero exceptions, great for huge inputs mod `m`)

Want to compute $N \bmod m$ where $N$ has `100,000` **digits** (far past `stoll`!)? Process one digit at a time:
- Keep `long long rem = 0;`.
- Loop `for (char c : s) rem = (rem * 10 + (c - '0')) % m;`.
- Exact result in `O(|s|)` time, `O(1)` extra space, zero overflow (as long as `m <= 9 * 10^17`)!

Notice that exact trick solves *"is this 1000-digit number divisible by 3, 9, or 11?"* effortlessly without ever calling `stoll`!

### Converting digits of a `string` without touching `stoi`

Many digit problems hand you a large integer as a `string s` (`"90521"`):
- **Sum of digits:** `int sum = 0; for (char c : s) sum += c - '0';`. Works on `100,000`-digit numbers!
- **Count occurrences of** `'7'`: `int cnt = 0; for (char c : s) if (c == '7') cnt++;`. Zero conversion needed!
- **Maximum digit:** `char mx = '0'; for (char c : s) if (c > mx) mx = c;`. Print `mx` directly (since `'0'..'9'` sit in ascending ASCII order!).
- **Strip leading zeros safely:** find the first index `i` with `s[i] != '0'`. If none exists, the number is `"0"`. Otherwise take `s.substr(i)`.

### Comparing `stoi`, `stoll`, `stoull`, and `stod`

| Function | Return type | Max value (approx.) | Throws when |
|---|---|---:|---|
| `stoi(s)` | `int` | `2.1 * 10^9` (10 digits) | Invalid text or outside `[-2^31, 2^31 - 1]` |
| `stoll(s)` | `long long` | `9.2 * 10^18` (19 digits) | Invalid text or outside `[-2^63, 2^63 - 1]` |
| `stoull(s)` | `unsigned long long` | `1.8 * 10^19` (20 digits) | Invalid text or `>= 2^64` (note: accepts `"-1"` by wrapping!) |
| `stod(s)` | `double` | `1.8 * 10^308` (~15 sig figs) | Invalid text or huge exponent |

Watch that sneaky `stoull` quirk: `stoull("-1")` **does NOT throw!** It silently wraps to `18446744073709551615`. Always check `s[0] != '-'` before calling `stoull` on untrusted strings!

### Formatting `int` to fixed-width string with `to_string`

`to_string(42)` returns `"42"`. What if you need `"0042"` (width `4`, zero-padded)? Combine `to_string` with `string(pad, '0')`:
1. `string d = to_string(x);`.
2. If `(int)d.size() < width`, prepend `string(width - (int)d.size(), '0') + d`.
3. Compare `formatPadded` in `LNG-09.05` when negative signs must stay in front of the zeros (`"-0042"`).

### Reading `HH:MM` or `YYYY-MM-DD` strings safely

Dates and clock times mix digits and separators (`"08:05"` or `"2026-12-19"`). You have two crisp options:
- **Direct** `cin`: `int h, m; char colon; cin >> h >> colon >> m;`. Fast and zero strings needed!
- **From a** `string s`: `int h = stoi(s.substr(0, 2)); int m = stoi(s.substr(3, 2));`. Clean when the string is already stored in memory!

Both avoid `stringstream` overhead and handle leading zeros like `"05"` as base-10 integer `5`.

### Quick trap check: `char` digit math vs `stoi`

- `'7' - '0'` → `7` (1 CPU instruction).
- `stoi("7")` → `7` (constructs and parses a whole string).
- `stoi('7')` → **compile error!** `stoi` takes a `std::string`, never a single `char`!

### Building a number directly from digits inside a loop

When reading mixed text like `"x=34,y=120"`, parse each integer straight in place:
- Start `long long val = 0;`.
- While `i < n && isdigit((unsigned char)s[i])`, update `val = val * 10 + (s[i] - '0'); i++;`.
- Zero substrings allocated. Zero exceptions thrown. Runs in `O(digits)`.

Always watch overflow if the input could hold `20+` digits. Stop and keep the digits as a `string` instead!

### Where the picture breaks

- **With real price stickers, gluing** `"12"` **next to** `"34"` **gives a price tag nobody mistakes for** `46`. In Java/Python, `"4" + 2` produces `"42"`. In C++, `"4" + 2` is pointer arithmetic (`PAPS` §3.8.1 [[book:PAPS:76|(PAPS, p. 64)]]), yielding silent garbage! Always write `string("4") + to_string(2)`.
- **People reject** `"42x"` **as not a number immediately.** `stoi("42x")` calmly stops at `'x'` and returns `42`! Check `idx == s.size()` (or `parseIntStrict`) whenever input might mix words and numbers.

### Seven small failures

> [!watch] Calling `stoi` when values can exceed `2.1 * 10^9`
> With a 32-bit int, `stoi("123456789012")` throws `std::out_of_range`. The same value fits a 64-bit `long long`. Handle conversion failures if the input is not guaranteed to fit.

> [!watch] Calling `stoll` on a 100-digit constraint (`10^100`)
> Even `stoll` throws `out_of_range`! Read as `std::string` and process digits (`c - '0'`).

> [!watch] Assuming `stoi("42abc")` rejects `"42abc"`
> It silently returns `42`! Check `size_t idx = 0; stoi(s, &idx);` and verify `idx == s.size()` (or use `parseIntStrict`).

> [!watch] Calling `to_string('a')` expecting `"a"`
> You get `"97"`. There is no version for `char`, so the letter becomes the `int` 97 first. For a string with one letter, write `string(1, 'a')`, or add the letter with `s += c`.

> [!watch] Calling `stoi("hello")` or `stoi("")` without checking
> Throws `std::invalid_argument` (Runtime Error). Check digits or parse via `stringstream ss(s); if (ss >> x)`!

> [!watch] Calling `stoi("08", nullptr, 0)` with base `0`
> Base `0` treats leading `0` as octal, making `"08"` parse only `0` (invalid octal digit `'8'`)! Keep the default base `10`.

> [!watch] Reusing one `stringstream ss;` without calling `ss.clear();`
> After hitting EOF (`while (ss >> x)` ends), `ss` stays in a **failed** state — calling `ss.str("new")` alone will fail to read until you also call `ss.clear();`! Creating a fresh `stringstream ss(line);` inside the loop avoids that bug completely.

### Check yourself

**1. What does each call return (or throw)?**
- (a) `stoi("007")`
- (b) `stoi("42xyz")`
- (c) `to_string('A')`
- (d) `stoi("123456789012")`

<details class="answer">
<summary>Watch default base 10, silent trailing chars, char→int promotion, and 32-bit `int` max</summary>

(a) `7`. (b) `42` (silently ignores `"xyz"`!). (c) `"65"` (ASCII code of `'A'`!). (d) Throws `std::out_of_range` — use `stoll`!

</details>

**2. A statement says** `1 <= n <= 10^1000`**. Can you read** `n` **with** `stoll`**? How should you read it?**

<details class="answer">
<summary>Compare 1,001 digits against `long long`'s 19-digit limit</summary>

No. The value can exceed the range of `long long`. Read `string n; cin >> n;` and process the digits using `c - '0'`.

</details>

**3. What does** `parseIntStrict("42x", out)` **return in** `snippets.cpp`**, and why?**

<details class="answer">
<summary>Trace both `ss >> v` and `ss >> extra`</summary>

It returns `false`. `ss >> v` reads `42`, then `ss >> extra` succeeds in reading `'x'`, exposing trailing junk!

</details>

**4. Why does** `string bad = "4" + 2;` **NOT equal** `"42"` **in C++?**

<details class="answer">
<summary>Remember the type of `"4"` in C++</summary>

`"4"` is a `const char*` pointer, so `+ 2` performs pointer arithmetic (stepping past the end of `"4"` — UB!). Write `string("4") + to_string(2)`.

</details>

**5. You want** `cout << to_string(3.5)` **to print** `"3.5"`**. Why does it print** `"3.500000"` **instead?**

<details class="answer">
<summary>Recall `to_string(double)`'s fixed format</summary>

In C++17, `to_string(3.5)` normally gives `"3.500000"` in the default C locale. To request one fractional digit explicitly, use `cout << fixed << setprecision(1) << 3.5;`.

</details>

**6. Compute** `123 % 7` **digit by digit using** `rem = (rem * 10 + d) % 7`.

<details class="answer">
<summary>Start at `rem = 0` and feed `1`, `2`, `3`</summary>

`1`: `(0*10 + 1) % 7 = 1`. `2`: `(1*10 + 2) % 7 = 5`. `3`: `(5*10 + 3) % 7 = 53 % 7 =` `4`. (Check: `17 * 7 = 119`, `123 - 119 = 4`!)

</details>

### Change one thing

Suppose you need to parse **reversed** integer digits (`"0012"` reversed → `"2100"` → numeric `2100`, matching `PAPS` Exercise 3.11's idea without solving it). How do you turn `"120"` into the integer `21` safely?

Call `reverse(s.begin(), s.end());` first (`"021"`), then `stoll(s)` — because default base 10 strips leading zeros automatically, returning `21`! (Watch for `"-120"`: strip the `'-'` sign before reversing if negative numbers exist!)
