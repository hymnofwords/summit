---
id: LNG-15.04
title: "Strict weak ordering (why a bad comparator crashes)"
level: L1
hard: false
prereqs: [LNG-15.03]
cues: ["strict weak ordering", "bad comparator", "comparator <=", "runtime error in sort", "transitivity", "irreflexive", "asymmetric", "equivalence", "heap corruption", "_GLIBCXX_DEBUG", "invalid comparison function", "epsilon comparison"]
---

### It passed my tests, and then it crashed

A contestant writes a comparator and tries it on the sample. The output is right. The first few submissions go through. Then one test gives **Runtime error**. No message, no line number. The comparator looks fine:

```text
sort(a.begin(), a.end(), [](int x, int y) { return x <= y; });
```

Everyone's first thought is: "`<=` is only a small difference from `<`. How can it matter?" It matters a great deal. This section explains why `sort` can break on such a line, which rules a comparator has to follow, and how to check them before the judge does.

> [!picture]
> **Everyday picture: rock, paper, scissors used as a ranking.** Suppose a club decides to rank its members by the game rock, paper, scissors. Rock beats scissors, scissors beat paper, paper beats rock. Now ask the clerk to arrange rock, scissors and paper in a line from "best" to "worst". Whoever stands first has somebody who beats them. Put the paper in front, and the scissors beat it. Put the scissors in front, and rock beats them. The clerk goes round the ring and never finishes.
>
> | At the club | In C++ |
> |---|---|
> | "Beats" as the rule for who goes first | the comparator |
> | A ring where everyone is beaten | a comparator that breaks transitivity |
> | The clerk who never finishes | `sort` runs forever, or reads outside the array |
> | Two players of the same kind | equivalent elements |
> | A player who "beats" themselves | `comp(a, a)` is true, as with `<=` |
> | A ranking that has a first place | a **strict weak ordering** |

![Rock before scissors before paper before rock, a ring with no first element](img/cycle.svg)

### The idea in plain words

A ranking only makes sense if it has no loops and no contradictions. Mathematicians list what that means. A rule `comp(a, b)`, read as "`a` goes strictly before `b`", is a **strict weak ordering** if it satisfies four conditions. In plain words:

1. **Nothing goes before itself.** `comp(a, a)` is `false`.
2. **Not both ways.** If `comp(a, b)` is `true`, then `comp(b, a)` is `false`.
3. **Chains hold.** If `a` goes before `b` and `b` goes before `c`, then `a` goes before `c`.
4. **Ties form groups.** Call `a` and `b` *equivalent* if neither goes before the other. If `a` is equivalent to `b`, and `b` to `c`, then `a` must be equivalent to `c`.

The first three give a proper "before" with no loops. The fourth says that elements that tie can be treated as one group. The groups themselves are ordered.

`sort` is built on the assumption that these four hold. It is a promise made by the person who writes the comparator. If the promise is broken, the library may do anything.

### The precise version

Here are common comparators and which of the four rules they satisfy. Each line in the table was checked with the test function shown below.

| Comparator | Valid? | What breaks |
|---|---|---|
| `x < y` | yes | nothing |
| `x > y` | yes | nothing |
| `x % 3 < y % 3` | yes | nothing; numbers with the same remainder tie |
| `x <= y` | **no** | rule 1: `comp(x, x)` is true |
| `x + 1 < y` | **no** | rule 4: `1` ties with `2`, `2` ties with `3`, but `1` does not tie with `3` |
| the two tests `a.x < b.x` and `a.y < b.y` joined by "or" | **no** | rule 2: for `(5, 1)` and `(3, 2)` the rule says yes in both directions |
| `true` | **no** | rules 1 and 2 |
| uses `rand()` | **no** | the answer for the same pair changes |

The test function takes a small list of sample values and goes through all pairs and triples:

{{code: LNG-15/snippets.cpp region=rule-check}}

It checks the four conditions in order. The three nested loops cost `s³` steps, so keep the sample small, around ten values. Put equal values and values near the edge in it. The test is for *you*, while developing. It never goes into a submission.

### Example 1: the `<=` that crashes

Here is the line from the start of this section in a complete program. It sorts 50 values in which many are equal. Only the three values `0`, `1` and `2` occur, so ties are everywhere.

{{code: LNG-15/at-most.cpp}}

{{code: LNG-15/at-most.run.md}}

The program even printed `done`, which looks like success. Then it died on the way out with the exit code `0xC0000374`, the code for a corrupted heap. The sort had written outside the vector, and the damage was found only later, when the memory was given back. There was no "assertion failed" and no line number. The crash is far from its cause, which makes it hard to find.

Why? The sorting method in this library uses loops that walk through the data and stop at the first element that is "not smaller than" a reference value. The loops have no check for the end of the range. They do not need one: if the rule is a strict weak ordering, a stopping element always exists inside the range. With `<=`, an element is "not smaller than" a copy of itself only if the rule says so, and `x <= x` says the opposite. When many elements are equal, the loop can run past the end. The exact details depend on the compiler version, and that is the point. The behaviour is undefined, and it can change with the input size, the compiler or the order of the data.

The same program with a small or already-sorted input can run fine. The risk grows with many equal elements, which is why a comparator like this often passes the sample and fails a big test.

A **checking build** finds the mistake at once. The flag `-D_GLIBCXX_DEBUG` makes the library test the rules while sorting:

{{code: LNG-15/at-most-debug.run.md}}

The message names the rule that failed: "comparison doesn't meet irreflexive requirements, `assert(!(a < a))`". That is rule 1. Compile locally with this flag when a sort misbehaves. The judge does not use it.

### Example 2: wrong output without a crash

A broken comparator does not always crash. Sometimes it merely sorts wrongly. The program below sorts the same eight values with the rule `x + tol < y`. It means "`x` goes before `y` only if it is smaller by more than `tol`", a kind of tolerance:

{{code: LNG-15/tolerance.cpp}}

{{code: LNG-15/tolerance.run.md}}

With `tol = 0` the rule is the normal `<`, and the output is correct. With `tol = 2` or `tol = 3` the output is *not sorted*, and the program ran to the end without any complaint. A rule with a tolerance breaks rule 4. The value `0` ties with `1` and `1` with `2`, but `0` does not tie with `2`. The ties do not form groups, so `sort` cannot decide where to put things.

This is the standard trap in problems with real numbers: "two values are equal if they differ by less than `10^-9`". Never put this into a comparator. Sort with the plain `<`, and apply the tolerance in a **separate pass** over the sorted data ([[LNG-15.06]]).

### Example 3: a clever rule that is valid

Not every unusual rule is broken. Take the problem "join `n` numbers, written as text, into the largest possible number". Plain alphabetical order fails: `"3"` should go before `"30"`, but `"30" > "3"` as text. The right rule compares the two possible joins:

{{code: LNG-15/snippets.cpp region=concat}}

For two parts `a` and `b`, `a` goes first when `a + b` is larger than `b + a`. These are texts of equal length, so the text order is the number order. Here are five pairs:

{{trace: LNG-15/join.trace.md}}

For `3` and `30`, the joins `330` and `303` show that `3` goes first. For `7` and `77`, both joins are `777`, so the two tie.

Is this rule a strict weak ordering? It looks like it could be a loop, and it needs a proof.

> [!why]
> **Why** `a + b > b + a` **is a valid rule.** Let `|x|` be the number of digits of `x`. Joining gives `a + b = a · 10^|b| + b` and `b + a = b · 10^|a| + a`. The condition `a + b > b + a` is `a · (10^|b| − 1) > b · (10^|a| − 1)`. Both factors `10^|a| − 1` and `10^|b| − 1` are positive, so divide by their product: the condition becomes `a / (10^|a| − 1) > b / (10^|b| − 1)`. Define `f(x) = x / (10^|x| − 1)`. Then the rule says exactly "`f(a)` is larger than `f(b)`". It compares ordinary numbers, and `>` on numbers is a strict weak ordering. So the rule is valid, and equal `f` values are the ties. The test: `f("3") = 3/9 = 0.333…` and `f("30") = 30/99 = 0.303…`, so `3` goes first.

The proof turned a strange-looking rule into a comparison of numbers. That is the general method. To show that a comparator is valid, find a **key** that is a number, a string, or a tuple, such that the rule says "key of `a` is smaller than key of `b`". Anything that compares keys with `<` is automatically valid.

The last detail is the all-zero case. If the largest part is `"0"`, all parts are `"0"`, and the answer is `0`, not `000`. The code handles it with one `if`.

### How to stay safe

Four habits remove nearly every problem:

1. **Compare keys, not formulas.** Make the rule `key(a) < key(b)`, or a chain of "if different, decide" lines, each with `<` or `>`.
2. **Never use** `<=` **or** `>=` **in a comparator.** The last line must be a strict comparison.
3. **No real-number tolerances inside the rule.** Round, scale to whole numbers, or deal with ties afterwards.
4. **Test with ties.** Put equal elements in your samples. Most mistakes hide there.

If a comparator breaks one of these habits for a good reason, use the test function above on a few samples before submitting.

### What it costs

A valid comparator costs nothing extra. An invalid one costs everything: undefined behaviour can mean a crash, an endless loop, or silently wrong output. The checking build costs roughly three times as much run time, which is fine on small test inputs.

### Where the picture breaks

In a club, players can see the ring and notice it. `sort` does not look at the whole picture. It only asks about pairs and trusts the answers. The loop in the rock-paper-scissors ring appears in the *answers*, and the library has no way to detect it, unless you compile with the checking build.

Real data may not even contain the loop. Rock, scissors and paper must all be present for the ring to show. A broken comparator can sort 100 test cases correctly and fail only when a certain combination of values occurs. The absence of a visible failure proves nothing.

### Common mistakes

> [!watch]
> `<=` **or** `>=` **in the comparator.** Symptom: runtime error on large tests with many equal values. Cause: `comp(a, a)` is true, which breaks rule 1. Fix: use `<` or `>`.

> [!watch]
> **Joining two keys with a plain "or".** Symptom: wrong order, or a crash. Cause: `a.x < b.x || a.y < b.y` is true in both directions for some pairs. Fix: the second key counts only if the first keys are equal.

> [!watch]
> **A tolerance for real numbers.** Symptom: output that is almost sorted but not quite. Cause: `a < b - eps` breaks rule 4. Fix: sort with plain `<` and merge close values afterwards.

> [!watch]
> **Returning a number.** Symptom: random order. Cause: `return a - b;` is "true" for every nonzero difference. Fix: `return a < b;`.

> [!watch]
> **A rule that depends on outside state.** Symptom: the result changes from run to run. Cause: the comparator reads a counter, a random number or data that changes during the sort. Fix: the answer for a pair must depend only on the pair.

> [!watch]
> **Trusting small tests.** Symptom: the sample passes, the judge says Runtime error. Cause: the broken rule only fails with many ties or a particular arrangement. Fix: compile with `-D_GLIBCXX_DEBUG` and test with arrays full of equal values.

> [!watch] **A missing number that breaks every comparison.** Symptom: a list with one failed division is not sorted at all. Cause: `0.0 / 0.0` gives NaN, and `NaN < x` and `x < NaN` are both false. So NaN counts as equal to everything, although 1 and 2 are different. Fix: remove such values before sorting, or give them a fixed place in the rule.


### Check yourself

1. **Q1:** Which of the four rules does `x <= y` violate?

<details class="answer">
<summary>Show answer</summary>

Rule 1. For equal values, `comp(x, x)` returns `true`, but nothing may go strictly before itself. Rule 2 is also violated for two equal values.

</details>

2. **Q2:** `comp(a, b) = (a % 10 < b % 10)`. Is it a strict weak ordering?

<details class="answer">
<summary>Show answer</summary>

Yes. The key is the integer remainder `a % 10`. Comparing keys with `<` gives a strict weak order, and equal remainders form ties. For negative inputs, distinguish the C++ remainder from the last written digit. For instance, `-13 % 10` is −3, so −13 and 13 do not tie.

</details>

3. **Q3:** Why can `sort` read outside the vector when the rule is invalid?

<details class="answer">
<summary>Show answer</summary>

Its inner loops stop at an element that is not smaller than the pivot, with no check for the end of the range. A valid rule guarantees that such an element exists. An invalid rule may not, and the loop runs past the end.

</details>

4. **Q4:** The rule is `a.x < b.x || a.y < b.y`. Give two points where it contradicts itself.

<details class="answer">
<summary>Show answer</summary>

`a = (5, 1)` and `b = (3, 2)`. Then `comp(a, b)` is true because `1 < 2`, and `comp(b, a)` is true because `3 < 5`. Both ways at once break rule 2.

</details>

5. **Q5:** How do you find which rule a comparator breaks on your own machine?

<details class="answer">
<summary>Show answer</summary>

Compile with `-D_GLIBCXX_DEBUG` and run on data with many equal elements. The library stops with a message naming the rule. You can also check all pairs and triples of a small sample with a test function.

</details>

6. **Q6:** The rule says "a before b if `abs(a − b) > 1` and `a < b`". Why is it invalid? Use 1, 2 and 3.

<details class="answer">
<summary>Answer</summary>

1 and 2 count as equal, and 2 and 3 as well. But 1 comes before 3. "Equal" must carry over from neighbour to neighbour, and here it does not.

</details>

### Variants and extensions

- **Why the library wants a strict rule.** With a strict rule, "equivalent" is exactly "neither goes before the other". A rule with `<=` cannot express ties at all.
- **Other users of the same rule.** `set`, `map`, `priority_queue`, `lower_bound` and `unique_copy` use comparators too. An invalid rule corrupts a `set` as well, for example by losing elements.
- **Partial orders.** Some relations, such as "divides" on numbers, are not total: `2` and `3` are unrelated, but `4` is related to `2` and not to `3`. They fail rule 4. To sort such things, find a numeric key first.
- **Total order in testing.** A debugging trick is to add the original index as the last key. Then no two elements tie, and any hidden tie problem disappears.

### What to practise next

- **Drill 1:** for each comparator in the table, write two or three sample values that expose the violation by hand.
- **Drill 2:** run the rule-check function on `a % 4 < b % 4` and on `abs(a) < abs(b)` with samples from `−3` to `3`.
- **Drill 3:** solve practice problem 02, "Biggest number", and then try the wrong rule `a > b` on text to see how the result differs.

### Quick recap

- A comparator must be a strict weak ordering: nothing before itself, not both ways, chains hold, and ties form groups.
- `<=` breaks the first rule. With many equal values it can corrupt memory.
- A tolerance can break the rule for ties. With `x + 1 < y`, `1` ties with `2` and `2` ties with `3`, yet `1` comes before `3`. Sort by the actual values first.
- To show that a clever rule is valid, find a numeric key that it compares.
- `-D_GLIBCXX_DEBUG` names the violated rule. Testing with ties finds most mistakes.
