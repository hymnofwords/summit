---
id: LNG-05.06
title: "Comparisons"
level: L1
hard: false
prereqs: ["LNG-05.03", "LNG-04.01"]
cues: ["< <= > >= == !=", "at least means >=", "at most means <=", "more than less than", "off by one at the limit", "= instead of ==", "if (x = 0) bug", "0 < x < 10 does not work", "true is 1 false is 0", "count with a comparison", "rank place with ties", "compare strings", "string \"10\" < \"9\"", "compare characters uppercase lowercase", "signed unsigned comparison warning", "size() - 1 on empty", "sign of a number"]
---

> [!story] Exactly 120 centimetres
> A sign in front of a roller coaster says: "You must be at least 120 cm tall." The park's new gate checks each child with a sensor and a small program. On the first day a girl who is exactly 120 cm tall is turned away. Her parents measure her twice. 120 cm. The program had `if (height > 120)`. Who is right?

The sign is right, and the program is wrong by one tiny character. "At least 120" includes 120 itself. `>` leaves it out. The sizes in between, 119 and 121, give the same answer with `>` and `>=`. Only the edge case differs, and that's where the trouble always is.

Comparisons are easy to type and easy to get slightly wrong. This section shows the six comparison operators, how to translate words into them, what their result really is, and four traps that every beginner falls into at least once.

### The picture

> [!picture] The sign in front of a ride
> A member of staff holds a measuring stick next to each child. The sign tells them the rule. The answer is always yes or no.
>
> | At the ride | In the program |
> |---|---|
> | The child's height | The value `h` |
> | The mark on the measuring stick | The limit, `120` |
> | "At least 120 cm" | `h >= 120` |
> | "Taller than 120 cm" | `h > 120` |
> | "Under 120 cm, free entry" | `h < 120` |
> | "Exactly on the mark" | `h == 120` |
> | Yes, you may ride / no, you may not | `true` or `false` |

### Six operators, three test values

There are six comparisons. Each takes two values and gives `true` or `false`. The program below printed all six for a child one centimetre under the limit, exactly at it, and one centimetre over it:

{{trace: LNG-05/sides.trace.md}}

Read the middle row. At exactly 120, `<` and `>` are false, while `<=` and `>=` are true. The other two rows are the same for each pair: 119 gives the same answer for `<` and `<=`, and 121 the same for `>` and `>=`. **The only height that tells** `>` **and** `>=` **apart is the limit itself.** So when you test a comparison, always test the limit, one below and one above.

![A number line around 120 with four arrows. h < 120 ends just before 120 with an open circle. h <= 120 includes 120 with a filled circle. h > 120 starts just after 120 with an open circle. h >= 120 includes 120 with a filled circle.](img/limit.svg)

The picture uses the circles you know from maths. A filled circle means "this point belongs to it", an empty one means "up to here, but not this point".

> [!why] Why three test values are enough
> A comparison with one limit splits all numbers into three groups: below the limit, the limit itself, and above it. Inside each group every number gives the same answer. 50 and 119 both fail `h >= 120`, and 121 and 250 both pass. So one number from each group tests every case the comparison can have. 119, 120 and 121 are the most useful choice, because they are the closest to the edge, where a wrong sign shows.

### The opposite of a comparison

Often you need the "no" side of a test: who may **not** ride? The opposite of "at least 120" is "under 120", not "under or equal". The program checked `!(h < 120)` (the `!` means "not", [[LNG-05.07]]) against `h >= 120` and `h > 120` for 119, 120 and 121. The first two agreed on all three heights. `h > 120` disagreed at 120.

| A comparison | Its exact opposite |
|---|---|
| `h < 120` | `h >= 120` |
| `h <= 120` | `h > 120` |
| `h == 120` | `h != 120` |

Each pair splits the numbers between them, and the limit goes to exactly one side. When you turn a rule around, move the limit to the other side. Don't drop it.

### From words to signs

Statements in contests use a handful of phrases for comparisons:

| The statement says | You write |
|---|---|
| at least x, no less than x, x or more, minimum x | `>= x` |
| at most x, no more than x, up to x, maximum x | `<= x` |
| more than x, over x, exceeds x | `> x` |
| less than x, under x, below x, fewer than x | `< x` |
| exactly x, equals x | `== x` |
| not x, differs from x | `!= x` |
| between a and b | Read again. Usually both included: `a <= x && x <= b` |

"Between" is the dangerous word. Most contest statements say "between 1 and 100, inclusive", and then both ends count. When the statement doesn't say, look at the samples. The `&&` that joins the two tests comes in [[LNG-05.07]].

### The result is a number

A comparison gives `true` or `false`. In C++ these are of type `bool`, and in calculations they turn into 1 and 0 [[book:MC:50|(MC, p. 38)]]. So you can add them:

{{code: LNG-05/sign.cpp region=sign}}

{{trace: LNG-05/sign.run.md}}

`(x > 0) - (x < 0)` is the sign of x: 1 for positive, −1 for negative, 0 for zero. For x = −8 the first part is 0 and the second is 1, so 0 − 1 = −1. The same trick counts things without an `if`, as the first example shows. Later, LNG-10 uses a comparison as an index into an array, to count two groups at once.

### Example 1 · Who may ride?

**The task.** n children stand in the queue, and the ride's limit is L cm. A child may ride if they are at least L cm tall. Print how many children may ride, and how many of them are exactly L cm tall. (1 ≤ n ≤ 2·10^5, all heights and L from 50 to 250)

```input
5 120
119 120 121 98 120
```

```output
3 2
```

> [!pause] Count by hand
> Which three children may ride? Which two are exactly on the mark?

The three at 120, 121 and 120 may ride. Two of them are exactly 120. The child at 119 and the child at 98 may not.

{{code: LNG-05/ride.teach.cpp region=ride}}

`allowed += height >= limit;` adds 1 when the comparison is true and 0 when it is false. By the rank table in [[LNG-05.03]], the comparison is done first and the `+=` last. The contest version says the same with `if`, which some readers find clearer:

{{code: LNG-05/ride.contest.cpp region=ride}}

With `>` instead of `>=`, the program would have counted 1 child instead of 3. Two children were exactly at the limit, and both were lost.

### Example 2 · Your place in the race

**The task.** You and three other runners ran the same course. A shorter time is better. Runners with the same time share a place. Print your place. (All times between 1 and 10^18)

```input
62 60 62 71
```

```output
2
```

Your time is 62. One runner was faster, with 60, so you are second. The other runner with 62 shares your place: they don't push you down. The runner with 71 is behind you.

**The rule:** your place is 1 plus the number of runners who were **strictly** faster.

{{code: LNG-05/rank.teach.cpp region=rank}}

> [!why] Why strictly faster, and not "faster or equal"
> Everyone in front of you pushes you down by one place. A runner with the same time is not in front of you, they are beside you. So only times **smaller** than yours count. If you used `<=`, the runner with 62 would push you to third place, and they in turn would be pushed to third by you: two runners with the same time would both be "behind" each other. Check with the sample: the program with `<=` printed 3, with `<` it printed 2.

This kind of ranking, where equal results share a place and the next place is skipped, is used in most sports tables: 1, 2, 2, 4. The contest version works for any number of other runners, reading until the input ends ([[LNG-03.04]]):

{{code: LNG-05/rank.contest.cpp region=rank}}

### Comparing letters and texts

Comparisons work on characters and on texts too:

{{code: LNG-05/texts.cpp region=texts}}

{{trace: LNG-05/texts.run.md}}

- **Characters are compared by their number.** 'a' < 'b' is true. But 'a' < 'B' is false, because all capital letters come before all small letters in the character table ([[LNG-04.01]]).
- **Texts are compared like words in a dictionary.** The first different letter decides. "apple" comes before "banana". If one text is the start of the other, the shorter one comes first: "app" before "apple".
- **Texts of digits are not numbers.** "10" < "9" is true, because '1' comes before '9'. As numbers, 10 < 9 is false. If you read numbers into a `string`, they compare as text.

### Four traps

**One = too few.** `=` stores, `==` compares. A Tour of C++ points this out in one line, and it is still the most common bug in this section [[book:TOUR:ch01.xhtml|§1.4.1]]:

{{trace: LNG-05/assign-bug.diag.md}}

{{trace: LNG-05/assign-bug.run.md}}

`if (lives = 0)` stores 0 in lives, and the value of the assignment, 0, counts as false. So "game over" never appears, and the program has quietly set the lives to 0. The warning shows up with `-Wall`. That is one more reason to always compile with it ([[LNG-01.04]]).

**A chain like in maths.** In maths, 0 < x < 10 means x is between 0 and 10. C++ reads it as `(0 < x) < 10`. The first part is 0 or 1, and both are smaller than 10, so it is always true:

{{code: LNG-05/chain-bug.cpp region=bug}}

{{trace: LNG-05/chain-bug.run.md}}

All three print 1, even −5 and 50. The compiler noticed twice:

{{trace: LNG-05/chain-bug.diag.md}}

Write `0 < x && x < 10`.

**Signed against unsigned.** A negative `int` compared with an `unsigned` number is turned into a huge positive number first ([[LNG-04.02]]). So `-1 < 1u` is false. The same happens with `.size()`, which is unsigned: for an empty text, `s.size() - 1` is 18446744073709551615, not −1. `-Wall` warns with "comparison of integer expressions of different signedness". Store sizes in an `int` or `long long` before you subtract, or write `i + 1 < s.size()` instead of `i < s.size() - 1`.

**Decimals with ==.** Two `double` values that should be equal are often a tiny bit apart. `0.1 + 0.2 == 0.3` printed 0, which means false. Compare them with a tolerance, as [[LNG-04.06]] shows.

### What it costs

A comparison costs about as much as a `+`. Counting with `+= (h >= limit)` and with an `if` run at the same speed in a contest. Choose the one you can read faster.

### Where the picture breaks

- Staff at a ride can be kind and let a child of 119.5 cm through. A comparison is never kind. 119 is not at least 120, ever.
- A sign has words like "at least", which you have to translate. If you translate wrongly, the program follows your translation, not the sign.
- A measuring stick only compares heights. C++ compares letters and texts too, with its own rules for capital letters and for digits.

### Seven small failures

> [!watch] More than instead of at least
> `h > 120` for "at least 120" counted 1 child instead of 3 in Example 1. Write `h >= 120`.

> [!watch] One equals sign too few
> `if (lives = 0)` does not ask anything. It **sets** lives to 0, and the result 0 counts as false. So the message "game over" never appears, and the lives are gone. Write `==`. With `-Wall` the compiler warns here.

> [!watch] A chain as in maths
> `0 < x < 10` is calculated from the left. For x = 50, `0 < 50` is true, that is 1, and `1 < 10` is true as well. The test accepts every number. Write both parts: `0 < x && x < 10`.

> [!watch] A tie that pushes you down
> Place = 1 + (others `<=` mine) gives 3 instead of 2 for 62 against 60, 62 and 71. Count only strictly better times.

> [!watch] Comparing digits as text
> `string("10") < string("9")` is true. Texts are compared letter by letter, and '1' comes before '9'. A list of scores is then sorted as 10, 100, 9. Read numbers into an `int` or `long long`.

> [!watch] All capital letters come first
> `'a' < 'B'` is false, because the codes are 97 and 66. In a sorted list of names, "Zoe" then stands before "adam". Compare letters of the same case, or convert them first (LNG-11).

> [!watch] Below zero is above everything
> `-1 < 1u` is false, and `s.size() - 1` is huge for an empty text. Keep sizes in signed types before subtracting.

### Check yourself

**1. For any two whole numbers x and y, what is** `(x < y) + (x == y) + (x > y)`**?**

<details class="answer">
<summary>How many of the three can be true at once?</summary>

Always 1. Exactly one of "smaller", "equal" and "larger" is true, so exactly one of the three parts is 1. The program tried all 25 pairs from −2 to 2 and found 1 every time.

</details>

**2. What does** `(x <= y) + (x >= y) - 1` **compute?**

<details class="answer">
<summary>Try x = y, then x < y</summary>

1 if x equals y, and 0 otherwise. When they are equal, both parts are true: 1 + 1 − 1 = 1. When they differ, exactly one is true: 1 − 1 = 0. It is a roundabout way to write `x == y`.

</details>

**3. Translate: "a passenger may take no more than 3 bags".**

<details class="answer">
<summary>Does 3 itself pass?</summary>

Use `bags <= 3`. Three bags are allowed and four are not. Testing exactly 3 distinguishes this condition from `bags < 3`.

</details>

**4. Predict the output of** `cout << (5 > 3) + (2 > 7) + ('z' > 'a');`**.**

<details class="answer">
<summary>Turn each comparison into 0 or 1</summary>

2. 5 > 3 is 1, 2 > 7 is 0, and 'z' comes after 'a', so 1. Together 2.

</details>

**5. Find the bug:** `if (score = 100) cout << "perfect";`

<details class="answer">
<summary>What happens to score?</summary>

The line stores 100 in score, and 100 counts as true, so it always prints "perfect" and destroys the real score. Write `score == 100`.

</details>

**6. Explain in three sentences why the race place uses** `<` **and not** `<=`**.**

<details class="answer">
<summary>Who stands beside you, not in front?</summary>

Your place is 1 plus the number of runners in front of you. A runner with the same time shares your place and is not in front of you. So only strictly smaller times may push you down.

</details>

### Change one thing

In Example 2 the race becomes a jumping competition. Now a **larger** number is better, the length of the jump. What changes?

Only the direction of the comparison. Your place is 1 plus the number of jumps that are strictly longer than yours. With your 62 against 70, 62 and 55, it is 1 + (70 > 62) + (62 > 62) + (55 > 62) = 2. The program printed 2. When a statement says "better", find out first which direction it means. That one word decides between `<` and `>`.
