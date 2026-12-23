---
id: LNG-02.05
title: "The snippet folder"
level: L0
hard: false
prereqs: ["LNG-02.04"]
cues: ["snippet library", "code library for competitive programming", "prewritten code allowed codeforces", "team reference document icpc", "can i use my own code in a contest", "how to store code snippets", "test a snippet", "lcm overflow", "std::lcm overflow negative", "assertion !__overflow failed", "precompiled header bits/stdc++.h", "speed up compile time", "stdc++.h.gch", "-H x precompiled header not used"]
---
> [!story] The line of code that came from somewhere
> A problem needs the least common multiple of two numbers up to 10^18. You remember that the C++ library has one, so you write `lcm(a, b)`. The samples pass. The judge says Wrong answer on test 7.
>
> Here is what that library function did on this computer with two large numbers, compiled with the release line:
>
> {{code: LNG-02/stdlcm.cpp region=stdlcm}}
>
> {{trace: LNG-02/stdlcm.release.run.md}}
>
> A negative number, with no warning. The true answer has 36 digits and does not fit in a `long long`, so the multiplication inside `lcm` overflowed. The function was fine. What was missing was knowledge: **what inputs it is safe for**, and a test that would have shown the problem before the contest.
>
> This section sets up the third part of your contest folder: a folder of **snippets**, small pieces of code that you have written, tested and labelled once, and copy into solutions when a problem needs them. The Ladder comes back to this on day 527 ("Build a snippet library … Write each from memory and test it."), and the contest-routine article (CON-07) covers building the full library. Here you learn what a snippet is, how one is stored, tested and used, and what contests allow.

### The picture: a mechanic's toolbox with tags

> [!picture] A mechanic's toolbox, where every tool has a tag
> A good mechanic does not buy a tool on the way to a job and use it unchecked. Each tool goes into the toolbox only after it has been tried. Each one carries a small tag: "13 mm bolts only", "not for plastic", "checked March". At a job, the mechanic picks the right tool, reads the tag, and starts working. When a tool turns out to be faulty, it is repaired in the toolbox, so it never fails again on the next job.
>
> | The toolbox | Your snippet folder |
> |---|---|
> | The toolbox | `~/cp/snippets` |
> | One tool | One snippet: a function or a small group of functions in its own file |
> | Trying a tool before it goes in the box | Testing the snippet against a slow, simple method on many random inputs |
> | The tag: what the tool fits, what it must not be used on | The header comment: what it does, what inputs it needs, how fast it is |
> | "Checked March" on the tag | The "Tested:" line in the comment |
> | Picking a tool for a job | Copying the snippet into a solution |
> | Repairing a faulty tool in the box, not only on the job | Fixing a bug in the snippet file itself, then testing it again |
> | Workshop rules about which tools may be brought in | Contest rules about prewritten code |
>
> The picture has limits, listed under "Where the picture breaks" near the end of this section.

### The idea in plain words

A snippet is code you will need again, written once with care. It lives in its own file, with a comment on top that says what it does, which inputs it is safe for, how fast it is and how it was tested. You test it at home, against a slower method you trust, on thousands of inputs. In a contest you copy it in, read the comment, and use it without thinking about its insides.

The template of [[LNG-02.01]] holds what **every** solution needs. A snippet holds what **some** solutions need. Keeping them apart keeps the template short.

### What a snippet file looks like

Here is a real snippet, used in the example problem below. It is a function called `lcmCapped`, with its header comment:

{{code: LNG-02/lights.teach.cpp region=snippet}}

The comment has three parts, and every snippet in your folder should have them:
- **What it does**, in one sentence, including what it returns in special cases. Here: the least common multiple if it is at most `cap`, otherwise `cap + 1`.
- **Needs**: the conditions on the inputs that the code relies on. Here: `a` and `b` at least 1, and `cap` small enough that `cap + 1` still fits in a `long long`. If you call it with inputs outside these conditions, the snippet may give a wrong answer, and that is your fault, not the snippet's.
- **Time and testing**: how fast it is and how you know it works. Here: it was compared with a slow method on 1,000 random tests plus hand-made edge cases.

Keep one snippet per file, named after what it does: `lcm_capped.cpp`, `modpow.cpp`, `dsu.cpp`. Next to each, keep the files you tested it with, so you can test it again after any change.

### Example problem E1: Blinking lights

Here is a problem written for Learn, solved from the first reading to the final code, to show a snippet being made and used.

> **Blinking lights.** Two lights are dark at moment 0. Light A blinks at moments a, 2a, 3a, and so on; light B blinks at moments b, 2b, 3b, and so on. How many of the moments 1, 2, …, n see both lights blink at the same time?
> **Input:** the first line holds t (1 ≤ t ≤ 10^4). Each of the next t lines holds three integers a, b and n (1 ≤ a, b, n ≤ 10^18).
> **Output:** for each test case, the number of moments, on its own line.

Sample input:

```input
3
2 3 20
4 6 25
1000000000000000000 999999999999999999 1000000000000000000
```

Sample output:

```output
3
2
0
```

#### First attempt: check every moment

The simplest idea is to go through the moments 1, 2, …, n and count those divisible by both a and b. For the first test case (a = 2, b = 3, n = 20) that finds 6, 12 and 18: three moments. Correct. But n can be 10^18. At about a billion simple steps per second ([[CON-01.04]]), 10^18 steps would take more than thirty years. This idea is only good as a slow checker.

#### The key observation

Both lights blink at moment m exactly when m is a multiple of a **and** a multiple of b, a **common multiple**. The smallest positive common multiple is called the **least common multiple**, written lcm(a, b), and every common multiple is a multiple of it. (The maths article MTH-01, an L2 idea, proves this. Here you only need to use it.)

![Light A blinks at multiples of 2, light B at multiples of 3. From 1 to 20 both blink at 6, 12 and 18.](img/blinks.svg)

So the question becomes: how many multiples of L = lcm(a, b) are there among 1, …, n? They are L, 2L, 3L, …, and the last one that fits is the largest k with k · L ≤ n. That k is n divided by L, rounded down, which C++ writes as `n / L` for whole numbers.

Check on the sample: lcm(2, 3) = 6, and 20 / 6 = 3 (the moments 6, 12, 18). lcm(4, 6) = 12, and 25 / 12 = 2 (the moments 12, 24). Both match.

#### Computing the lcm without overflowing

The textbook formula is lcm(a, b) = a · b / gcd(a, b), where gcd is the greatest common divisor, the largest number that divides both. C++ has `gcd` built in (from C++17 on). For a = 4 and b = 6: gcd = 2, and 4 · 6 / 2 = 12.

The trouble is size. With a and b up to 10^18, the product a · b can be up to 10^36, far beyond the largest `long long`, about 9.2 · 10^18. There are two separate dangers:

1. **The product overflows even when the lcm is small.** For a = b = 10^18, the lcm is 10^18, which fits, but a · b does not. The fix is to divide first: lcm = (a / gcd) · b. Here a / gcd = 1, and 1 · 10^18 fits.
2. **The lcm itself does not fit.** In the third sample case, the two numbers differ by 1, so they have no common divisor except 1, and their lcm is their product, about 10^36. No order of operations helps: the number is too big. This is what happened to the library's `lcm` in the story.

The checking build of [[LNG-01.05]] catches the second danger inside the library's `lcm`. The same program, compiled with the checking line, stopped with this message and exit code 0xC0000409 instead of printing a wrong number:

{{trace: LNG-02/stdlcm.checking.run.md}}

"Assertion '!__overflow' failed" means the library checked for overflow and found it. That is one more reason to test with the checking build before submitting.

> [!pause] Do you need the exact number?
> Suppose the lcm is larger than n. What is the answer to the problem? Does it matter **how much** larger?

#### The second observation: big lcms do not need to be exact

Look at the question again. If the lcm is bigger than n, the answer is 0, whatever its exact value is. So the program never needs the true lcm when it is huge. It only needs to know "it is bigger than n".

That is what `lcmCapped(a, b, cap)` does: it returns the lcm when the lcm is at most `cap`, and otherwise returns `cap + 1`, a number that is "bigger than cap" and still fits. With `cap = n`, the answer is `n / lcmCapped(a, b, n)`, and when the lcm is too big this is n / (n + 1) = 0, exactly right.

The snippet computes `step = a / gcd(a, b)`, so that lcm = step · b. Before multiplying, it checks `step > cap / b`. If that is true, the product would be larger than `cap`, so it returns `cap + 1` without multiplying. Otherwise it multiplies, and the product is at most `cap`, so it fits.

#### Why the check `step > cap / b` is exactly right

Here is why this test never gives the wrong verdict. All numbers are positive whole numbers, and `cap / b` means cap divided by b, rounded down. Call it q.
- If step ≤ q, then step · b ≤ q · b ≤ cap. The product is at most `cap`, so it fits, and multiplying is safe.
- If step ≥ q + 1, then step · b ≥ (q + 1) · b. And (q + 1) · b is greater than `cap`, because q is the **largest** whole number with q · b ≤ cap. So the product is bigger than `cap`, and returning `cap + 1` is correct.

Check it on a small case. With b = 6 and cap = 25: q = 25 / 6 = 4. For step = 2 (a = 4): 2 ≤ 4, so multiply: 2 · 6 = 12 ≤ 25. Right. For step = 5: 5 > 4, so return 26; indeed 5 · 6 = 30 > 25. Right.

#### The solution

With the snippet pasted above `solve`, the rest is short:

{{code: LNG-02/lights.teach.cpp region=solve}}

On the sample it prints:

{{trace: LNG-02/lights.run.md}}

**What it costs.** Each test case does one `gcd`, which takes fewer than 100 steps even for numbers near 10^18 (the maths article MTH-01 explains why), and a few arithmetic operations. With 10^4 test cases, that is nothing. Memory: three numbers per test case.

**How it was tested.** The program was compared with a second, deliberately simple program. That program counts the moments one by one when n is at most 100,000. For bigger n it computes the lcm in 128-bit arithmetic (`__int128`, a g++ type for numbers up to about 10^38, from the types article LNG-04), where the product cannot overflow. The two agreed on 1,000 random inputs and 7 hand-made edge cases, under the checking build. The edge cases include a = b = n = 1, both numbers equal to 10^18, one number 1 and the other 10^18, two numbers near 10^18 whose lcm is far too big to store, and a = 4, b = 6, n = 11, where the lcm, 12, is just above n. That test is what the snippet's "Tested:" line refers to.

> [!pause] Quick check
> With a = 6, b = 10 and n = 100, what does `lcmCapped(6, 10, 100)` return, and what is the answer to the problem?
>
> <details class="answer">
> <summary>gcd, then step, then the check</summary>
>
> gcd(6, 10) = 2, so step = 6 / 2 = 3, and 100 / 10 = 10. Since 3 ≤ 10, it multiplies: 3 · 10 = 30, the lcm. The answer is 100 / 30 = 3: the moments 30, 60 and 90.
>
> </details>

### How to make and test a snippet

The routine for adding a snippet to your folder:

1. **Learn the topic first.** Add a snippet only for something you understand and have used in a few solutions. A snippet saves typing; it does not replace understanding.
2. **Write it from memory.** The Ladder insists on this, and for good reason: if you can write it from memory, you can also fix it in a contest.
3. **Write the header comment**: what it does, what it needs, how fast it is.
4. **Test it against a slow method you trust**, on many random inputs and on hand-made edge cases: the smallest values, the largest values, equal values. The slow method should work in a different way, so the two cannot share a mistake. This is called **stress testing**; the debugging article (CON-03) shows how to set it up with a short script.
5. **Run the tests under the checking build**, so overflow and out-of-range access stop the program instead of passing silently.
6. **Add the "Tested:" line**, and keep the test files next to the snippet.
7. **When a snippet fails in a contest, fix it in the snippet file**, run its tests again, and add the input that broke it to the edge cases.

### Which snippets to collect, and when

Your snippet folder starts empty on day 5, and that is correct. It grows as you learn. The Ladder keeps a checklist of 74 snippets, grouped by phase. The first group, for phases 1–2, has five: the contest template with fast I/O, reading t test cases, gcd and lcm, a prime check in O(√n), and divisors in O(√n). (The first two you already have, in the template.) Later phases add sieves, modular powers, binary search, graph searches, data structures such as the segment tree, and so on, up to rare tools in the last phases.

Each one comes with a Learn article. Write the snippet after you have studied the article and solved problems with it, not before. The contest-routine article (CON-07, around Ladder day 527) helps you review and complete the library.

### Bringing code into a contest: the rules

Whether you may use your snippets depends on the contest. These were the rules at the time of writing (December 2026); always read the current rules of the contest you enter.
- **Codeforces and most online contests** allow code written before the contest started: your own snippets, or code that was publicly available before the round. If you are asked, the burden of proof is on you, so keep your snippet files with their dates.
- **ICPC-style team contests** let each team bring a printed reference document, typically limited to 25 pages, and it is the only technical resource allowed. No files, no internet: you type from paper. Snippets must be short and clear enough to type quickly.
- **Olympiads** such as the IOI do not let you bring any code or notes. You type everything from memory, the template included. This is a strong reason to keep the template short ([[LNG-02.01]]) and to practise writing your key snippets from memory.

So never let a snippet become a black box. In some contests you must rewrite it from your head.

### Using a snippet in a solution

The simplest way: open the snippet file, copy the function, and paste it into your solution above `solve`. Paste the header comment too: in the middle of a contest, the "Needs" line is the one you must check against the problem's limits.

Editors such as VS Code also have their own "snippet" feature, which types a stored text when you type a short keyword. That is a fine way to paste. Make sure the stored text is the same as your tested file, and update both together.

Never edit a snippet only inside one solution. If you find a bug or an improvement, change the file in `~/cp/snippets`, test it again, and then copy it. Otherwise the old version, bug included, comes back in the next contest.

### A tip for your own computer: a precompiled header

[[LNG-02.01]] measured the cost of `#include <bits/stdc++.h>`: about 1.4 seconds per compile instead of 0.4. You can cut most of that with a **precompiled header**: g++ reads the 150 headers once, saves the result in a file, and later compiles load that file instead of reading everything again.

On this computer, it took three steps. First, copy the header file into a folder of your own (the path is where g++ keeps it; yours may differ):

```text
mkdir -p ~/cp/pch/bits
cp /c/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h ~/cp/pch/bits/
```

Second, compile that header **with exactly the flags you use for solutions**:

```text
g++ -std=c++20 -O2 -Wall -Wextra -Wshadow -x c++-header ~/cp/pch/bits/stdc++.h -o ~/cp/pch/bits/stdc++.h.gch
```

Third, add `-I ~/cp/pch` to your compile command (for example in the `t` script of [[LNG-02.04]]), so g++ looks in that folder first and finds the precompiled file.

The measurements:

| Step | Time |
|---|---|
| Building the precompiled header, once | 3.97 s, and a file of 140,009,141 bytes (about 140 MB) |
| Compiling the template with it (three runs) | 0.61 s each |
| Compiling the template without it | 1.43–1.45 s |
| Compiling with `-O1` instead of `-O2` (flags no longer match) | 1.46 s: the precompiled header was ignored |

The last row shows a mismatch between the precompiled header and the current build. With g++ and `-H`, this run printed `! pch/bits/stdc++.h.gch` when it used the header and `x pch/bits/stdc++.h.gch` when the header was incompatible. In the latter case the compiler read the ordinary header instead. Build the precompiled header with the flags of the configuration you intend to use and check the diagnostic after changing configurations.

This is a convenience for your own computer only. The judge compiles your file in its own way, and your solution does not change at all.

> [!why] Why test a snippet once, carefully, at home
> A bug found at home costs a few minutes. The same bug found in a contest costs a wrong submission, a penalty, and the time to find it under pressure, and it may cost the problem. A snippet is used many times, so the care you put into testing it once is repaid every time you paste it.
>
> The header comment does the same for your memory. Six months later you will not remember that `lcmCapped` needs `cap + 1` to fit. The comment remembers for you, at the moment you paste it.

### Where the picture breaks

- A mechanic can see a damaged tool. A snippet with a bug looks exactly like a correct one; only tests show the difference, and only for the inputs you tried.
- A tool's tag rarely changes. A snippet's "Needs" line must be checked against **every** new problem's limits. A snippet that is perfect for n ≤ 10^5 can overflow when a problem allows 10^18.
- A mechanic owns the toolbox wherever they go. Some contests take the toolbox away: in an olympiad you bring nothing, and your snippets exist only in your memory.
- Tools wear out with use. Code does not wear out, but the world around it changes: a new compiler version, new flags or a new judge can need the precompiled header rebuilt, or expose a hidden assumption.

### Mistakes and misconceptions

> [!watch] Trusting a library function at the edge of its range
> `lcm` of two numbers near 10^18 printed −6527149226598858752 in the release build. Check whether the result can fit before you call it, or use a version that checks for you, such as `lcmCapped`.

> [!watch] A snippet without a "Needs" line
> Code that works for small inputs and fails for large ones looks fine until the judge's largest test. Write down the input conditions, and check them against the problem's limits every time you paste.

> [!watch] Pasting code you have never tested
> Code copied from a forum or written in a hurry is not a snippet yet. Test it against a slow method on random inputs, under the checking build, before it goes in the folder.

> [!watch] Fixing a bug only in one solution
> The next contest brings the old version back. Fix the file in `~/cp/snippets`, test again, and add the breaking input to its edge cases.

> [!watch] Collecting snippets for topics you have not learned
> A segment tree you cannot explain is a liability: when it fails, you cannot fix it. Add a snippet only after studying its article and using it in solutions.

> [!watch] Counting on your library in a contest that forbids it
> Olympiads allow no prewritten code, and team contests allow only printed pages. Practise writing your template and key snippets from memory.

> [!watch] A precompiled header built with different flags
> It is ignored silently, and every compile is slow again (1.46 s measured with `-O1` against a header built with `-O2`). Build it with exactly your solution flags, and check with `-H` that the line starts with `!`.

### Check yourself

**1. What three things belong in a snippet's header comment, and why is the second one the most important in a contest?**

<details class="answer">
<summary>What, needs, tested</summary>

What it does (including special return values), what it needs from its inputs, and how fast it is and how it was tested. The "Needs" line matters most in a contest: you must check it against the new problem's limits, because a snippet used outside its conditions can give wrong answers without any warning.

</details>

**2. Compute by hand: what is the answer to Blinking lights for a = 4, b = 10, n = 50? Show the lcm.**

<details class="answer">
<summary>gcd first</summary>

Both lights blink together at multiples of their least common multiple. Since `gcd(4, 10) = 2`, the period is `(4 / 2) · 10 = 20`. In the positive times through 50, only 20 and 40 qualify. Integer division `50 / 20` gives 2.

</details>

**3. True or false: computing** `a / gcd(a, b) * b` **instead of** `a * b / gcd(a, b)` **makes the lcm safe from overflow for all a, b ≤ 10^18. Give a reason.**

<details class="answer">
<summary>Two different dangers</summary>

False. Dividing first avoids overflow when the lcm is small but the product is big (for example a = b = 10^18). But when the lcm itself is bigger than about 9.2 · 10^18, as for 10^18 and 10^18 − 1, no order of operations helps: the result does not fit in a `long long`. You need a check before multiplying, as in `lcmCapped`.

</details>

**4. Why does** `n / lcmCapped(a, b, n)` **give 0 when the lcm is bigger than n?**

<details class="answer">
<summary>What comes back when it is too big?</summary>

In that case `lcmCapped` returns n + 1, and n / (n + 1) rounded down is 0 for any n ≥ 1. That is the right answer, because no multiple of the lcm fits in 1, …, n. The exact value of the lcm is never needed.

</details>

**5. You built a precompiled header with** `-O2`**, but your compiles are still slow. You run the compile with** `-H` **and see a line starting with** `x`**. What is wrong?**

<details class="answer">
<summary>Compare the two sets of flags</summary>

The precompiled header was found but not used, because the compile's options do not match the ones it was built with. Perhaps the command uses `-O1`, a different `-std`, or the checking flags. Build the header with exactly the same flags as the compile (or a second header for the checking line), then check that `-H` shows `!` instead.

</details>

**6. Explain it back: in three sentences, what is a snippet folder for, and what makes a piece of code good enough to go in it?**

<details class="answer">
<summary>Write once, test once, copy often</summary>

A snippet folder holds code that some solutions need, written once and copied in when a problem calls for it, so that the template stays short and contest time goes to the problem. A piece of code belongs there only after it has been written from understanding, tested against a slow method on many random inputs under the checking build, and given a header comment with its purpose, input conditions and speed. When it fails, it is fixed in the folder and tested again, so the same bug never returns.

</details>

### Change one thing

In Blinking lights, replace `lcmCapped(a, b, n)` by `lcmCapped(a, b, n - 1)`. It looks harmless. Both sample cases with small numbers still give 3 and 2. Now try a = 4, b = 6, n = 11.

The lcm is 12, so the right answer is 0. With a cap of 10, the function returns cap + 1 = 11, and 11 / 11 is **1**. The program printed 1. The promise "bigger than the cap" was kept, but "bigger than the cap" no longer means "bigger than n".

A larger cap, such as 10^18, would have been fine, because then cap + 1 is still above every allowed n. When you paste a snippet, check what its special return value means **in this problem**, and test one case right at the border.
