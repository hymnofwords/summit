---
id: LNG-06.06
title: "Testing every branch"
level: L1
hard: false
prereqs: ["LNG-06.05"]
cues: ["testing every branch", "branch coverage", "border triple L-1 L L+1", "sample tests vs boundary tests", "writing a test table", "expected output from statement", "number of paths k+1 vs 2^k", "impossible paths", "short-circuit hides bug", "gcov line coverage", "--coverage g++"]
---

> [!story] Three green samples and a Wrong Answer
> A cinema sells tickets under four rules:
> *"A standard ticket costs 900 cents. Students pay 700, children under 12 pay 600, and seniors aged 65 or over pay 500. Anyone who qualifies for more than one discount pays the lowest applicable price."*
> The statement gives three sample inputs: `8 0` (`600`), `30 1` (`700`), and `40 0` (`900`). The program below prints `600`, `700` and `900` on those three samples. You submit it — and the judge rejects it on hidden test 2. Find every bug in the code before reading on.
>
> {{code: LNG-06/cinema-bug.cpp region=bug}}

Two limits are off by one, and a third trap is waiting if the order ever changes:
1. *"Children under 12"* means `age < 12`. Writing `age <= 12` gives a 12-year-old `600` instead of `900`.
2. *"Seniors aged 65 or over"* means `age >= 65`. Writing `age > 65` charges a 65-year-old `900` instead of `500`.
3. Look at the three sample ages: `8`, `30` and `40`. None of them is `12`. None of them is `65`. In fact, none of them reaches the senior branch (`price = 500`) at all!

Sample tests exist to confirm that you understood the input format and the story ([[CON-01.02]]). They almost never sit on the boundaries where bugs live. This section gives you a fast, repeatable way to build your own small test table so every branch and every limit is exercised before you submit.

### The picture

> [!picture] A building inspector checking every door
> Before a new building opens, a fire inspector walks the floor plan with a clipboard. They do not stroll down the main corridor once and go home. They open **every** door on the plan. They also test every latched door from **both sides**: one step before the threshold, right on the threshold, and one step past it. Each doorway gets ticked off on the plan.
>
> | Building inspection | Testing a program with branches |
> |---|---|
> | Walking only the main entrance hall | Running only the statement's sample inputs |
> | The floor plan showing every room and doorway | Your code's branches (`if`, `else if`, `else`, `switch` cases) |
> | Walking into every room at least once | **Branch coverage**: at least one test executes every branch |
> | Testing a latch one step inside, on, and one step past the frame | Testing `L - 1`, `L`, and `L + 1` around every cut point `L` |
> | Checking a door locked by two bolts, one bolt at a time | Testing each half of `A && B` and `A \|\| B` separately |
> | Dust still untouched on a staircase step | A `#####` marker in `gcov` showing a line no test ever reached |

![An age line from 0 to 100 with limits at 12 and 65. The three sample tests, 8, 30 and 40, all sit away from the limits. The six new tests sit on both sides of each limit, at 11, 12, 13 and 64, 65, 66.](img/tests.svg)

Look at `img/tests.svg`. The samples (`8`, `30`, `40`) sit in the middle of wide open rooms. The six new tests (`11, 12, 13` and `64, 65, 66`) stand right on both sides of the two doorways where `<` and `<=` differ.

### How to write a test table before running

Whenever your program contains conditions, build a tiny table on paper (or in a local text file) using four ingredients, in this exact order:

1. **Compute the expected answer from the statement, never from your code.** Read the English rule again for each test row. Write down what the answer *must* be before running your binary. If you trace your own code to find the "expected" number, you repeat your own `<` vs `<=` slip and call a wrong output right.
2. **Pick at least one input for every branch — including invisible** `else` **paths.** In a four-way `if / else if / else`, pick at least four inputs. In a bare `if (express == 1)` with no `else`, there are still **two** paths. Pick one where `express == 1` runs, and one where it is skipped.
3. **Add the border triple** `(L - 1, L, L + 1)` **around every cut point** `L`**.** As [[LNG-05.06]] proved, `age < 12` and `age <= 12` agree on every integer **except** `12`. Testing `11`, `12` and `13` pins down `<`, `<=`, `>`, `>=` and `==` completely.
4. **Add overlap inputs where two rules apply at once.** Suppose a visitor can be both a child and a student (`10 1`), or both a senior and a student (`66 1`). Add one test for each overlap. Verify that the winning rule matches the statement.

### Example 1 · Catching the cinema bugs with a 10-row table

**The task.** Read `age` (`1 <= age <= 120`) and `student` (`0` or `1`). Print the lowest ticket price in cents that the visitor qualifies for: standard `900`, student `700`, under-12 `600`, or 65-and-over `500`.

Apply the four rules above to build ten tiny tests. Start with the three samples. Add `11, 12, 13` around `12`, `64, 65, 66` around `65`, and the child-student overlap `10 1`. Running `cinema-bug.cpp` against the expected column exposes both boundary bugs on the spot:

{{trace: LNG-06/cinema.trace.md}}

Now fix the program so overlaps can **never** pick the dearer discount either. Suppose someone fixed `<= 12` and `> 65`, yet put `if (student == 1)` at the top of the chain. Then `10 1` (a 10-year-old with a school card) hits `student == 1` first and pays `700` instead of `600`. Worse still, `70 1` (a 70-year-old student) pays `700` instead of `500`!

There are two bug-proof ways to satisfy *"lowest applicable price wins"*. The teaching version orders the `else if` chain from **cheapest price to highest price** (`500`, then `600`, then `700`, then `900`):

{{code: LNG-06/cinema.teach.cpp region=cinema}}

The contest version does not even have to think about branch order. It starts at the full price `900` and lets each applicable rule pull `price` down with `min`:

{{code: LNG-06/cinema.contest.cpp region=cinema}}

> [!why] Why cheapest-first `else if` and repeated `min` give the same price on every input
> For any visitor `(age, student)`, let $S$ be the set of prices from the rules that visitor satisfies. Because the standard rule (`900`) applies to everyone, $S$ is non-empty and always contains `900`, plus some subset of `{500, 600, 700}`.
>
> - **Repeated** `min` **(**`cinema.contest.cpp`**):** `price` starts at `900`. Each separate `if` replaces `price` with `min(price, p)` for every rule price `p` in $S$. At the end, `price` equals $\min(S)$, the smallest element of $S$.
> - **Cheapest-first chain (**`cinema.teach.cpp`**):** the chain tests the four rules in strictly increasing order of price: `500 < 600 < 700 < 900`. The first condition that is true belongs to $S$, and no rule tested after it has a smaller price. So the first true branch also selects $\min(S)$.
>
> Check it on `66 1`: $S = \{500, 700, 900\}$, and both versions output `500`. Check it on `10 1`: $S = \{600, 700, 900\}$, and both output `600`. Across 1,000 random visitors and 8 boundary cases, both matched an explicit 120-age table on every test.

### Counting paths: chains add, separate `if`s multiply

How many tests do you need to visit every path through a program? The answer depends on whether your `if`s sit in one chain or stand one after another.

- **One** `if / else if` **chain of** $k$ **conditions plus** `else` **has** $k + 1$ **paths.** In `cinema.teach.cpp`, $k = 3$ conditions give $3 + 1 = 4$ paths. One test per branch is 4 tests (plus border triples at the cut points).
- $k$ **separate** `if` **statements in sequence have up to** $2^k$ **paths.** Each separate `if` is an independent yes/no choice (`Y` or `N`). In `delivery.teach.cpp` ([[LNG-06.05]]), two separate `if`s give $2^2 = 4$ combinations: `(free, normal)`, `(free, express)`, `(paid, normal)`, and `(paid, express)`. Three separate `if`s give up to $2^3 = 8$ combinations.

> [!pause] Can all $2^3 = 8$ combinations always happen?
> Suppose a program runs three separate `if` statements on one integer `x`:
> 1. `if (x < 0)`
> 2. `if (x % 2 == 0)`
> 3. `if (x > 10)`
>
> How many of the $2^3 = 8$ yes/no patterns (`YYY` down to `NNN`) can actually occur for some integer `x`?

Only **6** of the 8 patterns can occur: `NNN` (`x = 1`), `NNY` (`x = 11`), `NYN` (`x = 2`), `NYY` (`x = 12`), `YNN` (`x = -1`), and `YYN` (`x = -2`). The two patterns `YNY` and `YYY` require `x < 0` **and** `x > 10` at once. No number satisfies both! Those are **impossible paths**. Counting feasible combinations tells you when your test list has covered every reachable path.

Watch out for **compound conditions** (`A || B` and `A && B`) too. Look at `if (total >= 5000 || (member == 1 && total > 3000))`. It has a hidden bug: `> 3000` instead of `>= 3000`. Suppose your only "free delivery" test is `6000 1`. Because `total >= 5000` is true, `||` short-circuits ([[LNG-05.07]]), and the buggy right-hand side never runs! Always test a `||` condition with three shapes:
- left true, right false (`6000 0`);
- left false, right true at its boundary (`3000 1`, which catches `> 3000` returning `495` instead of `0`);
- both false (`2999 1` and `4999 0`).

### Example 2 · Seeing untouched lines with `gcov`

You do not have to guess whether your local tests reached every branch. MSYS2 ships `gcov` right alongside `g++`. It counts how many times each line of your C++ file actually ran!

Compile `cinema-bug.cpp` with `-O0 --coverage` (`-O0` keeps the compiler from merging lines). Feed it the three sample tests, and run `gcov`:

```text
$ g++ -std=c++20 -O0 --coverage cinema-bug.cpp -o cb.exe
$ echo "8 0"  | ./cb.exe
$ echo "30 1" | ./cb.exe
$ echo "40 0" | ./cb.exe
$ gcov cb-cinema-bug.cpp
```

Notice a GCC 15 detail. Compiling `file.cpp` with `-o cb.exe` names the coverage files `cb-file.gcno` and `cb-file.gcda`, so pass `cb-cinema-bug.cpp` to `gcov`. (Or compile without `-o` and pass `cinema-bug.cpp`.) `gcov` writes a plain-text report `cinema-bug.cpp.gcov`. Here are lines 9–18 from running those exact commands on this machine:

```output
        3:    9:    if (age <= 12) {
        1:   10:        price = 600;
        2:   11:    } else if (age > 65) {
    #####:   12:        price = 500;
        2:   13:    } else if (student == 1) {
        1:   14:        price = 700;
        -:   15:    } else {
        1:   16:        price = 900;
        -:   17:    }
        3:   18:    cout << price << "\n";
```

Read the left margin:
- `3:` on line 9 means all three sample runs reached `if (age <= 12)`.
- `1:` on line 10 means one test (`8 0`) entered that block; the other `2:` continued to line 11.
- `#####:` **on line 12** is an alarm bell: `price = 500;` executed **zero times**! You should never submit a solution while any reachable line still shows `#####`.

Now see why removing `#####` is **necessary, yet not sufficient**. We ran `gcov` on `delivery.teach.cpp` from [[LNG-06.05]]. After one test (`4000 1 1`), line 13 (`cost = 495;`) showed `#####`. Adding one more test (`1000 0 0`) turned every line count positive (`Lines executed: 100.00% of 9`):

```output
        2:   10:    if (total >= 5000 || (member == 1 && total >= 3000)) {
        1:   11:        cost = 0;                          // standard delivery is free
        -:   12:    } else {
        1:   13:        cost = 495;
        -:   14:    }
        2:   15:    if (express == 1) {                    // a second, separate question
        1:   16:        cost += 800;                       // express is never free
        -:   17:    }
```

Every line ran at least once. Still, those two tests (`4000 1 1` and `1000 0 0`) **never** tested `total >= 5000`. They never tested `3000` or `2999`. And they never tested free standard without express (`0`) or paid standard with express (`1295`). Use `gcov` (or your own checklist) to wipe out every `#####`. Then pair it with border triples `(L - 1, L, L + 1)` and independent combinations to catch boundary bugs. Later articles — Debugging and testing (CON-03) and Stress-testing pipeline (CON-08) — automate thousands of random comparisons against a slow brute-force solver. That is the exact method `scripts/stress.js` used to verify every program in this article.

### What it costs

Writing a 10-row test table by hand takes **two minutes**. Running your compiled executable on ten one-line inputs takes less than a tenth of a second. Compare that with a wrong submission in a contest. One wrong verdict costs 20 penalty minutes on an ICPC or Div. 2 scoreboard ([[CON-01.06]]), plus ten anxious minutes hunting for a `<` that should have been `<=`. Remember to compile your final submission or speed test **without** `--coverage`. Coverage counters slow tight loops down and write `.gcda` files to disk.

### Where the picture breaks

- **Doors on a floor plan are easy to count; paths through sequential** `if`**s multiply.** Ten separate `if` statements create 10 doorways on the page, yet up to $2^{10} = 1024$ routes through the building.
- **Some combinations of doors cannot be walked on one trip.** Correlated conditions like `x < 0` and `x > 10` create impossible paths that no input can trigger.
- **Walking through a doorway proves the door opens, not that the sign above it is right.** `100%` line coverage in `gcov` proves line 10 ran on `8 0`. It still misses that line 9 let `12 0` through the wrong door until you test `12` itself.

### Seven small failures

> [!watch] Trusting green sample outputs and submitting immediately
> `cinema-bug.cpp` matched all three samples (`8 0`, `30 1`, `40 0`) while hiding two off-by-one limits (`12` and `65`) and an untested senior branch. Treat passing the samples as "my I/O format compiles and parses," never as "my branches work."

> [!watch] Computing expected test outputs by tracing your own code
> If you trace `if (age <= 12)` on `12 0` to fill in the "Expected" column, you write `600` in both columns and miss the bug. Always compute "Expected" from the problem statement's words first.

> [!watch] Testing inside intervals (`8`, `30`, `70`) instead of border triples (`11, 12, 13` and `64, 65, 66`)
> `8` cannot tell `< 12` from `<= 12`, and `70` cannot tell `> 65` from `>= 65`. Only the cut point `L` itself (flanked by `L - 1` and `L + 1`) distinguishes `<`, `<=`, `==`, `>=` and `>`.

> [!watch] Leaving a reachable branch completely unexecuted
> None of the three samples had `age >= 65`, leaving `#####` on line 12. Make sure at least one test enters every `if`, `else if`, `else`, and `case`.

> [!watch] Ordering overlapping discounts from dearest to cheapest
> Putting `if (student == 1) price = 700;` above `age >= 65` and `age < 12` charged `700` instead of `600` on `10 1` and `700` instead of `500` on `70 1`. Order "lowest wins" chains from smallest value to largest, or use `price = min(price, ...)`.

> [!watch] Testing only one side of `A || B`
> Testing `total >= 5000 || (member == 1 && total > 3000)` only on `6000 1` short-circuited at `total >= 5000`, hiding the `> 3000` bug that fails on `3000 1`. Test each clause of `||` while holding the other clause false.

> [!watch] Forgetting the "skip" path of a bare `if` without `else`
> In `if (express == 1) cost += 800;`, testing only `express == 1` inputs leaves the `express == 0` path untested (for instance, if `cost` was never initialised when `express == 0`!). Every bare `if` has two branches: taken and skipped.

### Check yourself

**1. For the parcel chain in** [[LNG-06.01]] **(cut points at** `2000`**,** `10000`**, and** `30000` **grams, with** `w >= 1`**), list the complete set of border-triple weights you should test.**

<details class="answer">
<summary>Write `L - 1, L, L + 1` around each of the three cut points, plus the lower domain edge</summary>

`1` (smallest allowed weight), `1999, 2000, 2001` around `2000`, `9999, 10000, 10001` around `10000`, and `29999, 30000, 30001` around `30000`. Ten weights test every branch and both sides of every threshold (`4.50, 4.50, 7.90` at the first border; `7.90, 7.90, 15.00` at the second; `15.00, 15.00, REFUSED` at the third).

</details>

**2. A function has an** `if / else if / else if / else` **chain (3 conditions), followed below it by two separate bare** `if` **statements (each without** `else`**). What is the maximum number of execution paths from top to bottom?**

<details class="answer">
<summary>Chains add (`k + 1`); sequential separate choices multiply</summary>

The chain takes exactly one of four branches, including its final `else`. Each later `if` can either run its body or skip it. The maximum is `4 × 2 × 2 = 16` paths. To reach all 16, each branch must permit all four combinations of the two later tests.

</details>

**3. You want to test** `if (a == 0 && b > 5)` **thoroughly. Why isn't testing** `(0, 10)` **(true) and** `(3, 10)` **(false) enough to catch** `b >= 5` **written by mistake?**

<details class="answer">
<summary>Did any test put `b` on its boundary `5` while `a == 0` was true?</summary>

On `(3, 10)`, `a == 0` is false, so `&&` short-circuits and never looks at `b`. On `(0, 10)`, `10 > 5` and `10 >= 5` agree! You need `a == 0` **true** while `b` sits right at the limit `5` — input `(0, 5)` (expected false, buggy `>= 5` gives true) — alongside `(0, 6)` (expected true).

</details>

**4. In the** `gcov` **output for** `cinema-bug.cpp`**, line 11 (**`} else if (age > 65) {`**) had count** `2:`**, while line 12 (**`price = 500;`**) had** `#####:`**. Explain in one sentence why line 11 ran twice when line 12 never ran.**

<details class="answer">
<summary>Distinguish asking the question from entering the block</summary>

Two of the three samples (`30 1` and `40 0`) failed line 9 (`age <= 12`) and **evaluated** the condition `age > 65` on line 11, getting `false` both times, so neither entered line 12.

</details>

**5. Why does** `cinema.contest.cpp` **still print the right answer regardless of the order in which you write its three** `if (...) price = min(price, ...);` **lines?**

<details class="answer">
<summary>Is the minimum of a set affected by order?</summary>

`min` is both commutative and associative: the minimum of `{900, 700, 500}` is `500` no matter which order the numbers arrive in.

</details>

**6. How many of the** $2^2 = 4$ **yes/no paths are possible for two sequential statements** `if (n % 4 == 0) ...` **followed by** `if (n % 2 != 0) ...`?

<details class="answer">
<summary>Can a multiple of 4 also be odd?</summary>

Only **3** paths are possible: `(Y, N)` such as `n = 4`, `(N, N)` such as `n = 2`, and `(N, Y)` such as `n = 3`. The path `(Y, Y)` is impossible because every multiple of 4 is even.

</details>

### Change one thing

The cinema adds a weekday promotion to Example 1: *"On Tuesdays (`tue == 1`), everyone can buy a half-price standard ticket for `450` cents, still paying the lowest price they qualify for."* How does each version adapt? Which new test row checks the overlap with seniors?

In `cinema.contest.cpp`, add one line anywhere among the `min` checks: `if (tue == 1) price = min(price, 450);`. In `cinema.teach.cpp`, `450` is now cheaper than the senior price `500`. So `if (tue == 1) price = 450;` must go at the **very top**, above `else if (age >= 65)`. The revealing overlap test compares a senior on Tuesday (`70 0 1`) with a senior on Wednesday (`70 0 0`). Tested on `(70, 0, 1)`, `(70, 0, 0)`, `(10, 0, 1)`, `(30, 1, 1)` and `(30, 0, 0)`, the updated program printed `450`, `500`, `450`, `450` and `900`.
