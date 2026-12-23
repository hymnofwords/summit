---
id: LNG-02.06
title: "Which macros to use and which to avoid"
level: L0
hard: false
prereqs: ["LNG-02.01"]
cues: ["#define macros competitive programming", "what does #define do", "macro with parameters", "REP macro", "rep(i,a,b)", "#define pb push_back", "#define F first S second", "all(x) sz(x) macro", "#define int long long", "signed main", "'::main' must return 'int'", "#define endl '\\n'", "expected unqualified-id before '\\xa'", "macro bug brackets", "macro evaluates argument twice", "#define N 1e5+5", "typedef vs using", "constexpr instead of #define", "#ifdef LOCAL debug", "-DLOCAL", "g++ -E see preprocessor output"]
---
> [!story] A template copied from a strong contestant
> You open the solution of a top-rated contestant to learn from it. The first forty lines are a wall of `#define`: `F`, `S`, `PB`, `MP`, `REP`, `rep`, `all`, `sz`, `int long long`, `endl`. You copy the whole block into your template, because it must be part of why they are fast.
>
> A week later your solution prints `14` where `20` was expected, and nothing in your code looks wrong. The cause is one of those forty lines. It changed your code before the compiler ever saw it, and the change is invisible in your editor.
>
> This section explains what `#define` really does. It shows the real bugs it causes, each one run on this computer. Then it gives a clear rule: which of these shortcuts are worth using, which to avoid, and what modern C++ offers instead. You will meet macros in books and in other people's code all the time, so you need to be able to read them even if you never write them.

### The picture: "Replace All", before anyone reads the text

> [!picture] A word processor's "Replace All", run on a document right before it goes to the reader
> Imagine you write a letter full of abbreviations. Right before it is printed, an assistant runs "Replace All" on it. Every "asap" becomes "as soon as possible", and every "pls" becomes "please". The assistant ticks "whole words only", so letters inside a longer word are left alone. Apart from that, the assistant does not read or understand anything. The person who receives the letter only ever sees the replaced version.
>
> | "Replace All" | The preprocessor and `#define` |
> |---|---|
> | The list of abbreviations and their full forms | The `#define` lines |
> | The assistant who runs "Replace All" | The preprocessor ([[LNG-01.01]]), which runs before the compiler |
> | "Whole words only" | A macro replaces only whole names, never part of a longer name |
> | The person reading the printed letter | The compiler: it only sees the code after the replacements |
> | The assistant not understanding the text | The preprocessor knows nothing about brackets, types or order of operations |
> | An abbreviation that fits one sentence but garbles another | A macro that works in one expression and gives a wrong answer in another |
> | The reader confused by a sentence you never wrote | An error message about code that is not in your file |
>
> The picture has limits, listed under "Where the picture breaks" near the end of this section.

### The idea in plain words

A line `#define NAME text` tells the preprocessor: wherever the name appears, paste the text instead. That happens before compiling, by plain text replacement, with no understanding of C++. A macro can also take parameters, and then it pastes the arguments into the text, exactly as you typed them.

That makes macros short to write and easy to get wrong. Almost everything people use them for in templates has a safer replacement in C++20: `using` for type names, `constexpr` for constants, functions for calculations, and range loops for iteration. Learn's rule is to use **none** of the shortcut macros, and to keep one preprocessor habit that really pays: `#ifdef LOCAL` for debugging lines.

### Short names for types: `typedef` and `using`

Before macros, the gentlest shortcut. Templates give long type names short names. The books write it with `typedef` [[book:CPH:18|(p. 8)]] · [[book:GCP:31|(p. 14)]]:

```text
typedef long long ll;
typedef vector<int> vi;
typedef pair<int, int> pi;
```

Modern C++ writes the same thing with `using`, which reads left to right like an assignment: the new name, then what it stands for. Learn's template uses this form:

```text
using ll = long long;
using vi = vector<int>;
using pi = pair<int, int>;
```

Both forms mean exactly the same, and neither is a macro: the compiler itself understands them, checks them, and names them correctly in error messages. They are safe. Learn's template keeps only `ll`, because `long long` is the type you write most often; `vector` (a list that can grow) and `pair` (two values together) are taught in LNG-10 and LNG-14. Sannemo's template also defines `pii` and `vi` [[book:PAPS:61|(p. 49)]], so expect to see them.

### What `#define` does

The simplest form gives a name to a piece of text. Laaksonen shows four that you will see everywhere [[book:CPH:19|(p. 9)]]:

```text
#define F first
#define S second
#define PB push_back
#define MP make_pair
```

After these lines, `v.PB(MP(y, x))` is turned into `v.push_back(make_pair(y, x))` before compiling, and `p.F` into `p.first`.

Macros can also take **parameters**, like a function. This one, from Laaksonen's books, shortens a loop [[book:CPH:19|(p. 9)]]:

```text
#define REP(i,a,b) for (int i = a; i <= b; i++)
```

`REP(i,1,n)` becomes `for (int i = 1; i <= n; i++)`. And this kind computes a value:

```text
#define AREA(w, h) w * h
```

`AREA(3, 4)` becomes `3 * 4`, which is 12. So far, everything works. The trouble starts with the arguments.

### Example 1: three macros that look right and are not

Here are three macros that each look fine, used once each:

{{code: LNG-02/macros.cpp region=macros}}

> [!pause] Three predictions
> Replace each macro by its text, with pen and paper, and only then compute. What does each line print?

It compiled without a single warning, and printed:

{{trace: LNG-02/macros.run.md}}

All three lines are wrong. To see why, ask g++ to show the code **after** the preprocessor, with the option `-E`. Here is the `main` function as the compiler really received it:

```output
int main() {
    cout << 2 + 3 * 4 << "\n";
    int x = 5, y = 3;
    int z = ((x++) > (y) ? (x++) : (y));
    cout << z << " " << x << "\n";
    cout << 2 * 1e5 + 5 << "\n";
}
```

![The macro pastes 2 + 3 * 4, which is 14. The function receives the values 5 and 4 and returns 20.](img/paste.svg)

Now each bug is visible:
1. **Missing brackets.** `AREA(2 + 3, 4)` pasted the argument `2 + 3` as plain text, giving `2 + 3 * 4`. Multiplication goes first, so the result is 2 + 12 = 14, not 20. The macro "knows" nothing about grouping.
2. **An argument used twice.** `BIGGER` has brackets everywhere, so grouping is fine. But it pastes `x++` **twice**, once in the comparison and once in the result. `x++` adds 1 each time it runs. The comparison 5 > 3 is true, which already makes x 6; then the result part runs `x++` again, gives back 6 and makes x 7. So z = 6 and x = 7, where a reader expects z = 5 and x = 6. A function evaluates each argument exactly once.
3. **A constant that is an expression.** `#define N 1e5 + 5` makes `2 * N` into `2 * 1e5 + 5`. Again, multiplication goes first: 200,000 + 5 = 200,005, not 200,010. And `1e5` is a **decimal** number (a `double`), not a whole number, so every expression that uses `N` becomes a decimal calculation too.

The first bug is the one Laaksonen warns about, with his own example [[book:CPH:19|(p. 9)]]. His fix puts brackets around each parameter. That is still not enough, as this second test shows:

{{code: LNG-02/brackets.cpp region=square}}

{{trace: LNG-02/brackets.run.md}}

The first number on the first line is 100, not 4. After the preprocessor, `100 / SQUARE(5)` is `100 / (5) * (5)`: division and multiplication go left to right, so it is (100 / 5) · 5 = 100. The safe macro needs brackets around **the whole result** too, `((x) * (x))`, which printed 4. The function `square` printed 4 with no brackets to think about at all. (The second line of the output belongs to Example 2 below.)

> [!pause] Quick check
> With `#define DOUBLE(x) x + x`, what does `3 * DOUBLE(4)` give, and why?
>
> <details class="answer">
> <summary>Paste first, then compute</summary>
>
> 16, not 24. The preprocessor turns it into `3 * 4 + 4`, and multiplication goes first: 12 + 4 = 16. Brackets around the whole result, `((x) + (x))`, would give 24, and a function would never have the problem.
>
> </details>

### Example 2: two books, two loop macros with almost the same name

Here are the loop macros from two of the books, side by side: Laaksonen's `REP` [[book:CPH:19|(p. 9)]] and the `rep` of Sannemo's template [[book:PAPS:61|(p. 49)]]:

{{code: LNG-02/brackets.cpp region=loops}}

Both called with 0 and 3, they printed (second line of the output above):

```output
0 1 2 3 | 0 1 2
```

`REP(i, 0, 3)` goes up to 3, **including** it: four numbers. `rep(i, 0, 3)` stops **before** 3: three numbers. One letter of difference in the name, and a different number of loop steps. Mix code from the two styles and you are one step off, the classic off-by-one bug. (Notice also the brackets around `b` in `rep`: Sannemo adds them for the reason Example 1 showed.)

### Example 3: `#define int long long`

Some contestants put `#define int long long` in their template. Every `int` then silently becomes the bigger type, and they hope overflow (LNG-04) can never happen. Here is a program with that line:

{{code: LNG-02/intll.cpp region=intll}}

g++ refused it with this single message:

{{trace: LNG-02/intll.diag.md}}

The message has no line number. It comes from `cc1plus.exe`, the inner part of the compiler, not from a line of your file. The preprocessor output shows what happened: `int main()` became `long long main()`, and C++ requires `main` to return `int`. People who use this macro therefore write `signed main()`, because `signed` is another name for `int` that the macro does not touch.

That is not the end of it. Here is the "fixed" version, which also reads a number with `scanf` and makes a list of 10 million numbers:

{{code: LNG-02/intll-scanf.cpp region=signed}}

Compiled without `-Werror`, it gave a warning:

{{trace: LNG-02/intll-scanf.diag.md}}

and running it printed:

{{trace: LNG-02/intll-scanf.run.md}}

So `#define int long long` causes three problems at once:
- `main` must be written `signed main`, which confuses everyone who reads your code.
- `%d` in `scanf` and `printf` now gets a `long long`, which is wrong (g++ suggests `%lld`). With `-Werror` this does not compile, and without it the program reads into the wrong size.
- Every `int` takes 8 bytes instead of 4, so arrays use **twice the memory**: 80 MB for 10 million numbers. Against a 256 MB limit ([[CON-01.04]]), that can be the difference between Accepted and Memory limit exceeded.

Learn's way: use `ll` where a value can be big, and `int` elsewhere. The types article (LNG-04) shows how to tell which is which.

### Example 4: `#define endl '\n'`

[[LNG-02.02]] showed that `endl` is slow because it flushes. Some people "fix" that with `#define endl '\n'`. Here it is, with a line that also uses the real `std::endl`:

{{code: LNG-02/endl.cpp region=endl}}

{{trace: LNG-02/endl.diag.md}}

The error points at line 5, the `#define` itself, and a note says "in expansion of macro 'endl'" on line 9. (The line numbers count a hidden comment line at the top of the file.) `std::endl` became `std::'\n'`, which is not C++. `'\xa'` is the compiler's way of writing the line-break character. The macro also quietly removes the one place where flushing is needed: an interactive problem that writes `endl` to flush would stop flushing. Write `"\n"` where you mean a line break, and `endl` where you mean a flush.

### Example 5: what C++20 offers instead

Here is a short program that does, without a single macro, what the usual shortcut macros do. Each line has a comment naming the macro it replaces:

{{code: LNG-02/modern.cpp region=modern}}

{{trace: LNG-02/modern.run.md}}

Each replacement in words:
- `using ll = long long;` instead of `typedef`: the same meaning, as shown above.
- `constexpr int MAXN = 100005;` instead of `#define N`: a real constant, a whole number, with a type the compiler checks. `2 * MAXN` printed 200010, as intended.
- `v.emplace_back(3, 30)` instead of `v.PB(MP(3, 30))`: adds a pair to the list in one step, with no shortcut names.
- `ranges::sort(v)` instead of `sort(all(v))`: sorts the whole list without writing begin and end.
- `for (auto [day, score] : v)` instead of `trav(p, v)` with `p.F` and `p.S`: goes through the list and gives the two parts of each pair real names.
- `ssize(v)` instead of `sz(v)`: the size of the list as a signed number, so comparing it with `int i` gives no warning ([[LNG-01.04]] showed that warning).

You do not need to understand these lines yet; the C++ articles (LNG-07, LNG-10, LNG-14, LNG-15 and LNG-19) teach each one. The point is that none of them needs the preprocessor.

### The one habit worth keeping: `#ifdef LOCAL`

The preprocessor can also **remove** lines. Lines between `#ifdef LOCAL` and `#endif` are kept only if a name called `LOCAL` is defined, and the compiler option `-DLOCAL` defines it. So you can leave debugging lines in your solution, see them at home, and be sure the judge never runs them, because the judge does not compile with `-DLOCAL`.

{{code: LNG-02/local.cpp region=local}}

Compiled with the release line and run on the input `3` / `45 30 60`:

{{trace: LNG-02/local.run.md}}

The same file compiled with `-DLOCAL` added:

{{trace: LNG-02/local.debug.run.md}}

The answer `135` is the same; the three debugging notes appear only in the `-DLOCAL` build. (The run shows standard output first and then standard error, where the `cerr` notes went.) The preprocessor output confirms it. Without `-DLOCAL`, the `cerr` line was not in `main` at all. With it, the line was there. To use this at home, add `-DLOCAL` to the compile line of the `t` script of [[LNG-02.04]]. The debugging article (CON-03) builds a whole method on this.

### The verdict: which macros to use and which to avoid

| You will see | What it does | Verdict | Write instead |
|---|---|---|---|
| `typedef long long ll;` | Short name for a type (not a macro) | Fine | `using ll = long long;` |
| `#ifdef LOCAL` … `#endif` | Lines that exist only in your home build | **Use it** | (no replacement needed) |
| `#define F first`, `S`, `PB`, `MP` | Shorter names for members and functions | Avoid; saves little, hides meaning | `.first`, `.second`, `emplace_back` |
| `#define all(x) x.begin(), x.end()`, `sz(x)` | Shorter calls | Harmless, but not needed | `ranges::sort(v)`, `ssize(v)` |
| `#define REP(i,a,b)`, `rep(i,a,b)`, `trav(a,x)` | Shorter loops | Avoid; `REP` and `rep` disagree on the last step | A normal `for`, or `for (auto x : v)` |
| `#define AREA(w,h) w*h`, `SQ(a)`, `MAX(a,b)` | Calculations | **Avoid**: brackets and double evaluation | A function, or `max(a, b)` from the library |
| `#define N 1e5 + 5` | A constant | **Avoid**: precedence and a decimal type | `constexpr int N = 100005;` |
| `#define int long long` | Every `int` becomes `long long` | **Avoid**: `signed main`, `%d`, double memory | `ll` where values are big |
| `#define endl '\n'` | Hides `endl` | **Avoid**: breaks `std::endl` and flushing | `"\n"`, and `endl` only to flush |

You will see all of these in books and in other people's solutions. Now you can read them, and you know exactly what each one turns into.

> [!booknote] Macros in the books
> Laaksonen introduces `F`, `S`, `PB`, `MP` and `REP` as ways to write shorter code. He also warns that macros can cause bugs that are hard to find [[book:CPH:19|(p. 9)]]. His fix for the square macro, brackets around each parameter, still fails in a division, as Example 1 showed: put brackets around the whole result too, or better, write a function. His `REP` includes the last value, while Sannemo's `rep` excludes it [[book:PAPS:61|(p. 49)]]. Sannemo explains the preprocessor and `#define` [[book:PAPS:60|(p. 48)]], says you can probably get by without macros, and uses `rep`, `trav`, `all` and `sz` in his book's code, so you need to be able to read them. Both books show `typedef`; Learn uses `using`.

> [!why] Why macros cause bugs that are so hard to find
> A macro changes your code after you wrote it and before the compiler reads it. The text in your editor is not the text that is compiled. Every tool that helps you, from your own eyes to the compiler's error messages, works on one version while the program comes from the other.
>
> That is why `AREA(2 + 3, 4)` looks like 20 and computes 14. It is why `#define int long long` produces an error with no line number. And it is why `#define endl` reports an error on the `#define` line instead of where you used `std::endl`. Functions, constants and `using` are understood by the compiler itself, so what you see is what runs, and the compiler can warn you when something is off.

### Where the picture breaks

- "Replace All" changes the document, and you can read the result. A macro changes only the copy the compiler reads; your file never shows the replaced text. Use `g++ -E` to see it.
- An assistant doing "Replace All" works through the text once. The preprocessor also replaces macros inside the text it has pasted, so one macro can expand into others.
- A replaced word in a letter is read once. A pasted macro argument is **run** each time it appears, so `x++` pasted twice adds 2.
- "Replace All" has no way to remove a paragraph depending on who reads the letter. `#ifdef LOCAL` does exactly that: it keeps or drops whole lines depending on a name you define when compiling.

### Mistakes and misconceptions

> [!watch] A calculation macro without brackets
> `#define AREA(w, h) w * h` turned `AREA(2 + 3, 4)` into `2 + 3 * 4` = 14. Even brackets around each parameter failed in `100 / SQUARE(5)` = 100. Write a function instead.

> [!watch] A macro argument with a side effect
> `BIGGER(x++, y)` ran `x++` twice: z was 6 and x was 7. A function runs each argument once.

> [!watch] `#define N 1e5 + 5`
> `2 * N` gave 200,005 instead of 200,010, and `1e5` is a decimal number. Use `constexpr int N = 100005;`.

> [!watch] `#define int long long`
> `main` stops compiling ("'::main' must return 'int'", no line number), `%d` gets the wrong type, and memory doubles (80 MB for 10^7 numbers). Use `ll` where values can be big.

> [!watch] `#define endl '\n'`
> Any `std::endl` stops compiling, and interactive problems lose their flushes. Write `"\n"` for line breaks and `endl` only when you mean to flush.

> [!watch] Mixing `REP` and `rep` code
> One includes the last value and one stops before it. When you read a solution that uses loop macros, find the `#define` and check which kind it is.

> [!watch] Copying a block of macros you do not understand
> Every line of your template is your responsibility in a contest. If you cannot say what a macro expands to, it does not belong in your template.

### Check yourself

**A shortcut that changes the calculation** Suppose a template defines `#define SQUARE(x) x*x`. Predict SQUARE(2+3) before compiling it. Why might testing SQUARE(5) have reassured you?

<details class="answer">
<summary>Show the reasoning</summary>

The preprocessor pastes `2+3*2+3`, which evaluates to 11. A single literal hides the missing grouping. Parentheses repair this expression, but an argument that calls a function would still be evaluated twice. For ordinary integer inputs a small function evaluates its argument once and keeps the grouping clear.

</details>

**1. What does the preprocessor do with** `#define PB push_back`**, and when does it do it?**

<details class="answer">
<summary>Text, before the compiler</summary>

Before compiling, it replaces every whole name `PB` in the code with the text `push_back`. So `v.PB(5)` reaches the compiler as `v.push_back(5)`. It is plain text replacement; the compiler never sees `PB`.

</details>

**2. Predict the output. With** `#define HALF(x) x / 2`**, what does** `cout << HALF(10 + 4);` **print?**

<details class="answer">
<summary>Write the pasted line out</summary>

12. The preprocessor turns it into `10 + 4 / 2`, and division goes first: 10 + 2 = 12, not 7. Brackets, `((x) / 2)`, or a function would give 7.

</details>

**3. Find the bug. A template has** `#define int long long` **and** `int main()`**. What does g++ say, and what is the usual fix?**

<details class="answer">
<summary>What became of int main?</summary>

"cc1plus.exe: error: '::main' must return 'int'", with no line number, because the macro turned `int main` into `long long main`. People who keep the macro write `signed main()`. The better fix is to remove the macro and use `ll` where values can be big.

</details>

**4. True or false:** `typedef long long ll;` **and** `using ll = long long;` **are macros. Give a reason.**

<details class="answer">
<summary>Who handles them?</summary>

False. Both are understood by the compiler itself, not replaced by the preprocessor. They give a type a second name, the compiler checks them, and they cannot cause the bracket or double-evaluation bugs of macros. They mean exactly the same; `using` is the newer spelling.

</details>

**5. What changes if you compile** `local.cpp` **(the program with** `#ifdef LOCAL`**) with** `-DLOCAL` **on the judge by mistake?**

<details class="answer">
<summary>Where do the notes go?</summary>

On a real judge you cannot choose the flags, so this cannot happen there. If it did, the debugging lines would run. They write to `cerr`, which the judge ignores, so the answer would still be right, only slower. The danger is debugging output on `cout`: always send it to `cerr`, so that even a mistake cannot change your answer.

</details>

**6. Explain it back: in three sentences, why does Learn avoid shortcut macros, and which preprocessor habit does it keep?**

<details class="answer">
<summary>What does the compiler never see?</summary>

Macros replace text before the compiler reads it, without understanding brackets, types or how often an argument runs. So they cause bugs that are invisible in your editor, like `AREA(2 + 3, 4)` giving 14. C++20 has safe replacements for nearly all of them: `using` for type names, `constexpr` for constants, functions for calculations, and range loops for iteration. The one habit worth keeping is `#ifdef LOCAL`, which keeps debugging lines in your home build and removes them for the judge.

</details>

### Change one thing

A rectangle of 5 by 4 has the same area as one of 4 by 5. So swap the arguments of the broken macro: `AREA(4, 2 + 3)` instead of `AREA(2 + 3, 4)`. Does it give 14 again?

It gives **11**. The text is now `4 * 2 + 3`, and the multiplication takes the 4 and the 2. The same rectangle has three different areas, 20, 14 and 11, depending on how you write it. `AREA(3, 4)` still prints 12, which is right, and that is why such a macro survives for weeks in a template.

If a test uses only plain numbers, a calculation macro looks perfect. Test it with a sum on **both** sides, or write a function and stop thinking about it.
