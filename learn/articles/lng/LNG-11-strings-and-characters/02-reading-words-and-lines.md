---
id: LNG-11.02
title: "Reading words and lines"
level: L1
hard: false
prereqs: ["LNG-11.01", "LNG-03.05"]
cues: ["cin >> s", "getline", "cin >> ws", "leftover newline", "CRLF \\r", "reading until EOF", "tokenizing with stringstream", "gets removed"]
---

> [!story] The missing sentence right after `cin >> n`
> A problem gives an integer `n` on line 1 (`3`), followed by a full sentence with spaces on line 2 (`hello world`). The code runs `cin >> n;` and then `getline(cin, line);`. Instead of reading `"hello world"`, `line` comes back **completely empty** (`len = 0`)!
>
> {{code: LNG-11/getline-bug.cpp region=bug}}

{{trace: LNG-11/getline-bug.run.md}}

`cin >> n` reads the digit `3` and **stops right before the newline** `'\n'`. That leftover `'\n'` sits waiting at the front of the input stream. The very next line, `getline(cin, line)`, sees `'\n'` immediately, decides the line is finished, swallows it, and hands you `""` — never touching `"hello world"`!

Every text problem starts with one choice: **do I want the next single word (no spaces), or the entire line (spaces included)?** Pick the right reader, clear leftover newlines cleanly, and strip stray Windows `'\r'` bytes.

### The picture

> [!picture] Two ways to read a recipe card
> - `cin >> word` acts like reading **one word at a time** with a highlighter. It skips blank spaces and empty lines, highlights until the next space or newline, and pauses right at the gap.
> - `getline(cin, line)` drags a ruler across **one whole line** from where your finger currently sits up to the end-of-line mark (`'\n'`). If your finger stopped right in front of `'\n'`, the ruler grabs zero letters!
>
> | Reading habit | In C++ | Skips leading spaces? | Keeps inner spaces? |
> |---|---|---|---|
> | One word at a time | `cin >> s` | **Yes** | No (stops at space) |
> | One full line | `getline(cin, s)` | No | **Yes** (stops at `'\n'`) |
> | Swallow blanks, then full line | `getline(cin >> ws, s)` | **Yes** | **Yes** |
> | Read until end of file | `while (getline(cin, s))` | No | **Yes** |

![Two panels comparing cin >> s stopping at the first space versus getline reading the entire line until newline, plus the leftover newline trap after cin >> n.](img/read-str.svg)

Look at the red line at the bottom of `img/read-str.svg`. Windows text files end lines with two bytes (`\r\n`). On Linux judges, `getline` strips `'\n'` and leaves a sneaky invisible `'\r'` stuck at `line.back()`!

### When leading whitespace can be skipped

Watch what changes when we add `>> ws` and pop a trailing `'\r'`:

{{code: LNG-11/getline-fixed.cpp region=fixed}}

On the exact same input (`3\nhello world`):

{{trace: LNG-11/getline-fixed.run.md}}

Use `std::ws` only when you are allowed to skip **all** leading whitespace, including blank lines. If each line is a record, discard only the remainder of the header line. Remove a final carriage return only when the file format uses it as part of the line ending ([[LNG-03.05]]).

For ASCII art or indented text, keep the leading spaces. After `cin >> n`, skip only the rest of the header with `cin.ignore(numeric_limits<streamsize>::max(), '\n');`. Then use `getline(cin, line);`.

Here is the reusable helper from `snippets.cpp`:

{{code: LNG-11/snippets.cpp region=readclean}}

### Reading unknown counts of words or lines (until EOF or sentinel)

`CP4-1` §1.5 highlights reading text lines until a sentinel marker (like `"......."`) or EOF [[book:CP4-1:61|(CP4-1, p. 31)]]:
- **Every word until EOF:** `while (cin >> word) { ... }`. It stops cleanly when input ends ([[LNG-03.04]]).
- **Every line until EOF:** `while (getline(cin, line)) { ... }`. It keeps empty lines intact.
- **Stop at a sentinel prefix:** inside the loop, check `if (line.starts_with(".......")) break;` (C++20).

**Never** use C's old `gets()` (`MC` Takeaway 8.4.5 #1 [[book:MC:135|(MC, p. 123)]]). It had no length limit and caused major security crashes. Both C11 and C++14 deleted it. `getline(cin, s)` handles lines of any length safely (`CP4-1` §1.5 task 6 [[book:CP4-1:62|(CP4-1, p. 32)]]).

### Example 2 · Splitting simple comma-separated fields

For `"apple,banana,cherry"`, pass a comma as the third argument of `getline`. Before using the same loop for a file format, ask two questions. Can a field contain a quoted comma? Does a trailing comma mean that there is a final empty field? This helper assumes no quoting and drops a trailing empty field. For `"a,,b,"` it returns `"a"`, `""` and `"b"`. If a fourth empty field matters, record it separately.

{{code: LNG-11/snippets.cpp region=splitcomma}}

Trace three subtle cases of `splitDelim`:
- `"a,b,c"` with `','` returns `{"a", "b", "c"}` (`3` items).
- `"new york,los angeles"` with `','` returns `{"new york", "los angeles"}`. Spaces inside items stay untouched!
- `""` (empty line) returns `{}` (`0` items). `",a"` returns `{"", "a"}`.

### Handling mixed lines (`int`, then `getline`, then `int`)

Watch what happens when an input alternates numbers and full sentences:
1. Read `int id; cin >> id;` (stops before `'\n'`).
2. Read `string name; getline(cin >> ws, name);` (`ws` clears the `'\n'`; `getline` eats the sentence's own `'\n'`).
3. Read `int score; cin >> score;` (works cleanly right after `getline`!).
4. Repeat for the next record.

`getline` starts exactly where the previous read stopped. A normal `>>` read skips leading whitespace. That difference explains why the order matters.

### Handling multi-line paragraphs (joining lines with spaces)

`CP4-1` §1.5 task 1 [[book:CP4-1:61|(CP4-1, p. 31)]] reads several lines until `"......."` and joins them into one long string `T` with single spaces between lines. Keep a boolean `bool first = true;`:
- Before appending each non-empty line, if `!first`, run `T += ' ';`.
- Run `T += line;` and set `first = false;`.
- Never append a trailing space after the last line!

That avoids trailing-space bugs cleanly on single-line and multi-line inputs alike.

### Choosing the right input pattern in 3 seconds

| Problem wording | Use this |
|---|---|
| "`n` words separated by spaces or newlines" | `for (int i = 0; i < n; i++) cin >> s;` |
| "`n`, then a sentence with spaces" | `cin >> n; getline(cin >> ws, line);` |
| "`n`, then `n` indented ASCII-art lines" | `cin >> n; cin.ignore(LLONG_MAX, '\n');` then `getline` |
| "Lines separated by commas" | `stringstream ss(line); while (getline(ss, tok, ','))` |
| "Read until `0` / `END` / EOF" | `while (getline(cin, line) && line != "END")` |

### Splitting a full line into words (`stringstream`)

Once `getline` gives you `"I love competitive programming"`, wrap it in a `stringstream` (`CP4-1` §1.5 task 4 [[book:CP4-1:62|(CP4-1, p. 32)]]). Extract tokens with `>>` (`PAPS` §3.8.1 [[book:PAPS:76|(PAPS, pp. 64–65)]]). Loop `while (ss >> word) tokens.push_back(word);`. It runs in `O(line.size())` and collapses extra spaces automatically.

To split on punctuation too (such as periods or commas), replace `.` and `,` with `' '` first. Then run the exact same `stringstream` loop.

> [!why] Why `getline` handles arbitrarily long lines while `cin >>` ignores extra spaces
> Both readers share the same underlying buffer (`cin.rdbuf()`), yet stop on different rules:
>
> - `cin >> s` loops: skip all whitespace (`' '`, `'\t'`, `'\n'`, `'\r'`), then read non-whitespace until the next whitespace character (leaving that stop character unread in the buffer!).
> - `getline(cin, s)` loops: read **every** character (including spaces!) until `'\n'` or EOF, consuming and discarding the `'\n'` so it is not left behind for the next `getline`.
> - **That explains the asymmetry:** `getline` after `getline` works seamlessly because the first `getline` ate its `'\n'`. Only `getline` after `>>` hits a leftover `'\n'`!

### What it costs

Both `cin >> s` and `getline(cin, s)` run in `O(total characters read)` time. With `ios::sync_with_stdio(false); cin.tie(nullptr);` ([[LNG-02.02]]), reading `10^6` characters finishes in roughly `10–30 ms`. Without fast I/O, reading `10^6` characters can take `10×` longer.

### Two extra line-reading traps in multi-case contests

1. **Trailing spaces or tabs at the end of a line.** Some judges leave `"hello   \n"` with trailing spaces. When exact equality `line == "hello"` matters, trim the end. Loop `while (!line.empty() && isspace((unsigned char)line.back())) line.pop_back();`. That removes trailing `' '`, `'\t'`, and Windows `'\r'` all at once!
2. **Blank lines between test cases.** Suppose input puts a blank line between test cases. Plain `getline(cin, line);` reads that blank line and shifts later cases off by one. Skip empties with `while (getline(cin, line) && line.empty()) {}`. Or use `getline(cin >> ws, line);` when leading spaces do not matter.

### Checking local files vs online judges

On your own Windows machine, creating test files in Notepad or VS Code often saves `\r\n` (CRLF) line endings. Most Linux online judges store `\n` (LF), yet occasionally an older contest archive still contains `\r\n`! Writing the `'\r'` strip check once in your helper guarantees your local run and judge run behave identically — zero surprise Wrong Answers where `"YES\r"` fails to equal `"YES"`.

### Debugging invisible whitespace characters

When a line looks right on screen yet `line == expected` returns `false`, print both its **length** and **bracketed text**:
- `cerr << "len=" << line.size() << " [" << line << "]\n";`
- If `"hello"` prints `len=6 [hello]`, an invisible `'\r'` or trailing space is hiding inside!
- Print `(int)(unsigned char)line.back()` to reveal the exact culprit (`13` = `'\r'`, `32` = `' '`, `9` = `'\t'`).

Remember to remove debug `cerr` lines (or guard them inside `#ifdef LOCAL`) before submitting!

### Reading lines of unknown length in C++ vs C

Old C textbooks allocate a fixed buffer like `char buf[100];` and call `fgets(buf, 100, stdin);` (`MC` §8.4.5 [[book:MC:135|(MC, p. 123)]]). If a test line has `200,000` characters, `fgets` cuts it into pieces! In C++, `getline(cin, line)` grows the `std::string` buffer automatically. Whether the line holds `3` letters or `3,000,000` letters, it arrives intact in one single call (`CP4-1` §1.5 task 6 [[book:CP4-1:62|(CP4-1, p. 32)]]).

### Quick check: `cin >> word` inside a `while` loop

Suppose a file holds an unknown number of space-separated words across multiple lines. Loop `while (cin >> word) { ... }`. It skips spaces, tabs, and blank lines automatically. It stops cleanly at end-of-file (EOF) with zero extra flags. When testing in a terminal by hand, press `Ctrl+Z` then `Enter` on Windows (or `Ctrl+D` on Linux/macOS) to send EOF!

### One subtle detail about `cin >> ws`

Notice `cin >> ws` skips **every** blank line before the next text. Suppose a problem allows an **intentionally empty line** right after `cin >> n;`. Using `cin >> ws` would skip right past that empty line onto line 3! In that rare case, use `cin.ignore(numeric_limits<streamsize>::max(), '\n');` once, then call `getline(cin, line);`. That preserves the empty line cleanly.

### Where the picture breaks

- **With a real ruler on paper, you always see empty lines and line breaks.** In a terminal or file pipe, `'\r'` (carriage return) is completely invisible — printing `line` with `'\r'` overwrites the start of the same line on screen, creating bizarre garbled output!
- **A highlighter stops neatly at the edge of the page.** In C++, `while (cin >> s)` automatically skips blank lines at the end of a file, whereas `while (getline(cin, s))` **may** return a trailing empty string if a file has two blank lines at the bottom. Check `if (line.empty()) continue;` when blank lines are noise.

### Seven small failures

> [!watch] Calling `getline` right after `cin >> n` without clearing `'\n'`
> In `getline-bug.cpp`, `line` came back empty (`len = 0`). Use `getline(cin >> ws, line)` (or `cin.ignore(...)` when leading spaces matter).

> [!watch] Using `cin >> ws` when leading spaces are meaningful
> For ASCII art or indented text lines, `ws` eats the leading spaces! Use `cin.ignore(numeric_limits<streamsize>::max(), '\n');` once after `cin >> n` instead.

> [!watch] Forgetting Windows `'\r'` at the end of `getline` strings
> If `line = "yes\r"`, `line == "yes"` is `false` and `line.size()` is `4` instead of `3`! Always add `if (!line.empty() && line.back() == '\r') line.pop_back();`.

> [!watch] Using `cin >> s` when the problem expects spaces inside a name
> Reading `"New York"` with `cin >> city;` captures only `"New"` and leaves `"York"` waiting to break the next `cin >> age;`!

> [!watch] Calling `cin.ignore()` twice when there is only one newline
> Calling `cin.ignore()` eats the first letter of `"hello world"`, giving `"ello world"`! Always pair `cin.ignore(...)` with a single preceding `>>`.

> [!watch] Mixing `cin` with `scanf` / `fgets` after `sync_with_stdio(false)`
> Once fast I/O turns syncing off ([[LNG-02.02]]), mixing `cin` and `scanf` reads bytes out of order! Stick exclusively to `cin` + `getline`.

> [!watch] Checking `while (!cin.eof())` instead of `while (getline(cin, line))`
> Checking `eof()` runs the loop body **one extra time** after reading the last line ([[LNG-03.04]]). Put the read itself inside `while (...)`.

### Check yourself

**An empty line can be the answer** The first line gives a count of 2. The second line is empty and the third says Ada. What happens if you use std::ws before every getline?

<details class="answer">
<summary>Show the reasoning</summary>

It skips the empty record along with the newline after 2. Ada becomes the first name. After reading the count, discard the rest of that one header line with getline. Then call getline twice without skipping whitespace. The lengths should be 0 and 3. A name beginning with a space keeps that space too.

</details>

**1. Input is** `3\nhello world\n`**. What does** `getline-bug.cpp` **print versus** `getline-fixed.cpp`?

<details class="answer">
<summary>Notice where `cin >> n` stops reading</summary>

`getline-bug.cpp` prints `n=3 len=0 line=[]` because `getline` grabs the leftover `'\n'`. `getline-fixed.cpp` prints `n=3 len=11 line=[hello world]`.

</details>

**2. You read** `int h, w;` **followed by** `h` **rows of an ASCII drawing whose rows may begin with** `' '` **spaces. Should you use** `cin >> ws` **or** `cin.ignore(...)`?

<details class="answer">
<summary>Think about what `cin >> ws` does to leading spaces on row 1</summary>

Use `cin.ignore(numeric_limits<streamsize>::max(), '\n');` **once** after `cin >> w;`, then plain `getline(cin, row)` for all `h` rows. `cin >> ws` would wrongly delete meaningful leading spaces!

</details>

**3. On a Windows test file,** `getline(cin, s)` **reads** `"OK\r"`**. What does** `s == "OK"` **evaluate to, and what is** `s.size()`?

<details class="answer">
<summary>Count the invisible `'\r'` character</summary>

`s == "OK"` is `false`, and `s.size()` is `3`. Pop the trailing `'\r'` right after `getline`!

</details>

**4. Input is** `"  one   two\tthree\n"`**. Which tokens does** `stringstream ss(line); while (ss >> w)` **produce?**

<details class="answer">
<summary>Remember `>>` skips all whitespace runs</summary>

Three tokens: `"one"`, `"two"`, and `"three"`. Multiple spaces and tabs collapse automatically.

</details>

**5. Why was C's** `gets()` **deleted from modern C and C++ standards?**

<details class="answer">
<summary>Ask what happens when the input line is longer than your array</summary>

`gets()` never took a buffer length, so a long line overwrote neighbouring memory (buffer overflow). Use `getline(cin, s)` with `std::string` instead.

</details>

**6. How do you check in C++20 whether** `line` **starts with** `"......."` **(seven dots)?**

<details class="answer">
<summary>Check C++20's member function (or `rfind` for older standards)</summary>

`line.starts_with(".......")` (C++20) — or `line.rfind(".......", 0) == 0` in C++11–17!

</details>

### Change one thing

Suppose an input line separates words by **commas** (`"apple,banana,cherry"`), not spaces. How do you read the tokens with `getline`?

`getline` takes an optional third delimiter argument! Loop `while (getline(ss, tok, ',')) tokens.push_back(tok);` on a `stringstream ss(line);`. Notice that even handles spaces inside `"new york,los angeles"` without splitting them! (Watch one tiny edge case: `"a,b,"` with a trailing comma yields `"a"`, `"b"`, stopping cleanly; `",a"` yields `""` then `"a"`.)
