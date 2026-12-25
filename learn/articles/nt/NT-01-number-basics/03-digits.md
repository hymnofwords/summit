---
id: NT-01.03
title: "Digits"
level: L2
hard: false
prereqs: [NT-01.02]
cues: ["digits", "digit sum", "number of digits", "reverse a number", "palindromic number", "digit by digit", "n % 10", "n / 10", "place value", "casting out nines", "divisible by 9", "digital root", "smallest number with digit sum", "digits in base b", "base -2", "negative base", "balanced ternary", "leading zeros", "number as string"]
---

### The number behind the number

The number 9045 is a value, and it is also a list of four digits: 9, 0, 4, 5. Most of the time you work with the value. For some problems the digits are what matter: "add up the digits", "reverse the number", "is it the same read backwards", "build the smallest number whose digits add up to 20".

Digits also hide a strong tool for divisibility. Is 123,456,789 divisible by 9? You can divide, or you can add the digits: 1 + 2 + … + 9 = 45, and 45 is a multiple of 9. That shortcut works for every number, and by the end of this section you will see why.

This section covers how to take a number apart with `% 10` and `/ 10`, how to put it back together, how many digits a number can have in each integer type, and the useful facts about digit sums. You already met digit-by-digit loops in [[LNG-07.02]]. Here they become a problem-solving tool.

> [!picture]
> **Everyday picture: a till with one drawer for each place.** A cash till has a drawer for coins of one, a drawer for notes worth ten, a drawer for notes worth a hundred, and so on. The number 347 means three notes of a hundred, four notes of ten and seven coins of one. The digits are the **counts in the drawers**. The digit sum is the total number of notes and coins. The bank may swap one note of ten for ten coins of one. The value is the same, but the number of pieces goes up by 9.
>
> | At the till | In the program |
> |---|---|
> | drawer for ones | the last digit, `n % 10` |
> | emptying the ones drawer | `n /= 10`, the next drawer becomes the last one |
> | how many pieces in a drawer | the digit, from 0 to 9 |
> | total number of pieces | the digit sum |
> | swapping a ten for ten ones | the value stays; the digit sum changes by 9 |
> | a drawer with more than 9 pieces | not a valid digit; exchange upwards first |

![A till with three drawers holding 3, 4 and 7 coins for the number 347, a total of 14 coins. Below, one coin is taken from the tens drawer and ten are put in the ones drawer, giving 3, 3 and 17 coins, a total of 23. Notes say 347 mod 9 is 5 and 14 mod 9 is 5, and every exchange changes the coin count by a multiple of 9.](img/drawers.svg)

### The idea in plain words

A number in base 10 is a sum of digits times powers of ten:

`n = d₀ + 10·d₁ + 100·d₂ + …`

The last digit `d₀` is the remainder of `n` divided by 10, which is `n % 10`. Dividing `n` by 10 and dropping the remainder removes that digit: `n / 10` is the number with `d₀` cut off. Repeating the two steps lists the digits from right to left, until `n` becomes 0.

Each digit is a number from 0 to 9. A number with `k` digits lies between `10^(k−1)` and `10^k − 1` (the number 0 counts as one digit). The loop runs once per digit, so processing a number takes about `log₁₀ n` steps. For a `long long` that is at most 19 steps.

The most useful fact about digit sums is this: **a number and its digit sum leave the same remainder when divided by 9** (and by 3). The picture explains it. Swapping a note of ten for ten coins keeps the value but adds 9 pieces. Going from the digit representation to the digit sum is a chain of such swaps, each one adding or removing a multiple of 9. So `n` and its digit sum differ by a multiple of 9.

Repeating "replace the number by its digit sum" until one digit remains gives the **digital root**. For `n > 0` it equals `1 + (n − 1) mod 9`.

### The precise version

Taking a number apart, from the right:

{{code: NT-01/digits.cpp region=digits-of}}

It uses a `do-while` loop, so `0` yields one digit instead of none. The digits come out least significant first. Many problems only need a count or a sum, and then no list is needed:

{{code: NT-01/digits.cpp region=digit-sum-count}}

Reversing and rebuilding a number are the same loop in a different direction:

{{code: NT-01/digits.cpp region=reverse-number}}

{{code: NT-01/digits.cpp region=from-digits}}

`reverseNumber(120)` is 21, because the zero ends up in front and vanishes. The rebuild loop multiplies by 10 and adds a digit each time. It overflows if the number has more digits than the type holds, so a list of 19 digits needs care.

The digit in a chosen place, and digits in other bases, need only small changes:

{{code: NT-01/digits.cpp region=digit-at}}

{{code: NT-01/digits.cpp region=base-digits}}

In base `b`, replace 10 by `b`. The binary digits of 6 come out as 1, 1, 0.

When the number arrives as text, you can use the characters directly. Each digit character `c` has value `c - '0'` ([[LNG-11.03]]):

{{code: NT-01/snippets.cpp region=digits-via-string}}

Combining a digit sum with divisibility is a typical contest check. The function below tests whether a number is divisible by its own digit sum:

{{code: NT-01/snippets.cpp region=divisible-by-digit-sum}}

The first trace shows five numbers taken apart, including 0 and 10¹⁸. Then it checks the digit-sum rule modulo 9:

{{trace: NT-01/digits.trace.md}}

For `n = 987654321` the digit sum is 45. Both `n mod 9` and `45 mod 9` are 0. The digital root is 9. The loop and the formula agree for every `n` up to 100,000.

### Example 1 · Palindromic numbers

A number is a **palindromic number** if it reads the same from both ends, like 4,554 or 121. To test it with digits, reverse it and compare: `reverseNumber(n) == n`.

How many palindromic numbers are there up to 100,000? Count by length. One digit: 9 (1 to 9). Two digits: 9 (11, 22, …, 99). Three digits: the first digit has 9 choices and the middle digit 10, so 90. Four digits: 90. Five digits: first, second and middle digits are free, so 9 · 10 · 10 = 900. Six digits start at 100,000, which is not a palindrome. The total is `9 + 9 + 90 + 90 + 900 = 1098`. The demo program counts the same number by testing every `n`.

The reversal loop has a quiet trap: numbers ending in 0. The number 120 reverses to 21, which is not 120, so 120 is correctly rejected. And 0 never appears in the count because the loop starts at 1.

If the statement gives the number as a string of up to 10⁵ characters, compare it with its reverse as a string instead. A number that long does not fit in any integer type.

### Example 2 · Casting out nines

A shopkeeper adds a long column of figures and wants a fast check. The classic method: compute each figure's digit sum modulo 9, add these, and compare with the digit sum modulo 9 of the total. If they differ, there is a mistake.

For example, 38 + 99 = 137. Digit sums modulo 9: 38 gives 11, which is 2. And 99 gives 0. The sum is 2. For 137: 1 + 3 + 7 = 11, which is 2. They match.

This works because addition, subtraction and multiplication all respect remainders. The check can miss some errors, such as swapped digits, since swapping digits leaves the digit sum unchanged. It can never wrongly report an error in a correct sum.

The digital root follows from the same fact. If `n` is divisible by 9 and positive, its digital root is 9. Otherwise it is `n mod 9`. The formula `1 + (n − 1) mod 9` covers both. The trace shows 38 gives root 2 and 99 gives 9.

The rule for 3 is the same, because 3 divides 9: a number is divisible by 3 exactly when its digit sum is. The rule for 11 uses the **alternating** digit sum, because 10 leaves remainder −1 when divided by 11.

### Example 3 · The smallest number with a given digit sum

What is the smallest 3-digit number whose digits add up to 20? The answer should have as small a first digit as possible, then a small second digit. To make early digits small, push the weight to the end: give the last digit as much as possible (9), then the next one, and put what remains at the front.

For length 3 and sum 20: the last digit is 9 (11 left), the middle digit is 9 (2 left), and the first digit is 2. The answer is 299.

There is one catch: the first digit must not be 0 for a number longer than one digit. So the loop keeps 1 in reserve for the front. The code:

{{code: NT-01/digits.cpp region=smallest-with-sum}}

The trace lists several cases. Length 4 with sum 1 gives 1000. Length 2 with sum 19 is impossible, since two digits give at most 18. Length 3 with sum 0 is impossible, because a number with three digits starts with a nonzero digit. The program checks the greedy answer against a search over every number up to five digits.

Why does greedy work? Fix the length. Among all numbers with the same length, a smaller first digit gives a smaller number, whatever follows. So we want the smallest possible first digit. The first digit is `s` minus what the other digits can hold, at most 9 each. So giving the other digits as much as possible makes the first digit as small as possible. Repeating that for the second digit gives the full rule.

> [!why]
> **Why the digit sum keeps the remainder modulo 9.** Write `n = d₀ + 10·d₁ + 100·d₂ + …`. Each power of 10 equals `1 + 9·(something)`: `10 = 1 + 9`, `100 = 1 + 99 = 1 + 9·11`, and so on. So `n = (d₀ + d₁ + d₂ + …) + 9·(a whole number)`. The first bracket is the digit sum. The second part is a multiple of 9. So `n` and its digit sum differ by a multiple of 9, and they have the same remainder modulo 9. The coins-and-notes picture says the same thing: each exchange moves 9 pieces.

### Example 4 · A base below zero

Can the place values be 1, −2, 4, −8, 16, …? Yes, and then no minus sign is needed any more. With the digits 0 and 1, every whole number has exactly one form in **base −2**. For example, `6 = 16 − 8 − 2`, so 6 is written `11010`. And `−3 = −8 + 4 + 1` is `1101`.

The method is the same as before: take the remainder, divide, repeat. Only one thing needs care. The remainder must be 0 or 1, never −1. C++ gives `−3 % −2 = −1`. So lift the remainder by 2 and raise the quotient by 1. By hand for −3:

| n | digit | why | next n |
|---:|---:|---|---:|
| −3 | 1 | −3 = (−2)·2 + 1 | 2 |
| 2 | 0 | 2 = (−2)·(−1) + 0 | −1 |
| −1 | 1 | −1 = (−2)·1 + 1 | 1 |
| 1 | 1 | 1 = (−2)·0 + 1 | 0 |

Read from the bottom up: `1101`. The loop must run while `n != 0`, since `n` changes its sign on the way.

{{code: NT-01/snippets.cpp region=negative-base}}

**Why is there only one form?** The last digit must have the same parity as `n`, so it is forced. After that, the smaller number `(n − digit) / (−2)` has the same question again. No step leaves a choice.

A close relative is **balanced ternary**: place values 1, 3, 9, 27, … and digits −1, 0, 1. The form says how to weigh with one weight of each kind. A digit 1 puts the weight on the free pan, a digit −1 puts it next to the goods. For 5 grams: `5 = 9 − 3 − 1`. The weights 1, 3, 9 and 27 are enough for every whole number up to 40.

{{code: NT-01/snippets.cpp region=balanced-ternary}}

The checks in the program turn every number from −3000 to 3000 into both forms and back. The first form is described in [[book:ARN:70|Arndt, PDF pages 70–72]].

### What it costs

| Task | Time | Memory |
|---|---|---|
| digits of one number | `log₁₀ n` | a list of up to 19 digits |
| digit sum or count of one number | `log₁₀ n` | a few variables |
| digit sums of every number up to `N` | `N · log₁₀ N` | none beyond a counter |
| comparing a number with its reverse | `log₁₀ n` | none |
| smallest number with a given digit sum | `length` | the answer string |

A `long long` holds up to 9,223,372,036,854,775,807, which has 19 digits. Numbers up to `10¹⁸` fit, and `10¹⁸` itself has 19 digits, as the trace shows. A loop over every `n` up to `10⁷` that works out a digit sum each time does about `10⁷ · 8` steps, which is fast. A loop up to `10¹⁰` would not be.

### Where the picture breaks

- **A drawer holds nine at most.** A real till can hold any number of coins in a drawer. A digit is always 0 to 9.
- **Only tens.** The till is built for base 10. Other bases need other notes, so replace 10 by `b` in the loop.
- **Negative amounts.** A till does not hold negative money. For negative `n`, take the absolute value first, and remember that `-n` overflows for the smallest `long long`.
- **Leading zeros.** The till has no record of zero drawers on the left. A phone number like `0045` has four digits as text, but the number 45 has two. Read such values as strings.
- **Order of digits.** The loop yields the last digit first. Reverse the list when the problem needs most-significant-first.

### Common mistakes

> [!watch]
> **Using a plain** `while (n > 0)` **loop to list the digits of 0.** Symptom: an empty list and a wrong count for the number 0. Cause: the loop body never runs. Fix: use a `do-while`, or handle 0 separately.

> [!watch]
> **Reading an identifier or phone number as an integer.** Symptom: leading zeros disappear. Cause: the number type does not store them. Fix: read it as a `string` and work with characters.

> [!watch]
> **Forgetting** `- '0'` **when summing digit characters.** Symptom: sums that are far too large. Cause: the character `'7'` has code 55, not 7. Fix: subtract `'0'`.

> [!watch]
> **Rebuilding a number from more than 18 digits in** `long long`. Symptom: a wrong, possibly negative number. Cause: overflow while multiplying by 10. Fix: keep it as a string, or use `__int128` or an unsigned type ([[LNG-04.03]]).

> [!watch]
> **Taking digits of a negative number with** `%`. Symptom: negative digits. Cause: `-123 % 10` is `-3`. Fix: use the absolute value.

> [!watch]
> **Reporting** `n % 9` **as the digital root.** Symptom: 0 where the answer should be 9, for numbers such as 9, 18 and 27. Cause: multiples of 9 leave remainder 0, but their digital root is 9. Fix: use `1 + (n - 1) % 9` for `n > 0`, and handle `n = 0` on its own.

> [!watch]
> **Expecting the reverse to keep all digits.** Symptom: reversing 120 gives 21, and reversing again gives 12. Cause: zeros at the end become leading zeros, and a number does not store these. Fix: if the length matters, work with a `string`: `"120"` becomes `"021"`.

**Why build the smallest number from the right?** Make three digits sum to 12. Keeping the first digit at 1 leaves 11. The last digit can hold at most 9, so the middle must be at least 2. The string 129 attains both lower bounds. Writing 039 would lose a digit, and 138 wastes a unit in a more expensive position. For any prefix, check whether the remaining places can still hold the required sum.

### Check yourself

1. **Q1:** What are the digit sum and the reverse of 4,050?

<details class="answer">
<summary>Show answer</summary>

The digit sum is `4 + 0 + 5 + 0 = 9`. The reverse is the digits 0, 5, 0, 4 read as a number, which is 504, because the leading zero is dropped.

</details>

2. **Q2:** Without dividing, is 7,128 divisible by 9? By 3?

<details class="answer">
<summary>Show answer</summary>

The digit sum is `7 + 1 + 2 + 8 = 18`. Since 18 is a multiple of 9, so is 7,128 (it equals 9 · 792). It is also divisible by 3.

</details>

3. **Q3:** What is the digital root of 98,765?

<details class="answer">
<summary>Show answer</summary>

The digit sum is `9 + 8 + 7 + 6 + 5 = 35`, then `3 + 5 = 8`. The formula gives `1 + (98764 mod 9)`. Since 98764 = 9 · 10973 + 7, the result is 8.

</details>

4. **Q4:** What is the smallest 4-digit number with digit sum 10?

<details class="answer">
<summary>Show answer</summary>

Give the last digits as much as possible, keeping 1 for the front. The last digit is 9 (1 left), then the next two are 0 and the first is 1. The answer is 1009.

</details>

5. **Q5:** How many digits can a `long long` value have, and what is the largest value with all digits equal to 9?

<details class="answer">
<summary>Show answer</summary>

Up to 19 digits. The largest `long long` is 9,223,372,036,854,775,807. The number 999,999,999,999,999,999 (eighteen 9s) fits easily, but nineteen 9s is larger than the limit.

</details>

6. **Q6:** How many digits do you write for all numbers from 1 to 100?

<details class="answer">
<summary>Answer</summary>

192: nine numbers with one digit, ninety with two, and the 100 with three. `9 + 180 + 3`.

</details>

7. **Q7:** Write 7 in base −2.

<details class="answer">
<summary>Show answer</summary>

`11011`: 16 − 8 − 2 + 1 = 7. Step by step: 7 gives digit 1 and leaves `(7 − 1)/(−2) = −3`. The digits of −3 are `1101`, and the 1 goes behind them.

</details>

### Variants and extensions

- **Other bases.** The same loop with `b` gives binary, octal or hexadecimal digits. Counting the one-bits of a number is the digit sum in base 2.
- **Alternating sum.** Subtracting every second digit tests divisibility by 11.
- **Sum of digit sums.** Adding the digit sums of all numbers from 1 to `N` is a counting problem over places, and it leads to a method called digit DP.
- **Numbers as text.** For a number of thousands of digits, work with strings and do arithmetic digit by digit, carrying like on paper.
- **Counting by length.** There are `9 · 10^(d−1)` numbers with exactly `d` digits.
- **Digit-wise operations.** Comparing digits position by position handles questions such as "how many digits differ between two numbers".

### What to practise next

- **Drill 1:** by hand, write 6,075 as its digit list from the right, its digit sum, and its reverse. Then predict the digital root.
- **Drill 2:** write `reverseNumber` and test that `reverseNumber(reverseNumber(n))` equals `n` exactly when `n` does not end in 0, using 1,000 random `n` ([[CON-03.07]]).
- **Drill 3:** write `smallestWithSum` and test it against a plain search for every length up to 5 and every sum up to 46.

### Quick recap

- Digits come off the right end with `n % 10`, and `n /= 10` removes them.
- Use a `do-while` loop so that 0 has one digit, and use strings for values with leading zeros or more than 18 digits.
- A `long long` holds up to 19 digits, and 10¹⁸ has 19 digits.
- A number and its digit sum leave the same remainder modulo 9. The same holds for modulo 3.
- The digital root of `n > 0` is `1 + (n − 1) mod 9`.
- In base −2 the loop is the same, but the remainder must be lifted into 0 … 1, and the loop runs while `n != 0`.
- To build the smallest number with a given digit sum, fill from the right with 9s and keep 1 for the front digit.
