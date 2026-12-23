---
id: LNG-11.03
title: "Characters as numbers (ASCII, c - 'a')"
level: L1
hard: false
prereqs: ["LNG-11.02"]
cues: ["ASCII", "char as integer", "c - 'a'", "c - '0'", "Caesar shift", "uppercase vs lowercase", "gap between Z and a", "letter frequency index"]
---

> [!story] Counting `'a'` in slot 97 instead of slot 0
> A student allocates 26 counters for lowercase English letters and writes `freq[c]++`. On an ASCII system, `'a'` has code 97. The vector ends at index 25. Which number should we subtract so that a lands at 0 and z lands at 25?

In C++, a `char` **is a small integer** (1 byte). Every visible symbol on your keyboard maps to a standard number in the **ASCII table**. Understanding those numbers unlocks digit-to-value conversion (`c - '0'`), alphabet indexing (`c - 'a'`), case switching (`c - 'A' + 'a'`), and cyclic shifts (`(c - 'a' + k) % 26`) in one clean line each.

### The picture

> [!picture] A keyboard with numbered sticker codes under every key
> Imagine sticking a number code underneath each key on your keyboard. The digits sit neatly together (`48` to `57`). The capital letters sit neatly together (`65` to `90`). The lowercase letters sit neatly together (`97` to `122`). To turn any digit key into its real value, subtract the sticker under `'0'` (`48`). To turn any lowercase letter into `0..25`, subtract the sticker under `'a'` (`97`).
>
> | Character group | ASCII range | Length | Convert to `0..k-1` |
> |---|---|---:|---|
> | Digits `'0'..'9'` | `48 .. 57` | `10` | `c - '0'` |
> | Uppercase `'A'..'Z'` | `65 .. 90` | `26` | `c - 'A'` |
> | Symbols gap | `91 .. 96` | `6` | ``[ \ ] ^ _ ` `` |
> | Lowercase `'a'..'z'` | `97 .. 122` | `26` | `c - 'a'` |
> | Space `' '` | `32` | `1` | — |

![Three contiguous ASCII ranges: digits 0 to 9 at codes 48 to 57, uppercase A to Z at 65 to 90, lowercase a to z at 97 to 122.](img/ascii.svg)

In ASCII, six punctuation characters lie between uppercase Z and lowercase a. The condition `'A' <= c && c <= 'z'` therefore accepts an underscore. Test the uppercase and lowercase ranges separately. The subtraction `c - 'a'` assumes the lowercase letters have consecutive codes, as on the contest systems used here.

### Four everyday ASCII idioms (never memorise `48` or `97`!)

Always write character literals (`'0'`, `'a'`, `'A'`) instead of magic numbers (`48`, `97`, `65`). Your code reads itself:

| Goal | Write this | Example |
|---|---|---|
| Digit char to integer | `c - '0'` | `'7' - '0' == 7` |
| Integer `0..9` to digit char | `(char)('0' + d)` | `(char)('0' + 7) == '7'` |
| Lowercase letter to `0..25` | `c - 'a'` | `'c' - 'a' == 2` |
| Index `0..25` to lowercase letter | `(char)('a' + i)` | `(char)('a' + 2) == 'c'` |
| Uppercase to lowercase | `(char)(c - 'A' + 'a')` | `'G' -> 'g'` (guard uppercase first!) |
| Lowercase to uppercase | `(char)(c - 'a' + 'A')` | `'g' -> 'G'` (guard lowercase first!) |

Notice the arithmetic type rule: `'a' + 2` has type `int` (`99`), not `char`. If you pass `'a' + 2` directly into `cout << ('a' + 2)`, C++ prints `99`, NOT `c`! Cast `(char)('a' + 2)` or store it inside a `char` variable first.

### Example 1 · Caesar shift for uppercase, lowercase, and negative `k`

**The task.** Read an integer shift `k` (`-10^9 <= k <= 10^9`, may be negative!) and a string `s`. Shift every lowercase letter cyclically within `'a'..'z'`, every uppercase letter within `'A'..'Z'`, and leave digits and punctuation unchanged.

Look at `shiftChar` handling negative `k` cleanly via `if (pos < 0) pos += 26;`:

{{code: LNG-11/caesar.teach.cpp region=caesar}}

> [!pause] Trace `caesar.teach.cpp` on `k = 3`, `s = "Abz-9!"` and `k = -1`, `s = "aAzZ0"`
> Where does `z` wrap when `k = 3`? Why does C++ `%` need `if (pos < 0) pos += 26;` when `k = -1`?

{{trace: LNG-11/caesar.run.md}}

And look at the compact helper version from `snippets.cpp` (lowercase) and `caesar.contest.cpp` (full):

{{code: LNG-11/caesar.contest.cpp region=caesar}}

Notice `k = ((k % 26) + 26) % 26;` reduces *any* negative or giant shift `k = -1000` into `0..25` before touching a single letter! Both versions agreed across 1,000 random strings and 4 edge bundles (`k = 0`, `k = 26`, `k = -1`, `k = -1000`) against a brute-force 1-step-at-a-time shifter.

### Turning letters into frequency-array slots

In [[LNG-10.04]], frequency arrays count how many times each value appears. With `c - 'a'`, lowercase letters map straight onto indices `0..25` of `int freq[26] = {};`:
- Count: `freq[c - 'a']++;` (always guard `'a' <= c && c <= 'z'` if input may hold uppercase or spaces!).
- Print back in alphabetical order: for `i = 0..25`, `(char)('a' + i)` appears `freq[i]` times.
- Check if two words are **anagrams** (same letter counts): build two 26-slot arrays and compare `freqA == freqB` in `O(n + 26)`!

Note one crucial warning about `char` signedness! On x86 Linux and Windows GCC, plain `char` is **signed** (`-128..127`). Standard ASCII codes (`0..127`) are always non-negative. Non-ASCII UTF-8 bytes (like `é` or `—`) become **negative** numbers (`-61`, `-87`), which crash `freq[c]` even on a 256-slot array! Cast `(unsigned char)c` whenever indexing a 256-slot ASCII table.

> [!why] Why `(c - 'a' + k) % 26` fails in C++ when `k < 0`
> In C++, `%` keeps the sign of the **left** operand ([[LNG-04.04]]).
>
> - Take `c = 'a'` (`pos = 0`) and `k = -1`.
> - `(0 + (-1)) % 26` evaluates to `-1`, NOT `25`!
> - Now `'a' + (-1)` equals `96` — the backtick character `` ` `` sitting right before `'a'` in the ASCII gap!
> - Adding `26` whenever `pos < 0` (or reducing `k = ((k % 26) + 26) % 26;` once up front) forces the offset strictly inside `0..25`, landing safely on `'z'` (`122`).

### What it costs

Every ASCII arithmetic expression (`c - '0'`, `c - 'a'`, `(c - 'a' + k) % 26`) runs in `O(1)` — a single CPU instruction. A 26-slot frequency array uses only `104` bytes of stack memory.

### Comparing `char` math to `<cctype>` helpers

| Task | ASCII math | `<cctype>` helper ([[LNG-11.04]]) |
|---|---|---|
| Is digit? | `'0' <= c && c <= '9'` | `isdigit((unsigned char)c)` |
| Is lowercase? | `'a' <= c && c <= 'z'` | `islower((unsigned char)c)` |
| Is letter? | `('a' <= c && c <= 'z') \|\| ('A' <= c && c <= 'Z')` | `isalpha((unsigned char)c)` |
| Lowercase `c` | `'A' <= c && c <= 'Z' ? c - 'A' + 'a' : c` | `(char)tolower((unsigned char)c)` |

Notice both styles work identically for standard English ASCII letters (`A-Z`, `a-z`, `0-9`). In competitive programming, range checks never suffer locale quirks and require zero extra headers!

### Example 2 · Checking if two words are anagrams in `O(n)`

Two lowercase words are **anagrams** if they contain the exact same letters with the exact same counts (for example, `"listen"` and `"silent"`). Sorting both takes `O(n log n)`. Counting with `c - 'a'` into two 26-slot arrays finishes in `O(n)` time and tiny fixed memory!

{{code: LNG-11/snippets.cpp region=anagram}}

Trace `areAnagrams("listen", "silent")`:
- Lengths match (`6 == 6`). If lengths differed, line 2 returns `false` right away in `O(1)`.
- Both words set `freq[e]=1, freq[i]=1, freq[l]=1, freq[n]=1, freq[s]=1, freq[t]=1`.
- All `26` slots match, returning `true`!
- On `"cat"` vs `"car"`, slot `'t' - 'a' = 19` is `1` vs `0`, returning `false`!

### Common ASCII landmarks worth recognising (no memorising needed)

| Character | ASCII code | Useful note |
|---|---:|---|
| `'\0'` | `0` | Null terminator at end of C strings |
| `'\t'` / `'\n'` / `'\r'` | `9` / `10` / `13` | Tab, newline, carriage return |
| `' '` | `32` | Space (smallest printable character!) |
| `'0'` .. `'9'` | `48` .. `57` | Contiguous digits |
| `'A'` .. `'Z'` | `65` .. `90` | Contiguous uppercase |
| `'a'` .. `'z'` | `97` .. `122` | Contiguous lowercase (`'a' - 'A' == 32`) |

Notice **space (**`32`**)** is smaller than every visible letter and digit. That is why `"a b" < "aa"` is true in ASCII (`' ' = 32 < 'a' = 97`)!

### Converting a `0`-based grid column or Excel-style label

Notice `c - 'A'` also works outside plain word games! Spreadsheet columns (`'A' = 0, 'B' = 1, ..., 'Z' = 25`), chess files (`'a'..'h'` → `0..7` via `file - 'a'`), and chess ranks (`'1'..'8'` → `0..7` via `rank - '1'`) all map straight to `0`-based array indices in one subtraction. Remember CP4-1's rule from [[LNG-08.03]]: convert awkward symbols to clean integer indices the moment you read them!

### Trace `shiftChar` step by step on `'z'` and `'A'`

Follow `caesar.teach.cpp` carefully on every character of `"Abz-9!"` with `k = 3`:
- `'A'` (code `65`): uppercase branch, `(0 + 3) % 26 = 3` → `'D'` (`68`).
- `'b'` (code `98`): lowercase branch, `(1 + 3) % 26 = 4` → `'e'` (`101`).
- `'z'` (code `122`): lowercase branch, `(25 + 3) % 26 = 2` → `'c'` (`99`).
- `'-'`, `'9'`, `'!'`: fall through both `if` blocks and stay unchanged!

Result: `"Dec-9!"` — matching `caesar.run.md` character for character.

### Working with two cases inside one problem

Suppose a statement promises *"every character is an English letter (uppercase or lowercase)"* and asks for a case-insensitive letter frequency count:
- Map both cases into the same `0..25` range:
  - If `'a' <= c && c <= 'z'`, use `c - 'a'`.
  - If `'A' <= c && c <= 'Z'`, use `c - 'A'`.
- Now `'a'` and `'A'` both increment `freq[0]`, and `'z'` and `'Z'` both increment `freq[25]`.
- Never write `freq[c - 'a']++` on mixed-case text — `'A' - 'a' = -32` crashes immediately!

### Checking whether a string contains all 26 letters (pangram pattern)

A classic frequency-array application builds `bool seen[26] = {};` and counts how many distinct letters appear:
1. Walk `for (char c : s)` and mark `seen[idx] = true;` for each English letter.
2. Count `true` entries across `i = 0..25`.
3. If the count equals `26`, every letter `'a'..'z'` appeared at least once!
4. Time: `O(n + 26)`. Memory: `26` bytes!

### Printable ASCII vs control characters

All characters you normally type in a problem statement lie in codes `32` **(**`' '`**) through** `126` **(**`'~'`**)** — 95 printable symbols total. Codes `0..31` and `127` are non-printable control bytes (`'\0'`, `'\t'`, `'\n'`, `'\r'`). Notice `0..127` fit inside a single non-negative signed `char` (`-128..127`), which is why plain ASCII math works cleanly on every C++ compiler without touching `unsigned char` until you deal with arbitrary bytes or `<cctype>`.

### Quick mental drill: distance between two letters

- How many steps forward from `'b'` to `'f'`? `'f' - 'b' = 4`.
- How many steps forward on a circular 26-letter dial from `'y'` to `'b'`? `('b' - 'y' + 26) % 26 = 3` (`y → z → a → b`).
- Shortest circular distance between two letters `a` and `b`? Let `d = abs(a - b);` then `min(d, 26 - d)`! (Exact same circular formula as clocks in `LNG-08.01`, replacing `1440` with `26`!)

### Checking a digit string's parity and digit sum fast

ASCII digit codes sit consecutively: `'0' = 48` (even), `'1' = 49` (odd), ..., `'9' = 57` (odd). Check how fast digit checks run:
- `int d = c - '0';` gives the exact digit `0..9`.
- `d % 2 == 0` checks whether the digit is even (same as `(c - '0') % 2 == 0`!).
- Even checking divisibility by `3` on a `100,000`-digit number works directly from `c - '0'`: sum all digits `sum += c - '0'` and check `sum % 3 == 0`!

### Mapping chess coordinates or board squares to indices

Board problems often give strings like `"e4"` or `"a1"`. Convert both characters right on input:
- File `'a'..'h'` → column `col = s[0] - 'a';` (`0..7`).
- Rank `'1'..'8'` → row `row = s[1] - '1';` (`0..7`).
- Square colour (light vs dark): `(row + col) % 2`!
Notice how `s[0] - 'a'` and `s[1] - '1'` convert awkward text directly into clean `0`-based grid coordinates ready for `LNG-12`.

### Rotating through the alphabet backward and forward

Try three quick shifts in your head to verify `((c - 'a' + k) % 26 + 26) % 26`:
- `'a'` shifted by `+25` → `'z'`.
- `'z'` shifted by `+1` → `'a'`.
- `'a'` shifted by `-27` → `(-27 % 26 = -1, +26 = 25)` → `'z'`.
Every integer `k` from `-10^9` to `+10^9` wraps cleanly into `0..25`.

### Where the picture breaks

- **Printed keyboard keys look unrelated to numbers.** In C++, `'7'` is NOT `7` — it is `55`! Writing `int x = s[0];` stores `55`, never `7`. Always subtract `'0'`.
- **On a keyboard,** `A` **through** `Z` **and** `a` **through** `z` **feel adjacent.** In ASCII, 6 symbols (`91..96`) separate `'Z'` from `'a'`. Always test each block separately!
- **A sticker chart shows only English keys.** Extended bytes (UTF-8) go above `127`, turning negative in signed `char`. Never index `freq[c]` with raw `c` on arbitrary text.

### Seven small failures

> [!watch] Writing `int d = s[i];` instead of `s[i] - '0'`
> For `s = "5"`, `s[0]` is `53`, not `5`! Always subtract `'0'`.

> [!watch] Printing `cout << 'a' + 2;` expecting `'c'`
> The output is `99`. In a sum, a `char` becomes an `int`, and `cout` prints numbers as numbers. Turn the result back: `cout << (char)('a' + 2);`. The same happens with `c - 32` when you change the case.

> [!watch] Writing `freq[c]++;` on a 26-element vector
> `'a'` is `97`, causing out-of-bounds crash on `freq[97]`. Subtract `'a'` (or `'A'`) first!

> [!watch] Testing `c >= 'A' && c <= 'z'` to check for letters
> ASCII codes `91..96` (``[ \ ] ^ _ ` ``) sit between `'Z'` and `'a'` and wrongly pass! Check uppercase and lowercase separately (or use `isalpha`).

> [!watch] Forgetting negative `% 26` wrap in Caesar shift
> `('a' - 'a' - 1) % 26` gives `-1`, turning `'a'` into backtick `` ` `` instead of `'z'`! Use `((x % 26) + 26) % 26`.

> [!watch] Adding `32` blindly to convert uppercase to lowercase
> On a digit `'5'` (`53`), adding `32` turns it into `'U'` (`85`)! Always guard `'A' <= c && c <= 'Z'` first.

> [!watch] Subtracting `'a'` when input holds uppercase `'A'`
> `'A' - 'a'` equals `-32`, crashing `freq[-32]` out of bounds! Check case before indexing.

### Check yourself

**1. What numeric value does each expression evaluate to?**
- (a) `'9' - '0'`
- (b) `'e' - 'a'`
- (c) `'A' - '0'`
- (d) `(int)'0'`

<details class="answer">
<summary>Use `'0' = 48`, `'A' = 65`, `'a' = 97`</summary>

(a) `9`. (b) `4`. (c) `65 - 48 = 17`. (d) `48`.

</details>

**2. What does** `cout << ('a' + 3);` **print? How do you print** `'d'` **instead?**

<details class="answer">
<summary>Check the type of `char + int`</summary>

It prints `100`. Cast `(char)('a' + 3)` to print `'d'`.

</details>

**3. Which characters falsely pass the buggy test** `c >= 'A' && c <= 'z'`?

<details class="answer">
<summary>Check ASCII codes `91` through `96`</summary>

The six symbols `[`, `\`, `]`, `^`, `_`, and `` ` ``! Check uppercase and lowercase separately.

</details>

**4. Trace** `shiftChar('a', -3)` **in** `caesar.teach.cpp`.

<details class="answer">
<summary>Compute `(0 - 3) % 26`, then adjust negative results</summary>

`pos = -3`, which is `< 0`, so `pos += 26` gives `23`. `(char)('a' + 23)` is `'x'`.

</details>

**5. Why does** `s[i] = s[i] + 32;` **break on** `s = "Hi!"`?

<details class="answer">
<summary>Trace `'i'` (`105`) and `'!'` (`33`)</summary>

`'H'` turns into `'h'` (good), yet `'i'` becomes `137` (garbage) and `'!'` becomes `'A'`! Guard `'A' <= c && c <= 'Z'` first.

</details>

**6. How many bytes does a 26-slot letter frequency array take, and what does** `c - 'A'` **map** `'Z'` **to?**

<details class="answer">
<summary>`int` is 4 bytes; alphabet has 26 letters indexed `0..25`</summary>

`26 * 4 = 104` bytes, since an `int` has 4 bytes. `'Z' - 'A'` equals `25`, the last slot.

</details>

### Change one thing

Suppose Example 1 must shift **digits** `'0'..'9'` cyclically modulo `10` as well (so `'9'` shifted by `3` becomes `'2'`). What changes in `shiftChar`?

Add one tiny `if` block for digits using modulus `10`: `if (c >= '0' && c <= '9') { int pos = ((c - '0') + k) % 10; if (pos < 0) pos += 10; return (char)('0' + pos); }`. Notice the exact same negative-remainder guard works for any cycle length!
