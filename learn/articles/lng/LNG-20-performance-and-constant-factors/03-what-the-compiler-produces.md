---
id: LNG-20.03
title: "What the compiler produces"
level: L5
hard: false
prereqs: [LNG-20.02]
cues: ["what the compiler does", "assembly output", "builtin popcount", "division by a constant", "optimisation level", "undefined behaviour and optimiser"]
---

> [!story] The translator who thinks along
> You dictate a letter to a translator: "Please multiply this by eight." In the other language, there is a shorter word for it, and the translator uses it. You say the same sentence twice, and it appears only once in the letter. The meaning remains exactly the same. The wording does not.
>
> A compiler is such a translator. Your program is not a list of instructions to the processor, but a description of a **result**. Whoever knows what the translator does by itself can write simpler programs, and sees where help is needed.

### The picture: the meaning remains, the wording changes

> [!picture] From the letter to the translation
> Everything that cannot be observed from outside may be changed.
>
> | For the translator | For the compiler |
> |---|---|
> | the meaning of the letter | the visible behaviour: outputs, results |
> | a shorter word | `x / 8` becomes a shift |
> | a sentence said twice | a common subexpression, calculated once |
> | a sentence without meaning | code whose result nobody uses: it disappears |
> | "I do not know what you mean here" | something that prevents an improvement |

![The compiler turns source into instructions and may replace a loop by one instruction.](img/compiler.svg)

### The idea in plain words

Count the ones in the binary form of a number. The clumsy way tests all 64 digits. The clever one removes the lowest one each time ([[BITS-02]]). But processors have an instruction of their own for this. In C++20 it is called `std::popcount`, in GCC also `__builtin_popcountll`. You say **what** you want, and the compiler chooses the best way available.

### A tiny example by hand

{{trace: LNG-20/compiler.trace.md}}

44 = 101100 in binary: three ones, three rounds.

> [!pause] Predict first
> How many rounds does this way need for 2^40? And the way through all digits?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One, against 64.
>
> </details>

Look at one round in binary. 44 is `101100` and 43 is `101011`. Subtracting 1 turns the lowest one into a zero, and all zeros below it into ones. The AND keeps only the bits that both numbers have: `101000`, which is 40. The lowest one is gone, and everything above it stayed.

### The precise version

{{code: LNG-20/compiler.teach.cpp region=solve}}

Whether one instruction really arises depends on the target. By default, GCC produces code for very old 64-bit processors, which do not have the instruction. Then it takes a short calculation or a table. With `-mpopcnt` or `target("popcnt")`, the instruction itself appears ([[LNG-20.04]]).

### Why it works

**The "as if" rule.** The standard demands only that the program behaves **as if** each line were carried out as it is written. The order and the number of the instructions are free, as long as outputs and results agree.

**Why does the compiler not find everything?** It may only change what it can **prove**. If a function might change something it cannot see, or two pointers might show to the same place, it must stay careful.

**In one breath.** The compiler keeps your meaning and chooses the wording.

**Check on the tiny example.** 44 has the ones 32, 8, 4: three ✓.

### What it costs

10^7 random numbers of 64 bits, times in milliseconds:

| | `-O0` | `-O2` | `-O3 -march=native` |
|---|:---:|:---:|:---:|
| test all 64 digits | 420 | 214 | 212 |
| remove the lowest one | 585 | 142 | 6.6 |
| `__builtin_popcountll` | 17 | 11 | 4.4 |

Look at the second row. With all possibilities switched on, GCC **recognises** the loop "remove the lowest one until 0" and replaces it by the instruction. And look at the first column: without optimising, the "cleverer" loop is even slower than the clumsy one.

### Example problem E1: all ones

> **Problem.** Print the total number of one bits in an array of 64-bit values.
>
> Limits: `n ≤ 10` in the tests; `10^7` in practice.
>
> Example: the values `255 256 1023` hold `8 + 1 + 10 = 19` bits.

**From first reading to a plan.** Sum the builtin.

**Testing.** The result was compared with testing all 64 positions of every value.

{{code: LNG-20/compiler.contest.cpp region=snippet}}

### Reading what comes out

You can look at the translation: `g++ -O2 -S -masm=intel file.cpp`, or on the website Compiler Explorer. You do not have to understand every line. Look for: Is there a loop? Is there a `call`? Is there a `div`? Here are some real results of GCC 15.2 with `-O2`.

| Source text | Result | What you see |
|---|---|---|
| `x / 8`, unsigned | `shr eax, 3` | a shift, no division |
| `x / 10`, unsigned | `imul` with 3435973837, then `shr 35` | multiplication by the inverse |
| `x % 2`, unsigned | `and eax, 1` | one instruction |
| `x % 2`, signed | five instructions | the case −1 costs extra |
| `x * 5` | `lea eax, [rcx+rcx*4]` | an address calculation |
| `x << 5 \| x >> 27` | `rol eax, 5` | recognised as a rotation |
| `a > b ? a : b` | `cmp`, `cmovge` | no jump |

**What follows from this?** You can write `x / 8` and `x * 5` as you mean them. Tricks like `x >> 3` bring nothing and give other results for negative numbers: `−1 >> 3` is −1, `−1 / 8` is 0.

**Division by an unknown number** remains slow, however. Twenty million steps `r = r·3 % m` took 50 ms with a fixed `m` in the source text, and 86 ms with an `m` that is only known at run time. So write the modulus as `const` or `constexpr`.

> [!pause] Quick check
> Why is `x % 2 == 1` wrong for negative odd numbers, and `x % 2 != 0` right?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `−3 % 2` is −1 in C++. The second form is right for all, and the compiler makes a simple `and` out of it.
>
> </details>

### What helps the compiler

**Small functions in the same file.** They are inserted directly at the place of the call (**inlining**). Then the call disappears, and what is around it can be simplified as well. So do not fear small helper functions. A macro is no faster, but more dangerous: Bentley replaced a `max` function by a macro, and one of his programs became 10,000 times slower. The macro calculated its argument twice, and the argument was a recursive call.

**The word `inline`** today only means "this function may be defined in several files". The compiler decides about the inserting by itself.

**Known sizes.** `array<int, 100>` or a `constexpr` allows more than a size from the input.

**No hidden connections.** Look at `void add(int* a, int* b, int* s)` with `*a += *s; *b += *s;`. GCC reads `*s` **twice**, since `a` could show to the same place as `s`, and then `*s` would have changed. With `__restrict` at the pointers, you promise that this does not happen, and `*s` is read once. In C, the keyword is `restrict`. If the promise is false, the behaviour is undefined.

**Pure functions.** A function whose result depends only on its arguments, and which changes nothing, may be called once in place of twice. In C23, the attribute `[[unsequenced]]` says just that, and the weaker `[[reproducible]]` says "the same call twice in a row gives the same". In GCC, there are `__attribute__((const))` and `pure` for C++. A function that reads a changeable global variable or sets `errno` must not have the strong attribute.

### What prevents it

- **Reading globals in a loop** while something is written through pointers.
- **`at()` and tests** in the innermost loop: each one can end the program, so the order must be kept.
- **Calling a function in another file**, unless `-flto` is used.
- **Dependencies:** if each step needs the result of the one before, nothing can happen side by side.
- **Floating-point numbers:** `(a + b) + c` and `a + (b + c)` can differ, so the order is not changed ([[LNG-20.06]]).

### An example: how much does a promise change?

`void add(int* a, int* b, int* s)`, translated by GCC 15.2 with `-O2`:

| without a promise | with `__restrict` |
|---|---|
| read `*s` | read `*s` |
| add to `*a` | add to `*a` |
| read `*s` again | |
| add to `*b` | add to `*b` |

One instruction less: hardly worth the trouble here. But in a loop `a[i] += s[0]`, the same doubt prevents reading `s[0]` only once before the loop, and it can prevent working on several elements at a time. You can remove the doubt without any promise: copy the value into a local variable, `int v = *s;`. No pointer can show to it. This little habit, "take what stays the same out of the loop into a local variable", is the safe form of `restrict`.

### The level switches

| Switch | Effect |
|---|---|
| `-O0` | nothing; variables stay in memory; for debugging |
| `-O1` | the simple improvements |
| `-O2` | the usual one in contests |
| `-O3` | more unrolling and side-by-side work; sometimes faster, sometimes not |
| `-Os` | small code |

Never judge a program by its time with `-O0`. The row sum of [[LNG-20.01]] took 39 ms there in place of 3.8.

To compare two versions of a function, put both into one file, translate it, and lay the two results side by side. Often they turn out to be equal, and then you can take the more readable one with a good conscience.

### Copies you do not see

In C++, a large part of lost time is hidden in copies.

- `void f(vector<string> v)` copies everything at each call. A thousand calls with 1000 strings of 1000 letters each took 72 ms, with `const vector<string>&` practically nothing.
- `for (auto x : v)` copies each element. For large elements write `const auto&`.
- `auto [key, value] = …` copies too, `auto& [key, value]` does not.
- **Moving is not always cheap.** A `std::array` or a short string (up to about 15 letters, stored directly in the object) must be copied even when moved.
- **By value on purpose:** if the function stores the argument anyway, take it by value and move it on. One function then serves for both cases.
- **`emplace_back`** builds the element at its place. That helps if you pass the parts (`emplace_back(3, 'a')`). For a finished object, it is the same as `push_back`.
- **`reserve`** before many `push_back`: 0.69 ms in place of 1.6 ms for a million numbers.

### Where the picture breaks

> [!picture] Where the translator differs
> A good translator asks when something is contradictory. A compiler does not.
>
> | The picture suggests | What is true |
> |---|---|
> | nonsense is reported | undefined behaviour is silently taken as "never happens", and tests can vanish |
> | the translation is done once | for each target and each switch, another one arises |
> | the translator improves the content | it does not find a better algorithm: `n²` stays `n²` |
> | whatever is not used is harmless | an unused result may delete the whole calculation: dangerous when measuring |

### Mistakes and misconceptions

> [!watch] An overflow test after the overflow
> `if (x + 1 < x)` for `int` may be removed completely, since signed overflow "never happens".

> [!watch] Measuring a loop without using its result
> The compiler sees that nobody needs the sum and removes the whole loop. You measure 0 ms and believe that your code is incredibly fast. Print the result at the end, or add it to something that is printed.

> [!watch] Replacing `/ 2` by `>> 1` for negative numbers
> `-5 / 2` is -2, since division rounds towards 0. `-5 >> 1` is -3, since shifting rounds down. In a binary search with negative borders this can change the result. Write what you mean; for unsigned numbers the compiler shifts by itself.

> [!watch] `register`, hand-made shifts and similar habits
> You write `x << 1` in place of `x * 2` and expect a gain. The compiler produces the same instruction for both. `register` is ignored by default and is no longer allowed since C++17. These habits come from old compilers. Write what you mean, and let the compiler choose.

> [!watch] Macros with side effects
> `#define max(a, b) ((a) > (b) ? (a) : (b))` with `max(i++, j)` raises `i` once or twice.

> [!watch] Using `restrict` as a decoration
> It promises that two pointers never reach the same memory. If you call `add(a, a + 1, n)`, that is broken: the compiler may read four values before it writes the first, and the sums are wrong. Use it only if the ranges can never overlap.

> [!watch] `__builtin_popcount` for 64 digits
> It cuts off to 32. For `long long` it needs the ending `ll`, or `std::popcount` with an unsigned type.

### Check yourself

**1. Compute by hand.** The number of ones in 255, 256 and 1023?

<details class="answer">
<summary>Answer</summary>

8, 1 and 10. `255 = 2^8 − 1` and `1023 = 2^10 − 1` consist only of ones, and 256 is a single power of two.

</details>

**2. Compute by hand.** Check the trick for `x / 10` with `x = 10`: `10·3435973837` divided by `2^35 = 34359738368`?

<details class="answer">
<summary>Answer</summary>

34,359,738,370 / 34,359,738,368 is just above 1: rounded down 1 ✓.

</details>

**3. Predict.** What becomes of `for (int i = 0; i < 1000; ++i) s += 5;`?

<details class="answer">
<summary>Answer</summary>

`s += 5000`. The compiler works out the loop itself, because every round does the same.

</details>

**4. True or false.** Code with fewer lines is translated into fewer instructions.

<details class="answer">
<summary>Answer</summary>

False. A single line with `sort(…)` becomes hundreds of instructions, and ten simple lines may vanish.

</details>

**5. Find the bug.** A program for timing calls `f(x)` a million times and ignores the result. Measured: 0 ms.

<details class="answer">
<summary>Answer</summary>

`f` has no visible effect, so the calls have been removed. Add up the results and print the sum.

</details>

**6. What changes if.** the modulus is read from the input?

<details class="answer">
<summary>Answer</summary>

Each `%` becomes a real division. If there are only two possible values, write `if (m == A) solve<A>(); else solve<B>();`.

</details>

**7. Explain it back.** Why may the compiler not read `*s` just once in the example with three pointers?

<details class="answer">
<summary>Answer</summary>

`a` and `s` could show to the same place. Then `*a += *s` changes the value of `*s`, and the second reading must see the new value.

</details>

### Change one thing

You compile with `-O2` for a judge whose processor you do not know. Predict whether `std::popcount` may crash.

No. Without a special target, the compiler takes a way that runs on every 64-bit processor. Only when you demand a target yourself can an unknown instruction appear.

### Quick recap

- Only the visible behaviour counts; the rest is free.
- Constants, small functions and known sizes help; possible aliases and calls to other files hinder.
- Write `x / 8` as you mean it, but make the modulus constant.
- Avoid hidden copies: references, `reserve`, `const auto&`.
- Look at the translation, or measure. Do not guess.
