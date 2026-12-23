---
id: LNG-11.08
title: "Reversing a string"
level: L1
hard: false
prereqs: ["LNG-11.07"]
cues: ["reverse string", "std::reverse", "two pointers palindrome", "half-open reverse range", "rotate by reversing", "reverse substring", "in-place swap"]
---

> [!story] Swapping every pair twice and ending up where you started
> A beginner writes a manual reverse loop: `for (int i = 0; i < n; i++) swap(s[i], s[n - 1 - i]);`. They run it on `"hello"` and expect `"olleh"`. Instead, C++ prints `"hello"` — completely unchanged!

Look at what happened:
- `i = 0` swapped `'h'` and `'o'` → `"oellh"`.
- `i = 4` swapped index `4` and index `0` **right back** → `"hello"`!

Running all the way to `n` reverses the string twice and cancels every single swap! Stopping halfway (`i < n / 2` — or walking two indices `l = 0, r = n - 1` inward until `l >= r`) fixes it completely.

### The picture

> [!picture] Two fingers walking inward from both ends
> Place your left finger on the first letter (`l = 0`) and your right finger on the last letter (`r = n - 1`). Swap the two letters under your fingers, then move both fingers one step toward the middle (`l++`, `r--`). Stop the instant your fingers meet or cross (`l >= r`). If the word has an odd length, the middle letter never needs to move!
>
> | With your fingers | In C++ (`l` and `r`) |
> |---|---|
> | Left finger on first letter | `int l = 0;` |
> | Right finger on last letter | `int r = (int)s.size() - 1;` |
> | Swapping the two letters under your fingers | `swap(s[l], s[r]);` |
> | Moving both fingers inward | `l++; r--;` |
> | Stopping when fingers touch or cross | `while (l < r)` |
> | Doing the entire thing in one STL call | `reverse(s.begin(), s.end());` |

![Boxes showing "hello" with left index l = 0 and right index r = 4 swapping inward until l >= r, producing "olleh".](img/reverse.svg)

Look at `img/reverse.svg`. Every swap puts **two** characters into their final reversed spots at once.

### Example 1 · Reversing and checking palindromes

A **palindrome** reads identically forward and backward (`"racecar"`, `"aa"`, `"a"`). Both `reversedCopy` and `isPalin` use the exact same two-finger loop:

{{code: LNG-11/palin.teach.cpp region=palin}}

> [!pause] Trace `l`, `r`, and `s` on `"hello"` step by step
> How many swaps does `"hello"` (length `5`) perform? Which index never moves?

{{trace: LNG-11/palin.trace.md}}

And on `palin.in` (`"racecar"`):

{{trace: LNG-11/palin.run.md}}

Look at the tiny contest version using `std::reverse` (from `<algorithm>`, included by `<bits/stdc++.h>`):

{{code: LNG-11/palin.contest.cpp}}

Notice the **difference in memory** between those two palindrome checks!
- `isPalin` compares `s[l]` and `s[r]` **in place** using `O(1)` extra memory — and stops on the **very first mismatch**!
- `string r = s; reverse(...); s == r;` allocates a full copy (`O(n)` extra memory) and is super short to write when `n <= 10^6`.

Both versions agreed across 1,000 random strings and 5 edge cases (`"a"`, `"aa"`, `"ab"`, `"racecar"`, and case-sensitive `"AbBa"`).

### Reversing only a slice `[l, r]` (watch `+ 1`!)

`std::reverse(first, last)` uses a **half-open** range `[first, last)` — `first` is included, `last` is **excluded**!

So to reverse `0`-based **inclusive** substring `[l, r]`, pass `r + 1` on the right:

{{code: LNG-11/snippets.cpp region=revsub}}

Trace `reverseRange("abcdef", 1, 4)`:
- `s.begin() + 1` points at `'b'`.
- `s.begin() + 4 + 1` points at `'f'` (one past `'e'`).
- Reversed slice `"bcde"` becomes `"edcb"`, leaving `"aedcbf"`.

Forget that `+ 1`, and `reverse(s.begin() + l, s.begin() + r)` silently leaves `s[r]` unreversed!

### Example 2 · Checking a sentence palindrome (ignoring case and punctuation)

Suppose a problem says: *"Ignore spaces, punctuation, and letter case. Is this line a palindrome?"*

You have **two clean** `O(n)` **ways**:
1. **Filter first:** build `string clean;` keeping only `isalnum(uc)` characters lowercased via `tolower(uc)` ([[LNG-11.04]]), then call `isPalin(clean)`! Uses `O(n)` extra memory and is impossible to mess up.
2. **Skip in place (**`O(1)` **extra memory):** keep `l = 0, r = n - 1`. While `l < r`, skip non-alphanumeric chars on the left (`while (l < r && !isalnum((unsigned char)s[l])) l++;`) and on the right (`while (l < r && !isalnum((unsigned char)s[r])) r--;`). Then compare `tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])`.

Trace `"A man, a plan, a canal: Panama!"` — filtering produces `"amanaplanacanalpanama"`, which matches forward and backward (`true`!). Trace `"  !"` — both inner loops meet at `l == r` and cleanly return `true` (empty filtered string is a palindrome).

### Reversing words in a sentence (two reversals vs `stringstream`)

To reverse the **order of words** (`"one two three"` → `"three two one"`):
1. Tokenise into `vector<string> words;` using `stringstream` ([[LNG-11.02]]).
2. Call `reverse(words.begin(), words.end());`.
3. Print joined by single spaces (`if (i > 0) cout << ' '; cout << words[i];`).

To reverse the **letters inside each word** while keeping word order (`"one two"` → `"eno owt"`), call `reverse(w.begin(), w.end());` on each token instead! Both take `O(total chars)` time.

### Watch `rbegin()` / `rend()` for read-only reverse walks

When you want to **print or scan** a string backward without modifying it, write a plain index loop:
- `for (int i = (int)s.size() - 1; i >= 0; i--)` — crystal clear, signed `int` never underflows on `""`!
- With unsigned `size_t`, the condition `i >= 0` is always true. Instead try `for (size_t i = s.size(); i > 0; --i)` and read `s[i - 1]`. For an empty string the loop never enters. For a one-letter string it reads position zero once.

### The classic 3-reverse rotation trick (bonus!)

Want to rotate a string **left** by `k` positions (`"abcdef"` rotated left by `2` → `"cdefab"`) in `O(n)` time and `O(1)` extra space?
1. Reduce `k %= n;` (guard `n == 0` first!).
2. Reverse `[0, k)`: `"bacdef"`.
3. Reverse `[k, n)`: `"bafedc"`.
4. Reverse `[0, n)`: `"cdefab"`!

Zero extra buffer needed! (Or STL shortcut: `std::rotate(s.begin(), s.begin() + k, s.end());`.)

> [!why] Why reversing only up to `l < r` visits every mirrored pair once
> Mirror index `i` pairs with `n - 1 - i`.
>
> - For any `i < n / 2`, we have `i < n - 1 - i` — the left half pairs bijectively with the right half.
> - Calling `swap(s[l], s[r])` places `s[r]` into slot `l` and `s[l]` into slot `r`, finishing **both** positions permanently.
> - When `n` is odd, the lone centre index `n / 2` is its own mirror (`n - 1 - n/2 == n/2`) and stays untouched.
> - Continuing past `l >= r` swaps every pair a **second** time, undoing the entire reversal!
> - Total swaps = $\lfloor n / 2 \rfloor$. On `"hello"` (`n = 5`), that is $\lfloor 5 / 2 \rfloor = 2$ swaps — matching `palin.trace.md` row for row!

### What it costs

| Task | Time | Extra memory |
|---|---|---:|
| `reverse(s.begin(), s.end())` | `O(n)` ($\lfloor n/2 \rfloor$ swaps) | `O(1)` |
| `isPalindrome(s)` (two pointers) | `O(n)` (exits on first mismatch) | `O(1)` |
| `string r = s; reverse(...); s == r;` | `O(n)` | `O(n)` copy |
| Reverse inclusive slice `[l, r]` | `O(r - l + 1)` | `O(1)` |

### Notice: `std::reverse` returns `void`!

Beginners coming from Python (`s[::-1]`) often write `cout << reverse(s.begin(), s.end());` or `string r = reverse(...);`. That **fails to compile**! `std::reverse` modifies `s` **in place** and returns `void`. Call `reverse(s.begin(), s.end());` on its own line, then print `s` (or copy `string r = s;` first if you still need the original!).

### Checking `s == reversed(s)` vs shifting a number's digits

Numeric palindromes (like `12321` vs `12310`) become effortless with `to_string` ([[LNG-11.09]]) + `isPalin`:
1. Convert `string s = to_string(x);`.
2. Call `isPalin(s)` directly — no `% 10` digit reversal overflow worries!
3. Watch **negative** numbers: `to_string(-121)` gives `"-121"`, whose reverse is `"121-"` (`false`!). Most problems agree negative numbers are not palindromes.
4. Watch **trailing zeros**: `120` reversed as text is `"021"` (`false`, matches `120 != 21`!).

### Reversing only certain positions (even indices, or vowels only!)

The exact same two-finger pattern adapts cleanly when only **selected** characters swap! For example, *"reverse only the vowels in `s`, leaving consonants in place"* (`"hello"` → `"holle"`):
1. Start `l = 0, r = (int)s.size() - 1;`.
2. Advance `while (l < r && !isVowel(s[l])) l++;`.
3. Retreat `while (l < r && !isVowel(s[r])) r--;`.
4. Swap `swap(s[l], s[r]); l++; r--;`.

Every character is touched at most once (`O(n)` time, `O(1)` extra space!). Remember to check `l < r` inside **both** inner `while` loops so the fingers never walk past each other on a string with zero vowels!

### Printing a string mirrored around its middle

Suppose a problem asks for an even palindrome made from `s` (for example, `"abc"` → `"abccba"`):
1. Copy `string tail = s;`.
2. Call `reverse(tail.begin(), tail.end());`.
3. Print `s + tail` (`"abccba"`).

For an **odd** palindrome sharing the last character (`"abc"` → `"abcba"`): copy `tail`, reverse `tail`, and print `s + tail.substr(1)` (guard `!s.empty()` first!).

### Checking whether one string is a rotation of another (bonus!)

Is `"defabc"` a rotation of `"abcdef"`? Concatenating `a + a` (`"abcdefabcdef"`) contains **every** cyclic rotation of `a` as a contiguous substring! So if `a.size() == b.size()`, check `(a + a).find(b) != string::npos`. Two lines, zero manual shifting loops!

### Watch `s.reverse()` (does NOT exist in C++!)

Python has `list.reverse()`. Java has `StringBuilder.reverse()`. In C++, `std::string` has **no** `.reverse()` member method! Writing `s.reverse();` fails to compile. Always call the free algorithm `reverse(s.begin(), s.end());` from `<algorithm>`.

### Reversing numbers vs reversing digits cleanly

Notice one subtle difference when reversing a string representation of a signed integer:
- Input `"-42"`: naive `reverse` produces `"24-"`.
- Fix: if `s[0] == '-'`, call `reverse(s.begin() + 1, s.end());` to keep the minus sign pinned at index `0` (`"-24"`).
- Input `"1200"`: reversing produces `"0021"`. Passing through `stoll` strips leading zeros and yields `21` ([[LNG-11.09]]).

### Checking reverse-equality without extra allocations

Compare `s.size()` first when checking whether `a` is the reverse of `b`.
- If `a.size() != b.size()`, return `false` immediately in `O(1)`.
- Else loop `for (int i = 0; i < n; i++) if (a[i] != b[n - 1 - i]) return false;`.
- Zero heap allocation! Exits on the very first mismatch! Notice this exact loop handles `""` (`true`), `"a"` vs `"a"` (`true`), and `"ab"` vs `"ba"` (`true`) with zero special cases.

### Where the picture breaks

- **An empty word has no last character.** Start with `l = 0` and `r = s.size()` and treat `r` as the first position beyond the word. Only compare `s[l]` with `s[r - 1]` while `l < r`. The empty word needs no special index.
- **When checking a palindrome, real fingers might skip spaces and capitals.** In C++, `s[l] == s[r]` checks exact bytes — `"AbBa"` is **NOT** a palindrome unless you lowercase first (and filter non-letters if asked!).

### Seven small failures

> [!watch] Looping `for (int i = 0; i < n; i++) swap(s[i], s[n - 1 - i]);`
> Swaps every pair **twice**, returning the original string unchanged! Stop at `i < n / 2` or use `while (l < r)`.

> [!watch] Writing `cout << reverse(s.begin(), s.end());`
> `std::reverse` modifies in place and returns `void` — fails to compile! Call it on its own line first.

> [!watch] Forgetting `+ 1` on `reverse(s.begin() + l, s.begin() + r + 1)`
> `std::reverse` uses half-open `[first, last)`. Omitting `+ 1` leaves index `r` unreversed!

> [!watch] Subtracting one from an empty string’s size
> If the string is empty, `s.size() - 1` wraps to the largest value of the unsigned size type. Keep the right boundary exclusive until you have checked that at least one character remains.

> [!watch] Building a reversed copy with `r = c + r;`
> Prepending inside a loop takes `O(n^2)` TLE ([[LNG-11.05]]). Append with `push_back` from `n - 1` down to `0` or copy and call `std::reverse`.

> [!watch] Forgetting to check `s == r` after overwriting `s` in place
> Calling `reverse(s.begin(), s.end());` destroys the original order, so comparing `s` to itself is useless! Save `string orig = s;` first — or use `isPalin(s)` directly.

> [!watch] Assuming `"A man, a plan..."` or `"AbBa"` passes raw `isPalin`
> Raw `s[l] != s[r]` is case-sensitive and includes spaces/punctuation. Filter and lowercase first when the statement says to ignore them.

### Check yourself

**1. How many swaps does** `while (l < r)` **make for strings of length** `0`**,** `1`**,** `2`**,** `5`**, and** `6`?

<details class="answer">
<summary>Plug into $\lfloor n / 2 \rfloor$</summary>

`0`, `0`, `1`, `2` and `3`: always `n / 2`, and a middle letter stays where it is.

</details>

**2. Trace** `reverseRange("abcdef", 1, 4)` **from** `snippets.cpp`**. Why is** `+ 1` **required?**

<details class="answer">
<summary>Check which index `s.begin() + 4` points to (half-open rule)</summary>

It returns `"aedcbf"`. Because `std::reverse` stops **before** its second iterator, `s.begin() + 4 + 1` includes index `4` (`'e'`) and stops at index `5` (`'f'`).

</details>

**3. Why does** `for (int i = 0; i < n; i++) swap(s[i], s[n - 1 - i]);` **print** `"hello"` **unchanged?**

<details class="answer">
<summary>Notice `i = 0` swaps `(0, 4)`, then what does `i = 4` do?</summary>

The second half swaps every pair a **second** time, undoing the first half completely! Stop at `i < n / 2`.

</details>

**4. What happens if you call** `string r = reverse(s.begin(), s.end());`?

<details class="answer">
<summary>Check the return type of `std::reverse`</summary>

Compile error! `std::reverse` returns `void` and modifies `s` in place. Copy `string r = s;` first, then call `reverse(r.begin(), r.end());`.

</details>

**5. Rotate** `"abcdef"` **left by** `2` **using the 3-reverse method. Show the string after each of the 3 reversals.**

<details class="answer">
<summary>Reverse `[0, 2)`, then `[2, 6)`, then `[0, 6)`</summary>

1. `"bacdef"` (`[0, 2)`). 2. `"bafedc"` (`[2, 6)`). 3. `"cdefab"` (`[0, 6)`).

</details>

**6. Is** `isPalin("RaceCar")` **true or false? How do you make it case-insensitive?**

<details class="answer">
<summary>Compare `'R'` and `'r'` in ASCII</summary>

`false` (`'R' != 'r'`). Compare `tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])` inside the loop (zero extra copy!).

</details>

### Change one thing

Suppose a problem allows deleting **at most one character** to turn `s` into a palindrome (*"almost palindrome"*). How do you reuse `isPalin` in `O(n)`?

Walk `l = 0, r = n - 1` inward until the **first mismatch** `s[l] != s[r]`. If no mismatch appears, return `true`! Otherwise, either skipping `l` (`check(l + 1, r)`) or skipping `r` (`check(l, r - 1)`) must be a palindrome. Because you check at most two linear subranges, total time stays strictly `O(n)`!
