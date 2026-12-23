---
id: LNG-05.01
title: "Calculating with operators"
level: L1
hard: false
prereqs: ["CON-01", "LNG-04.02"]
cues: ["plus minus times divide in C++", "operator and operand", "how many numbers from a to b", "count from a to b inclusive", "b - a + 1", "sum from a to b", "turn a word problem into a formula", "statement has no effect", "min max abs", "area of a frame", "off by one"]
---

> [!story] The chapter for tomorrow
> "Read the pages 14 to 29 for tomorrow." You need three minutes for a page. So 29 − 14 = 15 pages, 45 minutes, and you go to bed. The next morning one page is missing. Which one did you forget to count?

The calculation was right, and it answered another question. 29 − 14 is the number of steps from page 14 to page 29. Page 14 itself isn't a step. You have to read it too, so there are 16 pages.

Beginners rarely fail because they can't calculate. They fail because the formula doesn't fit the story. C++ gives you a handful of signs. This section shows what they do, and how to choose the right ones.

### The picture

> [!picture] Workbenches in a factory
> Every sign is a workbench. Two parts are put on it, and one part comes out. This part can go to the next bench. At the end of the chain there is one finished piece.
>
> | The factory | The program |
> |---|---|
> | A workbench | An **operator**: `+`, `-`, `*`, `/` or `%` |
> | The two parts on the bench | Its **operands** |
> | The part that comes out | The value |
> | A whole chain of benches | An **expression**, such as `12 * 9 - 8 * 5` |
> | Putting the finished piece into a box | An assignment, `area = …` |
> | A finished piece that nobody takes away | `a + b;` alone on a line: calculated and forgotten |

### The five benches

{{code: LNG-05/basics.cpp region=basics}}

{{trace: LNG-05/basics.run.md}}

| Sign | Gives | Watch out |
|---|---|---|
| `a + b` | The sum | Can become too large for the type ([[LNG-04.03]]) |
| `a - b` | The difference | Negative if b is larger |
| `a * b` | The product | Too large very quickly |
| `a / b` | The quotient, without the fraction for whole numbers | b must not be 0 |
| `a % b` | What is left over after the division | Only for whole numbers, and b must not be 0 |

A minus in front of one number turns its sign around: `-a + b` is −17 + 5 = −12. There is also a plus for one number. It changes nothing.

The last line of the program is a rule that always holds for whole numbers: **(a / b) · b + a % b gives a again.** 17 is three full fives and 2 more. The quotient and the remainder are the two halves of the same division. The next section is about the second half.

If both numbers are whole, the fraction is cut off. If one of them is a decimal, the result is a decimal: `17 / 5.0` is 3.4. [[LNG-04.04]] has the details. In general, a bench first converts both parts to the wider of their two types, and works after that.

There is no sign for a power. `a ^ 2` compiles, and it is something else entirely, an operation on single bits: `5 ^ 2` gives 7. Write `a * a`.

### Mixing whole numbers and decimals

A bench looks at its own two parts, and nothing else. Here is a short run with `double d = 2.5;` and `int i = 7;`. The results come from the demo file of this article:

| Line | What the bench sees | Result |
|---|---|---|
| `d = d + i;` | a decimal and a whole number, so it adds decimals | d is 9.5 |
| `i = d * i;` | 9.5 · 7 is 66.5, a decimal | i is 66: the box for whole numbers cuts the .5 off |
| `7 / 2 * 2.0` | first `7 / 2`: two whole numbers, so 3 | 6 |
| `7 * 2.0 / 2` | first `7 * 2.0`: a decimal, 14.0 | 7 |

The last two expressions use the same numbers and operators. Multiplication and division have equal precedence and group from the left. So `7 / 2 * 2.0` means `(7 / 2) * 2.0`. The integer division gives 3 before multiplication produces 6.0. With `7 * 2.0 / 2`, the first product is already floating-point and the result is 7.0. Grouping determines which operands belong to each operation. The order in which expressions are evaluated is a separate question ([[LNG-05.08]]). Converting a representable fractional result to `int` discards its fractional part [[book:TOUR:ch01.xhtml|§1.4.1]].

The rule to keep: **the first bench that sees a decimal works with decimals, and every bench before it doesn't.** If you want decimals, put the decimal into the first bench.

### A value that nobody uses

> [!pause] How many cookies?
> `int cookies = 12;` and then, on its own line, `cookies + 3;`. What is in the box afterwards?

Still 12. The bench worked, the 15 came out, and nobody took it. An operator like `+` never changes its operands. Only an assignment changes a box. The compiler has noticed it:

{{trace: LNG-05/useless.diag.md}}

"Statement has no effect" always means that you forgot something. Either `cookies = cookies + 3;`, or a `cout` in front.

### Example 1 · The chapter

**The task.** A chapter runs from page a to page b, both included (1 ≤ a ≤ b ≤ 10^9). Print the number of pages, and the sum of all page numbers.

```input
14 29
```

```output
16 344
```

**How many?** Don't guess between b − a and b − a + 1. Test the smallest case. A chapter from page 5 to page 5 has one page. 5 − 5 is 0, so the formula needs the + 1.

Another way to see it: b is the number of pages from 1 to b. Take away the pages before the chapter, and there are a − 1 of them. b − (a − 1) is b − a + 1.

**The sum.** Adding 10^9 numbers one after the other takes about a second. A formula is quicker. Put the first page and the last page together: 14 + 29 = 43. The second and the second last: 15 + 28 = 43. Each pair gives the same sum. With 16 pages there are 8 pairs, so the total is 8 · 43 = 344.

{{code: LNG-05/chapter.teach.cpp region=chapter}}

> [!why] Why the division by 2 never cuts anything off
> (first + last) · pages is always even. If the number of pages is even, that factor is even. If it is odd, then last − first is even. So first and last are both even or both odd, and their sum is even. One of the two factors is always divisible by 2.

So multiply first and divide last. If you wrote `pages / 2 * (first + last)`, an odd number of pages would lose half a pair.

**The sizes.** first + last is at most 2·10^9. This is close to the end of `int`. The product is at most 2·10^18, and that fits into a `long long`.

Here is a second way. The sum from 1 to b, minus the sum from 1 to a − 1:

{{code: LNG-05/chapter.contest.cpp region=chapter}}

"Everything up to the end, minus everything before the start" is a pattern that you will meet again and again. Later it gets its own name, prefix sums.

### Example 2 · The garden path

**The task.** A flower bed is w metres wide and h metres high. Around it runs a path that is d metres wide everywhere, also at the corners. How many square metres of path are there? (1 ≤ w, h ≤ 10^9, 0 ≤ d ≤ 5·10^8)

```input
8 5 2
```

```output
68
```

You could cut the path into pieces and add them. Then you have to think about the corners. It is easier to look at the whole: **large rectangle minus small rectangle.**

How wide is the large one? The path lies on the left and on the right, so d is added twice: w + 2d.

> [!pause] Put in the numbers
> Calculate the large rectangle for the sample, then the answer. Which mistake gives 30?

![Two benches multiply: 12 times 9 is 108 for the garden with the path, and 8 times 5 is 40 for the bed. The last bench subtracts and gives 68.](img/benches.svg)

12 · 9 = 108, minus 40 is 68. If you add d only once, you get 10 · 7 − 40 = 30.

{{code: LNG-05/path.teach.cpp region=path}}

Every step has its own line and its own name. The computer doesn't need `outer` and `bed`. You need them, when the answer is wrong and you look for the mistake.

You can do it the other way as a check. Two long strips with the corners, and two short ones without them: 2 · d · (w + 2d) + 2 · d · h. For the sample that is 2 · 2 · 12 + 2 · 2 · 5 = 48 + 20 = 68. **Two different formulas with the same result are worth more than one formula checked twice.**

Try the smallest case as well. With d = 0 there is no path, and the formula gives (w + 0) · (h + 0) − w · h = 0. With a bed of 1 by 1 and a path of 1, the large square is 3 by 3, so the path is 9 − 1 = 8 square metres: the eight squares around the middle one. Both checks pass, and you can count the second one on squared paper.

**The sizes.** The largest garden measures 2·10^9 by 2·10^9, which is 4·10^18. It fits into a `long long`, but there isn't much room left.

### What it costs

A single `+` or `*` on whole numbers takes about a nanosecond, a billionth of a second. In a contest you never count single operators. You count how often a line runs. In Example 1, the loop that adds the page numbers one by one runs b − a + 1 times. For the largest chapter that is 10^9 times. On this machine such a loop took about 1.3 seconds in a build without optimisation (1.27 and 1.36 seconds in two runs). That is too slow for a limit of one second. The pair formula does three operations, whatever the chapter. That is the first time you see a pattern that comes back in every later level: **a formula can replace a loop.** CPX-01 later teaches how to count the steps of a whole program.

### From words to signs

The words in a statement tell you which bench you need:

| The text says | You write |
|---|---|
| In total, together, sum | `+` |
| How many more, how much is left, the distance | `-`, for a distance with `abs` |
| Each of the n … has k … | `*` |
| Split equally, how many groups | `/` |
| What is left over, every k-th, in a circle | `%` |
| From a to b, both included | `b - a + 1` |
| Between a and b, without both | `b - a - 1` |
| How many gaps between n posts | `n - 1` |
| A border of width d on both sides | `+ 2 * d` |

Try every formula with the smallest possible numbers before you type it. One page, one post, a path of width 0. If the smallest case is wrong, the formula is wrong.

### Operations with a name

For some things there is no sign, and C++ has ready-made functions:

{{code: LNG-05/named.cpp region=named}}

{{trace: LNG-05/named.run.md}}

- `min` and `max` give the smaller and the larger of two values. Both must have the same type, so `max(x, 0LL)` for a `long long` x.
- With braces they take more than two values.
- `abs(a - b)` is the distance between a and b, whichever is larger.

### Where the picture breaks

- A workbench uses up its parts. An operator only looks at its operands. After `a + b`, both boxes are as full as before.
- In a factory a part that is too large gets stuck, and everybody sees it. A sum that is too large goes through and comes out wrong.
- Factory benches stand in one fixed order. In a formula the order follows from rules, and [[LNG-05.03]] is about them.

### Seven small failures

> [!watch] One page too few
> `b - a` for "from a to b". For 5 to 5 it gives 0. Use `b - a + 1`.

> [!watch] A power with `^`
> `5 ^ 2` looks like "5 squared", but C++ gives 7. The sign compares binary digits: 101 and 010 give 111. There is no error message. Write `5 * 5`, or a loop for higher powers.

> [!watch] Calculated and forgotten
> `total + price;` computes the sum and throws it away. `total` keeps its old value, and the program prints the first number. With warnings on, the compiler says "statement has no effect". Write `total = total + price;`, or `total += price;`.

> [!watch] Half a pair lost
> `pages / 2 * (first + last)` with pages 1 to 3 gives 4 and not 6. Divide last.

> [!watch] The border added only once
> A picture 20 wide gets a frame of 3 on each side. With `w + d` you get 23, but the frame is on the left **and** on the right: `20 + 2 * 3 = 26`. Draw it once, and count what lies on each side.

> [!watch] A multiplication without a sign
> `2(a + b)` is fine on paper. In C++ it doesn't compile. `2d` is worse: it compiles. With `using namespace std;` it means "day 2 of a month", and `cout << 2d` prints 02. Write `2 * d` and `2 * (a + b)`.

> [!watch] A distance with a sign
> `a - b` for a distance is negative if b is larger. Use `abs(a - b)`.

### Check yourself

**1. A shop is open from day 3 to day 17, every day. How many days is that?**

<details class="answer">
<summary>Is day 3 one of them?</summary>

15 days. Both ends count, so it is `17 − 3 + 1`.

</details>

**2. Street lamps stand every 25 metres along a road of 200 metres, also at both ends. How many lamps?**

<details class="answer">
<summary>Are you counting gaps or posts?</summary>

There are 200 / 25 = 8 gaps. Posts are one more: 9 lamps.

</details>

**3. What does** `cout << 17 - 17 / 5 * 5;` **print? Which other sign gives the same?**

<details class="answer">
<summary>How many full fives are taken away?</summary>

17 / 5 is 3, times 5 is 15, and 17 − 15 = 2. That is `17 % 5`.

</details>

**4. The sum of all whole numbers from −3 to 10. Does the pair formula still work?**

<details class="answer">
<summary>Count the numbers, including 0</summary>

Yes. 10 − (−3) + 1 = 14 numbers, and each pair sums to 7. (−3 + 10) · 14 / 2 = 49. You can also see it directly: −3 to 3 cancel out, and 4 + 5 + … + 10 is 49.

</details>

**5. A photo of w by h gets a frame, 3 cm wide on every side. How long is the outer edge of the frame, all the way around?**

<details class="answer">
<summary>How much longer does each side get?</summary>

Each side grows by 6. So 2 · (w + 6 + h + 6), which is 2 · (w + h) + 24.

</details>

**6. Explain why** `b - a` **and** `b - a + 1` **are both right, each for its own question.**

<details class="answer">
<summary>Steps or stones?</summary>

b − a counts the steps from a to b. b − a + 1 counts the numbers themselves, with both ends. There is always one more stone than there are steps between them.

</details>

### Change one thing

In Example 1, the chapter stays the same, but only the **even** page numbers count, the left pages of the book. How many are there from 14 to 29?

Use the pattern "up to the end, minus before the start". From 1 to 29 there are 29 / 2 = 14 even numbers, because whole division cuts the half off. From 1 to 13 there are 13 / 2 = 6. So 14 − 6 = 8. Count them: 14, 16, 18, 20, 22, 24, 26, 28.

The formula `b / 2 - (a - 1) / 2` works for every chapter, and you don't have to think about which end is even. [[LNG-05.04]] does the same for every k-th number.
