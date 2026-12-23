---
id: LNG-11.04
title: "isdigit / isalpha"
level: L1
hard: false
prereqs: ["LNG-11.03"]
cues: ["isdigit", "isalpha", "isalnum", "islower", "isupper", "isspace", "tolower", "toupper", "unsigned char cast", "cctype UB", "vowels consonants"]
---

> [!story] Counting digits, vowels, and consonants cleanly
> `CP4-1` §1.5 poses a classic warmup [[book:CP4-1:62|(CP4-1, p. 32)]]: given one line of mixed text (`"Summit 2026: Hello World!"`), count its **digits**, **vowels** (`aeiouAEIOU`), and **consonants** in one `O(n)` pass. Hand-coding ranges like `('a' <= c && c <= 'z') || ...` works — yet `<cctype>` gives crisp, readable helpers (`isdigit`, `isalpha`, `tolower`) built for exactly this job. Watch **one** subtle C++ trap before calling them: **passing a negative** `char` **without casting** `(unsigned char)` **is undefined behaviour!**

### The picture

> [!picture] Four labelled sorting trays at a post office
> Imagine sorting mixed tiles dropped onto a desk into four labelled trays. Every tile visits the first matching tray and stops.
> - **Tray 1 (**`isdigit`**)**: `'0'..'9'`.
> - **Tray 2 (**`isalpha`**)**: `'A'..'Z'` and `'a'..'z'`.
> - **Tray 3 (**`isspace`**)**: `' '`, `'\t'`, `'\n'`, `'\r'`.
> - **Tray 4 (everything else)**: punctuation like `':'`, `'!'`, `'-'`.
>
> | Post-office tray | `<cctype>` function | True for (C locale) |
> |---|---|---|
> | Number tiles | `isdigit(uc)` | `'0'..'9'` |
> | Letter tiles | `isalpha(uc)` | `'A'..'Z'`, `'a'..'z'` |
> | Letter or digit | `isalnum(uc)` | digits + letters |
> | Lower / Upper | `islower(uc)` / `isupper(uc)` | `'a'..'z'` / `'A'..'Z'` |
> | Blank spacing | `isspace(uc)` | `' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, `'\f'` |
> | Lowercase / Uppercase converter | `tolower(uc)` / `toupper(uc)` | Returns `int`, leaves non-letters untouched! |

![Four sorting trays labelled isdigit, isalpha, isupper/islower, and isspace showing sample characters and the unsigned char cast rule.](img/cctype.svg)

The functions in `<cctype>` accept either `EOF` or a value representable as `unsigned char`. For a character from a string, use `std::isalpha(static_cast<unsigned char>(ch))`. If you read into an int with `getchar()`, test for `EOF` **before** converting. Otherwise a byte and the end of the file can become indistinguishable.

### Example 1 · Counting digits, vowels, and consonants in `O(n)`

**The task.** Read one line (may contain spaces, digits, punctuation, mixed case). Print three numbers: count of digits, count of vowels (`a, e, i, o, u` in either case), and count of consonants (every other English letter).

Notice how cleanly `classify.teach.cpp` reads with `isVowel`, `isdigit`, and `isalpha`:

{{code: LNG-11/classify.teach.cpp region=classify}}

> [!pause] Count digits, vowels, and consonants in `"Summit 2026: Hello World!"` by hand
> Check whether spaces, `':'`, and `'!'` count as consonants!

{{trace: LNG-11/classify.run.md}}

Verify by hand:
- Digits: `2, 0, 2, 6` → `4`.
- Vowels: `u, i, e, o, o` → `5`.
- Consonants: `S, m, m, t, H, l, l, W, r, l, d` → `11`.
- Spaces/punctuation (`' '`, `':'`, `'!'`): skipped cleanly because `isalpha` returns false for all three!

And look at the concise contest version using `for (unsigned char ch : s)`:

{{code: LNG-11/classify.contest.cpp}}

Writing `for (unsigned char ch : s)` casts **every** character once in the loop header, so every `<cctype>` call inside is automatically UB-free! Both versions agreed across 1,000 random mixed-character lines and 4 edge cases (all digits, all vowels, all consonants, all punctuation/spaces).

### Lowercasing and filtering helpers from `snippets.cpp`

Notice `tolower` and `toupper` return `int`, not `char`. Always assign to `char` or cast `(char)`:

{{code: LNG-11/snippets.cpp region=tolower}}

Look at `toLowerAll("AbC!")`: `'A'` becomes `'a'`, `'b'` stays `'b'`, `'C'` becomes `'c'`, and `'!'` **stays** `'!'`! Unlike adding `32` manually, `tolower` safely leaves digits, spaces, and punctuation completely untouched.

And here is the three-line multi-counter helper (`digits`, `letters`, `spaces`) using reference outputs ([[LNG-09.02]]):

{{code: LNG-11/snippets.cpp region=classify}}

### Important subtlety: non-zero, NOT necessarily `1`!

`isdigit`, `isalpha`, and friends are guaranteed to return **non-zero** for true and `0` for false — **never** specifically `1`!
- **Good:** `if (isdigit(uc))` or `bool ok = isdigit(uc) != 0;`.
- **Bad:** `if (isdigit(uc) == 1)` — fails on standard libraries that return bitmask flags like `2048` or `1024`!

Similarly, `tolower(uc)` returns `int`, so `cout << tolower('A');` prints `97`, NOT `'a'`! Cast `(char)tolower(uc)` whenever printing directly.

> [!why] Why `<cctype>` requires `(unsigned char)` (and never plain `char`)
> Internally, most `<cctype>` functions are implemented as a tiny array lookup `table[c + 1]` covering `EOF` (`-1`) through `255`.
>
> - On platforms where `char` is signed (`-128..127`), any non-ASCII byte (such as UTF-8 `£`, `é`, or em-dash `—`) has a negative value between `-128` and `-2`.
> - Passing that negative `char` directly reads `table[-60]` — **out of bounds** (undefined behaviour)!
> - Casting to `(unsigned char)` first maps all 256 possible byte values safely into `[0, 255]`, while keeping plain ASCII `0..127` unchanged.
> - Zero runtime cost — just one byte-interpretation rule that kills an entire UB bug class!

### What it costs

Every `<cctype>` check takes `O(1)` (one tiny table lookup or bit test). Scanning a `10^6`-character line takes ~`1–2 ms` and `O(1)` extra memory.

### Comparing `<cctype>` vs plain range checks

| Need | `<cctype>` | Plain ASCII range check |
|---|---|---|
| Readable in mixed conditions | Very clean (`isalnum(uc)`) | Slightly verbose |
| Needs `(unsigned char)` cast | **Yes** | No |
| Vulnerable to locale tweaks | Technically yes (default `"C"` locale matches ASCII) | Never |
| Safe on `if (f(c) == 1)` | **No!** (returns non-zero, not `1`) | Yes (`bool`) |

In standard online judges (which always run the `"C"` locale), both agree on every ASCII character `0..127`. Just keep `(unsigned char)` and never compare against `== 1`!

### Example 2 · Checking password strength in one pass

**The task.** A password `s` is **strong** if it has length at least `8`, contains at least one uppercase letter, one lowercase letter, one digit, and contains **zero** whitespace characters.

{{code: LNG-11/snippets.cpp region=strongpw}}

Trace three test inputs carefully:
- `"Abc12345"`: length `8`, `hasUp = true`, `hasLo = true`, `hasDig = true`, no spaces → returns `true`.
- `"abc 1234"`: hits `isspace(uc)` on index `3` and immediately returns `false`.
- `"Abcdefgh"`: no digit ever flips `hasDig` to `true`, so returns `false`.

### Truth table across common characters

Check how each `<cctype>` function behaves on five representative ASCII characters:

| Character | `isdigit` | `isalpha` | `isalnum` | `islower` | `isupper` | `isspace` | `tolower` |
|---|---:|---:|---:|---:|---:|---:|---|
| `'a'` | `0` | non-0 | non-0 | non-0 | `0` | `0` | `'a'` |
| `'Z'` | `0` | non-0 | non-0 | `0` | non-0 | `0` | `'z'` |
| `'7'` | non-0 | `0` | non-0 | `0` | `0` | `0` | `'7'` |
| `' '` | `0` | `0` | `0` | `0` | `0` | non-0 | `' '` |
| `'!'` | `0` | `0` | `0` | `0` | `0` | `0` | `'!'` |

Notice how `tolower` leaves `'7'`, `' '`, and `'!'` completely unchanged. Notice also every true result is labelled `non-0`, reminding you never to test `== 1`!

### Bonus classification functions you may meet

`<cctype>` includes a few extra helpers that save manual range checks during text parsing:
- `isxdigit(uc)`: hexadecimal digits `'0'..'9'`, `'a'..'f'`, `'A'..'F'`.
- `ispunct(uc)`: printable punctuation characters (neither space nor letter nor digit).
- `isprint(uc)`: visible printable characters (codes `32..126`, including space).
- `iscntrl(uc)`: non-printable control bytes (`0..31` and `127`, such as `'\n'`, `'\r'`, `'\t'`).

Always keep the `(unsigned char)` cast habit — even inside `isxdigit` or `ispunct` — so no non-ASCII byte can trigger undefined behaviour.

### Extracting numbers embedded inside mixed text

Suppose a line looks like `"item12 costs 350 and tax 40"`, and you want the sum of all embedded integers (`12 + 350 + 40 = 402`). `<cctype>`'s `isdigit` solves it cleanly in one pass:
1. Keep `long long cur = 0, total = 0; bool inNum = false;`.
2. Walk `for (unsigned char uc : line)`:
   - If `isdigit(uc)`: `cur = cur * 10 + (uc - '0'); inNum = true;`.
   - Else if `inNum`: `total += cur; cur = 0; inNum = false;`.
3. **After the loop finishes:** `if (inNum) total += cur;` (do not forget a number touching the very end of the line!).

Watch that final step! Forgetting `if (inNum) total += cur;` after the loop drops the last number `"40"` whenever the line ends with a digit instead of punctuation! That same `isdigit` scanner runs in `O(n)` with zero `stringstream` or `stoi` overhead.

### Handling words with punctuation attached

When reading text word-by-word with `cin >> word`, punctuation sticks onto words (`"hello,"`, `"world!"`, `"(ok)"`). Before counting unique words or comparing them:
- Strip leading/trailing non-letters with `while (!w.empty() && !isalnum((unsigned char)w.back())) w.pop_back();`.
- Lowercase the remaining characters with `toLowerAll(w)`.
- Skip empty tokens left over from standalone punctuation like `"---"`.

Notice how combining `std::string` (`pop_back`), `<cctype>` (`isalnum`, `tolower`), and `(unsigned char)` turns messy real-world text into clean tokens in five lines!

### Quick safety checklist for `<cctype>`

1. Include `<cctype>` (already included by `<bits/stdc++.h>`).
2. Always pass `(unsigned char)c` (or loop `for (unsigned char uc : s)`).
3. Test `if (isdigit(uc))` — never `== 1`.
4. Cast `(char)` on `tolower(uc)` and `toupper(uc)` before printing or passing to `cout`.
5. Assign the result of `tolower` / `toupper` back into your character (`ch = (char)tolower(...)`).

### Checking two common beginner traps with `tolower` / `toupper`

Notice how `tolower` interacts with `std::string`:
- **Works:** `for (char& c : s) c = (char)tolower((unsigned char)c);`
- **Does NOT exist:** `tolower(s)` on a whole `std::string`! `<cctype>` operates on **one single character** at a time. Loop over every char instead (or write a 3-line helper `toLowerAll(s)` once, as in `snippets.cpp`!).
- **Does NOT work for** `string_view`: you cannot modify characters through a `string_view` ([[LNG-11.10]]). Compare `tolower((unsigned char)a[i])` vs `tolower((unsigned char)b[i])` inside the read loop instead.

### Comparing `isdigit` vs `s[i] >= '0' && s[i] <= '9'` on speed and clarity

Both compile to roughly the same tiny machine code under `-O2`:
- `isdigit(uc)` makes intent obvious in complex conditions like `if (!isalnum(uc) && uc != '_')`.
- `'0' <= c && c <= '9'` works even without `<cctype>` and never depends on locale rules.
- Pick whichever reads clearest for the task — and whenever you call `<cctype>`, cast `(unsigned char)` every single time!

### A quick problem pattern: validating variable names

Suppose a task asks whether `s` is a valid C++ identifier. It must be non-empty. It must start with a letter or `'_'`. Every remaining character must be a letter, digit, or `'_'`.
1. Check `if (s.empty()) return false;`.
2. Check first character: `unsigned char first = (unsigned char)s[0]; if (!isalpha(first) && first != '_') return false;`.
3. Check every character: `for (unsigned char uc : s) if (!isalnum(uc) && uc != '_') return false;`.
4. Return `true`.

Every rule reads like plain English. It runs in `O(n)` time and `O(1)` memory. Test all four edge shapes: `"_x2"` (`true`), `"2x"` (`false`), `"a-b"` (`false`), and `""` (`false`).

One bonus check: what if a problem forbids C++ keywords too, or restricts identifier length to `32`? Add `if ((int)s.size() > 32) return false;` right at the top. Each extra rule stays one flat guard line!

### Testing `<cctype>` helpers on empty and boundary strings

Run three tiny mental checks before submitting any `<cctype>` scanner:
- **Empty string** `""`: loop runs `0` times, printing `0` counts cleanly without reading `s[0]`.
- **Single punctuation mark** `"!"`: `isdigit` and `isalpha` are both false, so digits/vowels/consonants all stay `0`.
- **Mixed uppercase + digit** `"A0Z9"`: `A` is vowel, `Z` is consonant, `0` and `9` are digits (`2 1 1`).

### Where the picture breaks

- **Real sorting trays accept any letter in any alphabet.** `<cctype>` checks only English ASCII letters in the default `"C"` locale — accented letters like `'é'` are not matched by `isalpha`!
- **Putting** `'!'` **into a lowercase tray would crash a machine.** In C++, `tolower((unsigned char)'!')` calmly returns `'!'` unchanged — convenient when lowercasing a whole sentence!
- **In real life, "true" means 1.** In `<cctype>`, `isalpha('a')` may return `1024`, so never compare `== 1`.

### Seven small failures

> [!watch] Passing plain signed `char` with non-ASCII bytes into `isdigit` / `isalpha`
> Negative `char` values (other than `EOF`) trigger undefined behaviour. Always cast `(unsigned char)c` or loop `for (unsigned char ch : s)`.

> [!watch] Writing `if (isdigit(uc) == 1)` or `if (isalpha(uc) == true)`
> Standard libraries often return bitmasks like `1024` or `2048`! Write `if (isdigit(uc))` (never `== 1`).

> [!watch] Printing `cout << tolower('A');` expecting `'a'`
> The output is `97`. `tolower` returns an `int`, so that it can also handle the end-of-file value. Storing it in a `char` or in a string is fine, but for direct output write `cout << (char)tolower((unsigned char)'A');`.

> [!watch] Counting consonants with `else consonants++;` instead of `else if (isalpha(uc))`
> Putting `else` directly after checking digits and vowels counts **spaces, commas, and** `'!'` as consonants! Always guard with `isalpha(uc)`.

> [!watch] Calling `tolower(c);` without assigning its return value
> `tolower` does **not** modify `c` in place — it returns the converted character! Write `c = (char)tolower((unsigned char)c);`.

> [!watch] Forgetting uppercase vowels in `isVowel`
> Checking only `'a', 'e', 'i', 'o', 'u'` misses `'A', 'E', 'I', 'O', 'U'`. Lowercase first inside `isVowel`.

> [!watch] Writing `for (unsigned char& ch : s)` expecting it to compile
> `std::string` stores `char`, so `unsigned char&` cannot bind to `char`! Use `for (unsigned char ch : s)` when reading, or `for (char& ch : s)` and cast inside when editing.

### Check yourself

**1. What does** `classify.teach.cpp` **print on** `"A1e! b2I?"`?

<details class="answer">
<summary>Count digits, vowels (either case), and consonants (skip `'!'`, `' '`, `'?'`)</summary>

Digits: `1, 2` (`2`). Vowels: `A, e, I` (`3`). Consonants: `b` (`1`). Output: `2 3 1`.

</details>

**2. Why does** `for (char& ch : s) ch = (char)tolower((unsigned char)ch);` **work, while** `tolower(ch);` **alone does nothing?**

<details class="answer">
<summary>Does `tolower` take a reference or a value?</summary>

`tolower` takes its argument by value and **returns** the converted code — ignoring the return value leaves `ch` untouched.

</details>

**3. What can go wrong with** `if (isalpha((unsigned char)c) == 1)` **on Linux GCC?**

<details class="answer">
<summary>Check what `<cctype>` actually promises to return for true</summary>

`<cctype>` promises only **non-zero** (often `1024`, not `1`!). Comparing `== 1` evaluates to `false` for real letters. Write `if (isalpha((unsigned char)c))`.

</details>

**4. Why does** `cout << toupper('g');` **print** `71` **instead of** `'G'`?

<details class="answer">
<summary>Check the return type of `toupper`</summary>

`toupper` returns `int` (`71`). Cast `(char)toupper((unsigned char)'g')` to print `'G'`.

</details>

**5. What happens on** `isdigit((unsigned char)'5')` **vs** `isdigit(5)`?

<details class="answer">
<summary>Remember `5` is NOT `'5'` (`53`)</summary>

`isdigit((unsigned char)'5')` is **true** (non-zero). `isdigit(5)` tests ASCII code `5` (a control character!), which is **false** (`0`).

</details>

**6. Does** `tolower((unsigned char)'-')` **crash, change** `'-'`**, or return** `'-'` **unchanged?**

<details class="answer">
<summary>Check what `tolower` does to non-uppercase characters</summary>

It returns `'-'` unchanged. Only uppercase letters have a partner, and everything else passes through.

</details>

### Change one thing

Suppose Example 1 must also handle **y** as a vowel **only** when the word has no `a, e, i, o, u` — or add a fourth count for **punctuation** (everything that is not a digit, letter, or space). For the fourth count:

Add `int punct = 0;` and an `else if (!isspace(uc)) punct++;` branch at the end of the `if / else if` chain! On `"Summit 2026: Hello World!"`, spaces (`3`) are skipped and `:` and `!` give `punct = 2`.
