---
id: LNG-06.01
title: "If/else if/else"
level: L1
hard: false
prereqs: ["LNG-05.06", "LNG-05.07"]
cues: ["if else if else", "if statement", "else if chain order", "first true condition wins", "narrowest condition first", "separate ifs vs else if", "braces in if", "misleading indentation", "semicolon after if", "empty body warning", "odd or even negative", "n % 2 == 1 bug", "if (x) number as condition", "== true bug", "bool variable condition", "variable not declared in this scope", "if with initializer", "sign of a product overflow"]
---

> [!story] A letter for 15 euros
> A parcel shop charges by weight. Up to 2 kg costs 4.50, up to 10 kg costs 7.90, up to 30 kg costs 15.00, and anything heavier is refused. The new till program has every one of these limits right. Still, a customer with a 1500-gram parcel is asked for 15.00. Here is the program. Which line is wrong?
>
> {{code: LNG-06/parcel-bug.cpp region=bug}}

No line is wrong on its own. The order is wrong. The till asks "is it at most 30 kg?" first, and 1500 g is at most 30 kg. The answer is yes, so the till charges 15.00 and never asks the other questions.

{{trace: LNG-06/parcel-bug.run.md}}

A program that makes choices is a list of questions, and C++ asks them in the order you wrote them. This section shows the three forms of the `if` statement, how a chain of questions finds its answer, and five small mistakes that make a correct-looking program choose the wrong path.

### The picture

> [!picture] A coin sorter
> A coin sorter is a sloping track with holes in it, the smallest hole first. A coin rolls down the track and drops through the first hole it fits. Coins too big for every hole roll on to the end and fall into the last tray.
>
> | Coin sorter | `if` / `else if` / `else` |
> |---|---|
> | The coin | The input value |
> | A hole | A condition |
> | The coin drops through the first hole it fits | The first true condition runs its block |
> | It never reaches the holes after that one | The later conditions are not even asked |
> | The tray at the end | `else`: everything no condition caught |
> | The smallest hole first | The narrowest condition first |

The till in the story is a sorter with the largest hole first. Every coin fits through it, so every coin lands in the same tray.

### One question: `if`

The simplest form asks one question:

`if (w > 30000) { cout << "REFUSED\n"; }`

The part in brackets is the **condition**. The part in braces is the **block**. Modern C calls them the controlling expression and the secondary block [[book:MC:35|(MC, p. 23)]]. If the condition is true, the block runs once. If it is false, the block is skipped and the program goes on after it. An `if` never repeats its block. That is the difference from a loop, which asks the same question again and again ([[LNG-07.01]]).

Any condition from [[LNG-05.06]] and [[LNG-05.07]] fits between the brackets: a comparison, several comparisons joined by `&&` and `||`, or a `bool` variable.

> [!booknote] The family of choices in C and C++
> Modern C groups `if` with four other control statements [[book:MC:35|(MC, p. 23)]]: `switch` picks one label from a set of constants ([[LNG-06.03]]), while `for`, `while` and `do` repeat a block ([[LNG-07.01]]). Two relatives work outside ordinary statements: `? :` chooses between two values inside an expression ([[LNG-06.04]]), and `#if` / `#ifdef` makes the preprocessor keep or drop lines before the compiler runs ([[LNG-02.06]]).

### Two paths: `if` and `else`

Often you want one thing when the answer is yes and another when it is no. Is a number odd or even? A first attempt asks twice: `if (n % 2 == 0)` prints "even", and a second `if` tests for odd. But if a number is not even, you already know it is odd. `else` says exactly that [[book:PAPS:46|(PAPS, p. 34)]]:

{{code: LNG-06/odd.cpp region=odd}}

{{trace: LNG-06/odd.run.md}}

With `else`, exactly one of the two blocks runs, every time. There is no input for which both run, and none for which neither runs.

Look at the condition. A common first version tests `n % 2 == 1` for odd. It looks right and is wrong for negative numbers:

{{code: LNG-06/odd-bug.cpp region=bug}}

{{trace: LNG-06/odd-bug.run.md}}

−7 is odd, but `-7 % 2` is −1, not 1. The remainder takes the sign of the number on the left ([[LNG-04.04]]). So the test fails, and `else` calls −7 even. Comparing with 0 avoids the problem, because a remainder of 0 means "even" for every sign. Test for the case that has only one possible value.

### Example 1 · The parcel price

**The task.** Read a weight w in grams (1 ≤ w ≤ 10^6). Print 4.50 up to 2000 g, 7.90 up to 10000 g, 15.00 up to 30000 g, and REFUSED above that.

Three limits give four answers. An `else if` chain asks one question after another:

{{code: LNG-06/parcel.teach.cpp region=parcel}}

![A parcel of 9000 grams. The first question, w <= 2000, is answered no. The second, w <= 10000, is answered yes, so the price is 7.90 and the third question is never asked.](img/chain.svg)

The chain asks from the top. At the first condition that is true, it runs that block and then jumps past the whole chain. If no condition is true, the `else` block runs. So exactly one of the four blocks runs.

> [!why] Why exactly one block runs, for every weight
> C++ has no separate `else if` statement. `else if (…)` is an `else` whose one statement happens to be another `if`. So the chain is a set of boxes inside boxes: `if (A) {1} else { if (B) {2} else { if (C) {3} else {4} } }`.
>
> - Look at the outer `if`. It runs either block 1 or its `else`, never both and never neither. That is the rule for `if … else`.
> - If it took block 1, the `else` part is skipped as a whole, with everything inside it. Nothing else runs.
> - If it took the `else`, we are left with a shorter chain of the same shape: `if (B) {2} else {…}`. The same rule applies to it.
> - Each step makes the chain one question shorter. The last box is a plain `else` with no question, and it runs if we get that far.
>
> So the program walks down until it either finds a true condition or reaches the last `else`, and it runs exactly one block on the way. Check it on the table below: every row has exactly one price, and the questions after the first "yes" say "not asked".

> [!pause] Before you read on
> Which price does the chain give for 2000 g, and for 2001 g? How many questions does it ask for each?

Here is what the program asks, weight by weight. "Not asked" means the chain had already found its answer.

{{trace: LNG-06/chain.trace.md}}

2000 g gets 4.50 after one question. 2001 g gets 7.90 after two. Look at the comment in the code: "here w is already more than 2000". The second condition is only asked when the first was false. So `w <= 10000` really means "from 2001 to 10000". Each condition in a chain inherits all the "no" answers above it. That is why the chain can be short. You never write `w > 2000 && w <= 10000`.

### The order of the questions

In the story the same three limits were asked in the opposite order. `w <= 30000` came first, and it is true for every weight from 1 to 30000. The coin sorter had its biggest hole first.

There are two ways to get it right. Ask the narrowest question first, as the teaching version does. Or turn the questions around and start from the heavy end with `>`:

{{code: LNG-06/parcel.contest.cpp region=parcel}}

Here `w > 30000` is the narrowest question at the top, and each "no" makes the weight smaller. Both orders work, as long as the first true condition is the right answer for every weight. The rule: **when the conditions overlap, the chain gives each input to the first one that matches.** Put the most special case first. PAPS makes the same point with a game in which a number divisible by both 3 and 5 must be checked before either one alone [[book:PAPS:48|(PAPS, p. 36)]].

A third way removes the order problem: give every condition both ends, such as `w > 2000 && w <= 10000`. Then no two conditions overlap, and any order works. The program tried the classes in a mixed order this way, and 1500, 2000, 9000 and 45000 still got 4.50, 4.50, 7.90 and REFUSED. The price is more typing, and every extra limit is one more place for a typo. Use it when the cases come from a table and you want each row to stand alone.

### Separate `if`s are not a chain

Leave out the `else` words, and you get something else:

{{code: LNG-06/parcel-twice.cpp region=twice}}

{{trace: LNG-06/parcel-twice.run.md}}

1500 g printed three prices. Each `if` is its own question, and nothing tells it that an earlier one was already true. All three are true for 1500, so all three blocks run. Only the last `if` has the `else`, so REFUSED is skipped.

Separate `if`s are right when several things can happen to one input. A delivery can be free and express at the same time, and [[LNG-06.05]] uses two separate questions for that. For "exactly one of these", write `else if`.

### Example 2 · The sign of a product

**The task.** Read two whole numbers a and b, each between −10^18 and 10^18. Print "positive", "negative" or "zero" for the sign of a · b.

The obvious program multiplies and then looks at the result. But a · b can be 10^36, far beyond the 9.2 · 10^18 a `long long` holds ([[LNG-04.03]]). The program printed this for 3,000,000,000 · 4,000,000,000:

{{trace: LNG-06/product-bug.run.md}}

The true product, 1.2 · 10^19, is positive and exceeds the signed 64-bit limit. In this run the program said "negative". Signed overflow is undefined, so you cannot rely on that outcome.

Decide by cases instead. The product is zero if either number is zero. Otherwise it is positive when both have the same sign, and negative when they differ:

{{code: LNG-06/product.teach.cpp region=product}}

{{trace: LNG-06/product.run.md}}

The middle condition compares two `bool` values. `(a > 0) == (b > 0)` is true when both are positive or both are negative. That works only because the zeros were caught first, so in the second line neither number is 0.

The contest version uses the sign trick from [[LNG-05.06]]. Each sign is −1, 0 or 1, and the product of two signs is the sign of the product. It never gets bigger than 1:

{{code: LNG-06/product.contest.cpp region=product}}

Both versions passed 1000 random tests and 8 edge cases against a checker that multiplies in `__int128`, which holds numbers up to about 1.7 · 10^38.

### Braces

Without braces, only the **one** statement after the condition belongs to the `if`. Indenting the next line does not add it:

{{code: LNG-06/braces-bug.cpp region=bug}}

{{trace: LNG-06/braces-bug.run.md}}

The stock is 5, yet "order more" appeared. To the compiler the program says: if the stock is 0, print "sold out". Then, always, print "order more". The indentation tells a story the compiler doesn't read. `-Wall` notices the mismatch:

{{trace: LNG-06/braces-bug.diag.md}}

A related slip is a semicolon right after the condition. `if (stock == 0);` ends the `if` with an empty statement. The block in braces below it is no longer part of anything, so it always runs. The program printed "sold out" with 5 items in stock. `-Wextra` warns about this one:

{{code: LNG-06/empty-body.cpp region=bug}}

{{trace: LNG-06/empty-body.diag.md}}

Write braces around every block, even a block of one line. In contest code a one-line `if` on a single line, like the contest version above, is common and safe. As soon as a block grows to two lines, add the braces.

### Numbers and `bool` as conditions

A condition doesn't have to be a comparison. A number is false when it is 0 and true otherwise ([[LNG-05.07]]). So `if (x % 3)` means "if x is not divisible by 3", and `if (stock)` means "if there is any stock" [[book:MC:36|(MC, p. 24)]]. Tour of C++ shows the same short form for testing against 0 [[book:TOUR:ch01.xhtml|§1.8]].

Whether you write `if (stock)` or `if (stock != 0)` is a question of style [[book:MC:36|(MC, p. 24)]]. Both are fine. What is not fine is comparing with `true`:

{{code: LNG-06/true-bug.cpp region=bug}}

{{trace: LNG-06/true-bug.run.md}}

Two messages are unread, and the program says "nothing new". In `unread == true`, `true` turns into the number 1, and 2 is not 1. The second test, `if (unread)`, asks the question you meant. Even `-Wall -Wextra` said nothing about the first test. Modern C puts it as a rule: don't compare with 0, `false` or `true`; use the truth value itself [[book:MC:38|(MC, p. 26)]].

For a value that **is** a yes or no, use a `bool`, write `true` and `false` rather than `1` and `0` [[book:MC:37|(MC, p. 25)]], and give it a name that reads as a question: `bool late = minutes > 0;`. Then `if (late)` and `if (!late)` read like sentences. With `minutes = 0` the program printed "on time", and `late` itself printed as 0. All scalar values, pointers included, have a truth value too [[book:MC:38|(MC, p. 26)]]; the article Pointers, references and memory comes back to that.

### Where a variable lives

A variable made inside a block exists only until the closing brace. This doesn't compile:

{{code: LNG-06/scope-bug.cpp region=bug}}

{{trace: LNG-06/scope-bug.diag.md}}

Each `cents` lives and dies inside its own braces. When `cout` runs, neither exists. Make the variable before the `if`, and let each branch store a value in it:

{{code: LNG-06/scope.cpp region=scope}}

Sometimes a variable is needed only by the `if` itself. C++17 lets you make it inside the brackets, before the condition. It exists in both branches and disappears after the `if` [[book:TOUR:ch01.xhtml|§1.8]]:

{{code: LNG-06/scope.cpp region=init}}

{{trace: LNG-06/scope.run.md}}

For w = 1500 the rest is 500, and the first branch ran. Use this form when the variable would only clutter the rest of the program.

### What it costs

An `if` costs one comparison, about as much as an addition ([[LNG-05.06]]). A chain of k conditions asks at most k questions. Even 10^5 parcels through a four-way chain are at most 4 · 10^5 comparisons. Next to a time limit of a second, that is nothing.

The real cost of a choice is in testing. A chain of k conditions has k + 1 paths, and each path needs at least one test. The parcel chain has 4 paths and 3 limits, and every limit needs a test on both sides. [[LNG-06.06]] turns this into a method.

### Where the picture breaks

- A coin sorter can only have its holes from small to large, so it can't be built wrong. C++ accepts the conditions in any order, including the order in the story. Nothing warns you.
- A hole tests one thing, the size. A condition can test anything, also several values at once, like `(a > 0) == (b > 0)`.
- The sorter has one track. Separate `if`s are like several sorters side by side, each getting its own copy of the coin.

### Seven small failures

> [!watch] Widest question first
> `if (w <= 30000)` at the top of the chain charged 15.00 for 1500 g. Put the narrowest condition first, or ask from the other end with `>`.

> [!watch] Separate `if`s for "exactly one"
> Three `if`s without `else` printed three prices for one parcel. Join them with `else if`.

> [!watch] No braces
> The second indented line ran although the stock was 5. Only one statement belongs to an `if` without braces.

> [!watch] A semicolon after the condition
> `if (stock == 0);` made the block below it run every time. Delete the semicolon. `-Wextra` warns about it.

> [!watch] `n % 2 == 1` for odd
> −7 was called even, because `-7 % 2` is −1. Test `n % 2 != 0`, or `if (n % 2)`.

> [!watch] `== true`
> With 2 unread messages, `unread == true` was false. In the comparison, `true` becomes the number 1, and 2 is not 1. In a condition alone, every number except 0 counts as true. Write `if (unread)`, or say what you mean: `if (unread > 0)`.

> [!watch] The product first
> `a * b` for 3 · 10^9 and 4 · 10^9 came out negative. Decide the sign from the signs.

### Check yourself

**1. What does the parcel chain print for 10000 g, and for 10001 g?**

<details class="answer">
<summary>Which is the first true condition for each?</summary>

7.90 and 15.00. For 10000 the second condition, `w <= 10000`, is the first true one. For 10001 it is false too, and the third is the first true one. The program printed exactly this.

</details>

**2. A chain sorts temperatures:** `if (t < 0)` **frost,** `else if (t < 10)` **cold,** `else if (t < 25)` **mild,** `else` **hot. What does it print for −1, 0, 10, 24 and 25?**

<details class="answer">
<summary>Remember what each condition inherits</summary>

frost, cold, mild, mild, hot. 0 is not below 0, so it is "cold". 10 is not below 10, so it is "mild". 25 is not below 25, so it falls to `else`. The program printed the same five words.

</details>

**3. In words, what does** `if (x % 3)` **ask? What does it answer for 9, 10, −4 and 0?**

<details class="answer">
<summary>When is a remainder 0?</summary>

"Is x not divisible by 3?" For 9: no. For 10: yes (rest 1). For −4: yes, the rest is −1, which is not 0 and counts as true. For 0: no. The program printed no, yes, yes, no.

</details>

**4.** `int stock = 0; if (stock) cout << "in stock"; else cout << "sold out";` **What is printed?**

<details class="answer">
<summary>Which numbers count as false?</summary>

"sold out". 0 is the only number that counts as false.

</details>

**5. A 70-year-old runs this:** `if (age >= 18) cout << "adult "; if (age >= 65) cout << "senior ";` **What is printed? Is that a bug?**

<details class="answer">
<summary>Is it one question or two?</summary>

"adult senior". These are two separate questions, so both blocks run. It is a bug if the program should print one word per person; then the senior test must come first and the two must be joined with `else if`. It is fine if a person can be both.

</details>

**6. Why does the teaching version of Example 2 need its first condition before the second? What would** `(a > 0) == (b > 0)` **say for a = 0, b = −5?**

<details class="answer">
<summary>Is 0 positive?</summary>

`0 > 0` is false and `-5 > 0` is false, so the two are equal, and the test would say "positive". The product is 0. The first condition takes all zeros away, so the second only ever sees non-zero numbers.

</details>

### Change one thing

The shop adds a cheaper class: up to 500 g costs 2.20. Where does it go in each version?

In the teaching version, which starts with the lightest class, the new question is the narrowest of all. It goes to the very top: `if (w <= 500)` 2.20, then `else if (w <= 2000)` 4.50, and so on. In the contest version, which starts at the heavy end, it goes to the bottom. `else if (w > 500)` 4.50, and the last `else` becomes 2.20. The program ran both new chains for 400, 500, 501 and 2000 g. Both printed 2.20, 2.20, 4.50, 4.50. A new class goes where its question is narrowest compared with the questions around it, and the inherited "no" answers do the rest.
