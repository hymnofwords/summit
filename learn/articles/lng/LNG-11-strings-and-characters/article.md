## The 60-second version

A `std::string` stores a sequence of `char` values. **Decide what the input means before you read it.** A name may fill a line, a word ends at whitespace, and a number like `007` may need to keep its zeros.

- Index `0..n-1` with signed `int n = (int)s.size();`, use single quotes `'a'` for chars, and guard `empty()` before `front()`, `back()`, or `pop_back()` ([[LNG-11.01]]).
- Use `cin >> s` for words and `getline(cin, line)` for whole lines. `cin >> ws` skips blank lines and leading spaces, so use it only when those can be discarded ([[LNG-11.02]]).
- Map digits with `c - '0'` and letters with `c - 'a'` (or `c - 'A'`), never assume `'Z'` touches `'a'`, and reduce shifts via `((k % 26) + 26) % 26` ([[LNG-11.03]]).
- Cast `(unsigned char)` before every `<cctype>` call, test non-zero (never `== 1`), and cast `(char)` when printing `tolower` / `toupper` ([[LNG-11.04]]).
- Append with `s += c;` (or `push_back`) for `O(n)` total time — never `s = s + c;` or `s = c + s;` in a loop ([[LNG-11.05]]).
- Slice with `s.substr(pos, len)` (`R - L + 1` for inclusive `[L, R]`), and check `s.find(...) != string::npos` (never `>= 0`) ([[LNG-11.06]]).
- Compare numbers as strings by stripping leading zeros and comparing `.size()` before `<` ([[LNG-11.07]]).
- Reverse in place with `reverse(s.begin(), s.end())` (or `l < r` two pointers); use `r + 1` for inclusive `[l, r]` slices ([[LNG-11.08]]).
- Convert with `stoi` (up to `2e9`) or `stoll` (up to `9e18`); keep `20+`-digit integers as `std::string` ([[LNG-11.09]]).
- *(L3)* Use `std::string_view` by value for zero-copy `O(1)` read-only slices, and never let a view outlive its owning string ([[LNG-11.10]]).

## Use this when

**You are on Ladder day 39.** Read [[LNG-11.01]] and [[LNG-11.02]], then start task 01 (`Clean & count a line`). Check what happens if the second line starts with spaces.

**You are on Ladder day 40.** Read [[LNG-11.03]], [[LNG-11.04]], and [[LNG-11.05]], then solve task 02 (`Cyclic Caesar shift`). Practise `c - 'a'`, `(unsigned char)` casts, and `+=` inside loops.

**You are on Ladder day 43.** Read [[LNG-11.06]] and [[LNG-11.07]], then solve tasks 03 and 04 (`Overlapping substring finder` and `Huge numeric max`). Focus on `pos + 1` vs `pos + pat.size()`, `!= string::npos`, and length-first numeric comparisons.

**You are on Ladder day 44.** Read [[LNG-11.08]] and [[LNG-11.09]]. Practise `reverse`, two-pointer palindromes, `stoll`, and digit processing for `1000`-digit numbers. Return to [[LNG-11.10]] later at L3 when building fast parsers.

**Your program reads an empty line after** `cin >> n`. Add `>> ws` to `getline(cin >> ws, line)` (or `cin.ignore(...)` when leading spaces matter): [[LNG-11.02]].

**A loop times out on** `n = 100,000` **even though it looks** `O(n)`. Check for `s = s + c`, `s = c + s`, or `s.substr(...)` inside a loop: [[LNG-11.05]], [[LNG-11.06]].

`"9"` **beats** `"10"`**, or** `"Zebra"` **beats** `"apple"`. Strings compare by ASCII code left to right; strip leading zeros and compare `.size()` first for numbers, or lowercase first for case-insensitive text: [[LNG-11.07]].

`stoi` **crashes with** `std::out_of_range`. Switch to `stoll` (19 digits) or keep the value as `std::string` (20+ digits): [[LNG-11.09]].

**Not this article:**
- Arrays, vectors, and frequency arrays: [[LNG-10]].
- Functions and passing `const string&`: [[LNG-09]].
- Fast I/O (`sync_with_stdio`, `cin.tie`): [[LNG-02.02]], [[LNG-03.05]].
- Pattern matching (KMP, Z-function, hashing) and harder string problems: `STR-01` and `STR-02`.

## When you're stuck on a problem like this

Walk down these eight questions in order. Stop at the first one that exposes the bug.

1. **Did I cast** `int n = (int)s.size();` **before subtracting** `1` **or** `k`? Check every `s.size() - ...` for unsigned underflow ([[LNG-11.01]]).
2. **Did** `getline` **follow** `cin >>`**, or could lines end with Windows** `'\r'`? Add `>> ws` (or `cin.ignore`) and pop trailing `'\r'` ([[LNG-11.02]]).
3. **Did I mix** `'a'` **and** `"a"`**, or assume** `'Z'` **touches** `'a'` **in ASCII?** Separate uppercase and lowercase checks, and guard negative `% 26` ([[LNG-11.03]]).
4. **Did I pass** `(unsigned char)` **to** `<cctype>` **and avoid** `== 1`? Also cast `(char)` on `tolower` / `toupper` before printing ([[LNG-11.04]]).
5. **Is** `s = s + ...` **or** `s = ... + s` **hiding inside a loop?** Switch to `s += ...` or append backward and reverse once ([[LNG-11.05]]).
6. **Did I pass LENGTH (**`R - L + 1`**) to** `substr`**, and test** `find(...) != string::npos`? Never test `find(...) >= 0` ([[LNG-11.06]]).
7. **Is the comparison dictionary order or numeric order, case-sensitive or insensitive?** Strip leading zeros and check `.size()` for huge integers ([[LNG-11.07]]).
8. **Does** `reverse` **stop at** `r + 1`**, and can the number exceed** `int` **/** `long long`? Switch `stoi` → `stoll` → `std::string` ([[LNG-11.08]], [[LNG-11.09]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Safe signed length | `int n = (int)s.size();` |
| Read the next line after `cin >> n` | `cin.ignore(numeric_limits<streamsize>::max(), '\n'); getline(cin, line);` |
| Digit char ↔ `0..9` | `c - '0'` / `(char)('0' + d)` |
| Lowercase letter ↔ `0..25` | `c - 'a'` / `(char)('a' + i)` |
| Cyclic shift (works for negative `k`) | `k = ((k % 26) + 26) % 26; (char)('a' + (c - 'a' + k) % 26)` |
| Safe `<cctype>` loop | `for (unsigned char uc : s)` (test `isdigit(uc)`, never `== 1`) |
| `O(n)` string building | `out.reserve(n); out += ch;` |
| Inclusive `0`-based `[L, R]` slice | `s.substr(L, R - L + 1)` |
| Overlapping occurrences of `pat` | `pos = t.find(pat, pos + 1)` while `pos != string::npos` |
| Numeric compare (no leading zeros) | `a.size() != b.size() ? a.size() < b.size() : a < b` |
| Reverse inclusive `[l, r]` | `reverse(s.begin() + l, s.begin() + r + 1);` |
| Big integer `N mod m` | `rem = (rem * 10 + (c - '0')) % m;` |
| Zero-copy slice (L3) | `string_view sv = string_view(s).substr(pos, len);` |

**The three most common bugs.** Reading `""` with `getline` right after `cin >> n` (or leaving Windows `'\r'`). Writing `s = s + c` in a loop (`O(n^2)` TLE) or `s.find(p) >= 0` (always true!). Passing an end index to `substr(pos, len)` or comparing numeric strings directly with `<` (`"9" > "10"`).

### Practice assignment · Four problems

Each task asks for one complete C++20 program practising line reading and `<cctype>` classification (01), cyclic ASCII shifting (02), overlapping `find` search (03), and huge numeric string comparison (04). Plan about an hour for all four.

**Run your code locally.** Open `learn/work/LNG-11/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Clean & count a line

Read an integer `n` on line 1, then a full line of mixed text on line 2 (may contain spaces, digits, letters, and punctuation). Print `n digits vowels consonants` on line 1. On line 2, print only the digits and letters from the line, with all letters lowercased.

**Sample input**

```input
3
Summit 2026: Hello World!
```

**Sample output**

```output
3 4 5 11
summit2026helloworld
```

<details class="spoiler">
<summary>Hint for 01</summary>

After reading `n`, discard the rest of its line once. Read the next line with `getline(cin, line)`. Loop with `for (unsigned char uc : line)` and test `isdigit(uc)` and `isalpha(uc)` separately so punctuation never counts as a consonant.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — All vowels (mixed case)

```input
1
AEIOUaeiou
```

```output
1 0 10 0
aeiouaeiou
```

**Test 2** — All digits

```input
5
12345
```

```output
5 5 0 0
12345
```

**Test 3** — Punctuation and spaces only (empty line 2)

```input
2
---   !!!
```

```output
2 0 0 0
```

**Test 4** — Mixed letters and digits

```input
4
a1B2c3
```

```output
4 3 1 2
a1b2c3
```

</details>

<details class="spoiler">
<summary>02 · Cyclic Caesar shift (open when ready)</summary>

Read an integer shift `k` (`-10^9 <= k <= 10^9`) on line 1, then a word `s` (no spaces) on line 2. Shift every lowercase letter cyclically within `'a'..'z'`, every uppercase letter within `'A'..'Z'`, and leave digits and punctuation unchanged.

**Sample input**

```input
3
Abz-9!
```

**Sample output**

```output
Dec-9!
```

<details class="spoiler">
<summary>Hint for 02</summary>

Reduce `k = ((k % 26) + 26) % 26;` once up front so negative shifts wrap properly! Check lowercase and uppercase in separate `if` branches (never `c >= 'A' && c <= 'z'`).

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Negative shift `k = -1` wrapping `'a'` and `'A'`

```input
-1
aAzZ0
```

```output
zZyY0
```

**Test 2** — Full cycle `k = 26`

```input
26
HelloWorld
```

```output
HelloWorld
```

**Test 3** — Zero shift `k = 0`

```input
0
Az09!
```

```output
Az09!
```

**Test 4** — Large negative shift `k = -1000`

```input
-1000
Summit_2026!
```

```output
Giaawh_2026!
```

</details>

</details>

<details class="spoiler">
<summary>03 · Overlapping substring finder (open when ready)</summary>

Read two words: `text` and `pat` (case-sensitive). Find every `0`-based index where `pat` appears inside `text` (**overlapping matches allowed**). If `pat` never appears, print `0 -1`. Otherwise print `count firstIndex lastIndex`.

**Sample input**

```input
ababa
aba
```

**Sample output**

```output
2 0 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Loop `size_t pos = text.find(pat, 0);` while `pos != string::npos`, advancing with `pos = text.find(pat, pos + 1);` (not `pos + pat.size()`!).

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Overlapping `"aa"` inside `"aaaa"`

```input
aaaa
aa
```

```output
3 0 2
```

**Test 2** — Not found (`0 -1`)

```input
hello
world
```

```output
0 -1
```

**Test 3** — Case mismatch (`AbAbA` vs `aba`)

```input
AbAbA
aba
```

```output
0 -1
```

**Test 4** — Pattern longer than text

```input
a
aaa
```

```output
0 -1
```

</details>

</details>

<details class="spoiler">
<summary>04 · Huge numeric max (open when ready)</summary>

Read `n` non-negative integers (each may have up to `1000` digits and optional leading zeros!). Print the largest integer after stripping any leading zeros (keep `"0"` for zero).

**Sample input**

```input
2
9
10
```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 04</summary>

Keep every number as a `std::string` (never `stoll`!). Strip leading zeros while keeping at least one character (`while (i + 1 < s.size() && s[i] == '0') i++;`), then compare `.size()` first and `<` on equal length.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Leading zeros with `"0000"`

```input
3
007
0000
012
```

```output
12
```

**Test 2** — `"00099"` vs `"100"`

```input
2
00099
100
```

```output
100
```

**Test 3** — `24`- and `25`-digit integers (far past `long long`)

```input
3
999999999999999999999999
1000000000000000000000000
42
```

```output
1000000000000000000000000
```

**Test 4** — All zeros (`000` and `0`)

```input
2
000
0
```

```output
0
```

</details>

</details>

### Where to return if you get stuck

- **Problem 01** (reading lines, `<cctype>`, `+=`): [[LNG-11.02]], [[LNG-11.04]], [[LNG-11.05]].
- **Problem 02** (ASCII math & negative `% 26`): [[LNG-11.03]].
- **Problem 03** (`find`, `string::npos`, overlapping): [[LNG-11.06]].
- **Problem 04** (leading zeros, length-first compare, beyond `stoll`): [[LNG-11.07]], [[LNG-11.09]].
