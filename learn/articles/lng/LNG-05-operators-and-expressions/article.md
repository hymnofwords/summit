## The 60-second version

**Check three things in an expression.** Which operations belong together? Do the intermediate results fit? Does the answer depend on which value the program reads first?

- `+ - * / %` are the five benches. Fit the formula to the story, and test it on the smallest case: one page, one post, a path of width 0 ([[LNG-05.01]]).
- `a % k` is the place inside a circle of k, from 0 to k − 1. Things counted from 1 need **shift, split, shift back**: `(s - 1) / k + 1` and `(s - 1) % k + 1` ([[LNG-05.02]]).
- `*`, `/`, `%` go before `+`, `-`, and equal ranks go from left to right. Comparisons come after arithmetic, `&&` before `||`, assignments last. When in doubt, add brackets ([[LNG-05.03]]).
- Round up with whole numbers: `(n + k - 1) / k`, or `n / k + (n % k != 0)`. Never `ceil` on whole numbers ([[LNG-05.04]]).
- `x += y` calculates the whole right side first. `x++` gives the old value, `++x` the new one. On a line of their own they are the same ([[LNG-05.05]]).
- "At least" is `>=`, "more than" is `>`. Test the limit itself, one below and one above. `=` stores, `==` compares ([[LNG-05.06]]).
- `&&` needs both, `||` needs one. Write the condition in words first. To turn it around, turn each test around and swap `&&` and `||`. The left side is asked first, so put the guard there ([[LNG-05.07]]).
- Inside one line, C++ often promises no order. Never change a variable and read it again in the same line. For "at the same time" updates, save the old values first ([[LNG-05.08]]).

## Use this when

**You are on Ladder day 12.** Read sections 01 to 05 in that order, then solve tasks 01 and 02 below. The first three sections are the ones you will use every single day. Section 04 is the one that the day's practice problems lean on.

**You are on Ladder day 15.** Read sections 06, 07 and 08, then solve tasks 03 and 04. The day asks you to write each condition on paper before coding it, and section 07 shows how.

**The answer is off by one.** Is it a count from a to b ([[LNG-05.01]]), a place counted from 1 ([[LNG-05.02]]), a division that should round up ([[LNG-05.04]]), or a limit on the wrong side ([[LNG-05.06]])?

**The formula is right on paper and wrong in the program.** Look for a missing bracket: [[LNG-05.03]].

**The program crashes on one test.** Is there a division or `%` by a value that can be 0? Guard it with `&&` on the left: [[LNG-05.07]].

**A condition is never true, or always true.** `&&` where `||` was meant, `x == 1 || 2`, or `0 < x < 10`: [[LNG-05.07]] and [[LNG-05.06]].

**Two values that change together come out wrong.** One line already used the new value of the other: [[LNG-05.08]].

**The output changes between computers.** A line changes and reads the same variable, or calls two functions with side effects: [[LNG-05.08]].

**Not this article:**
- Which type a value needs, and overflow: the article on types (LNG-04, [[LNG-04.02]] and [[LNG-04.03]]).
- Negative remainders and when to add the modulus: [[LNG-04.04]].
- `if`, `else` and turning a statement into cases: the article on conditions (LNG-06).
- The bit operators `&`, `|`, `^`, `<<`, `>>`: the article on binary numbers (BITS-01).
- Answers modulo 10^9 + 7: the article on modular arithmetic (NT-03).

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **Can I say the answer in words?** "The number of buses, rounded up." "Free if a child or a senior." Then translate word by word with the tables in [[LNG-05.01]] and [[LNG-05.06]].
2. **Does my formula give the right answer for the smallest case?** One item, zero items, a width of 0, the last seat of a row ([[LNG-05.01]], [[LNG-05.02]]).
3. **Do labels start at one?** For positive label x and cycle length n, use `(x - 1) % n + 1`. Label n stays n and the next wraps to 1 ([[LNG-05.02]]).
4. **Does the leftover still need a whole unit?** Then round up ([[LNG-05.04]]).
5. **Where are the invisible brackets?** Put them in by hand, one rank at a time ([[LNG-05.03]]).
6. **Which side of each limit does the equal case belong to?** Test the limit and its two neighbours ([[LNG-05.06]]).
7. **Can any divisor be 0? Is the test that protects it on the left?** ([[LNG-05.07]])
8. **Does any line change a value that it, or the next line, still needs from before?** ([[LNG-05.05]], [[LNG-05.08]])
9. **What is the largest value in the middle of each formula?** Products first, then sums like n + k − 1 ([[LNG-04.02]]).

## Cheat card

**The ranks, from first to last.**

| Rank | Operators | Direction |
|---|---|---|
| 1 | `( )` | inside first |
| 2 | `-x`, `!x`, `++x`, `--x` | stick to their value |
| 3 | `*`, `/`, `%` | left to right |
| 4 | `+`, `-` | left to right |
| 5 | `<`, `<=`, `>`, `>=`, then `==`, `!=` | left to right |
| 6 | `&&`, then `\|\|` | left to right, with short-circuit |
| 7 | `=`, `+=`, `-=`, `*=`, `/=`, `%=`, `? :` | right to left |

Bit operators and `<<` have ranks of their own: always add brackets around them.

**Write it like this.**

| You want | You write |
|---|---|
| Numbers from a to b, both included | `b - a + 1` |
| Sum from a to b | `(a + b) * (b - a + 1) / 2` |
| Row and place of seat s, k per row | `(s - 1) / k + 1`, `(s - 1) % k + 1` |
| Hours, minutes, seconds | `t / 3600`, `t / 60 % 60`, `t % 60` |
| Last digit, digit before it | `x % 10`, `x / 10 % 10` |
| k steps on a ring of n, from place p (counted from 1) | `((p - 1 + k) % n + n) % n + 1` |
| n / k rounded up (n ≥ 0) | `(n + k - 1) / k` |
| Next multiple of k at or after t | `(t + k - 1) / k * k` |
| Multiples of k from l to r | `r / k - (l - 1) / k` |
| Sign of x | `(x > 0) - (x < 0)` |
| Count the true ones | `count += (h >= limit);` |
| Inside [lo, hi] | `lo <= x && x <= hi` |
| Outside [lo, hi] | `x < lo \|\| x > hi` |
| Two intervals [a, b) and [c, d) overlap | `a < d && c < b` |
| Leap year | `(y % 4 == 0 && y % 100 != 0) \|\| y % 400 == 0` |
| A safe division in a condition | `k != 0 && n / k > 2` |
| Update a and b from the old values | save both parts first, then change |

**Snippets:** this article has no snippet for the library. The patterns above are short enough to type.

**The three most common bugs.** `b - a` for "from a to b". `a + b / 2` for an average. `if (x = 0)` for a test.

### Practice assignment · Four problems

Every task is a short program. What counts is that each formula and each condition is exactly right at its edges. Tasks 01 and 02 use sections 01 to 05 (day 12). Tasks 03 and 04 use sections 06 to 08 (day 15). Plan about an hour and a half for all four.

**Before you code, write it on paper:** the formula or the condition in words, then in signs, then the smallest input and its answer. Type only after that.

**Run your code.** Open `learn/work/LNG-05/Practice`, write your solution in the matching file and run `node check.mjs 01` from that folder.

#### 01 · The flat number

A housing block has several entrances. Behind every entrance there are the same number of floors, with the same number of flats on each floor. The flats are numbered 1, 2, 3, … : first all flats behind entrance 1, floor by floor from the bottom, then all flats behind entrance 2, and so on. On each floor the flats are numbered from left to right. For each flat number, print the entrance, the floor and the place on the floor, all counted from 1. If the number is too large for the block, print `NO SUCH FLAT`.

**Input** — The first line has the number of entrances, floors and flats per floor (1 to 10^6 each), and q (1 ≤ q ≤ 10^5). Each of the next q lines has one flat number x (1 ≤ x ≤ 2·10^18).

**Output** — For each flat number one line: three numbers, or `NO SUCH FLAT`.

**Sample input**

```input
2 5 4 6
1
20
21
23
40
41
```

**Sample output**

```output
1 1 1
1 5 4
2 1 1
2 1 3
2 5 4
NO SUCH FLAT
```

Each entrance has 5 · 4 = 20 flats. Flat 20 is the last flat on the top floor of entrance 1, and flat 21 is the first one of entrance 2. The block has 40 flats, so 41 doesn't exist.

<details class="spoiler">
<summary>Hint for 01</summary>

Shift first: flat x has x − 1 flats before it. How many whole entrances are in front of it? How many whole floors in front of it, counting from the bottom of the block? And which of those floors belong to its own entrance?

</details>

<details class="spoiler">
<summary>Check 01 against 3 more cases</summary>

With `before = x - 1`: entrance `before / (floors * perFloor) + 1`, floor `before / perFloor % floors + 1`, place `before % perFloor + 1`. The total number of flats is at most 10^18, so compare x with it in `long long`.

**Test 1**

```input
1 1 1 2
1
2
```

```output
1 1 1
NO SUCH FLAT
```

The smallest block: one flat.

**Test 2**

```input
3 10 6 3
60
61
180
```

```output
1 10 6
2 1 1
3 10 6
```

Flat 60 is the last flat of entrance 1. If you got `2 1 0`, the shift is missing.

**Test 3**

```input
1000000 1000000 1000000 3
1000000000000000000
999999999999999999
500000000000000000
```

```output
1000000 1000000 1000000
1000000 1000000 999999
500000 1000000 1000000
```

The largest block. A place of 0 in the last line means the shift is missing. A wrong or negative number means that a product was calculated as `int`.

</details>

<details>
<summary>02 · Boxes and trucks</summary>

A warehouse packs n items into boxes that hold a items each. The boxes are loaded onto trucks that carry b boxes each. A box or a truck that is only partly full still has to be used. Print how many boxes and how many trucks are needed, and how many places for items stay empty in the boxes.

**Input** — One line with n (0 ≤ n ≤ 10^18), a (1 ≤ a ≤ 10^18) and b (1 ≤ b ≤ 10^18).

**Output** — Three numbers on one line: boxes, trucks, empty places.

**Sample input**

```input
100 12 4
```

**Sample output**

```output
9 3 8
```

8 boxes hold 96 items, so the last 4 items need a ninth box with 8 empty places. 9 boxes need 3 trucks of 4.

<details class="spoiler">
<summary>Hint for 02</summary>

Round up twice: items into boxes, then boxes into trucks. A truck carries a · b items. Why is it dangerous to round up n / (a · b) directly?

</details>

<details class="spoiler">
<summary>Check 02 against 6 more cases</summary>

`boxes = n / a + (n % a != 0)`, then the same with boxes and b. The empty places are `boxes * a - n`, at most a − 1, so the product is at most 2·10^18.

**Test 1**

```input
0 7 3
```

```output
0 0 0
```

No items: no boxes and no trucks.

**Test 2**

```input
96 12 8
```

```output
8 1 0
```

Everything fits exactly. If you see 9 boxes, you added a instead of a − 1.

**Test 3**

```input
1000000000000000000 10000000000 10000000000
```

```output
100000000 1 0
```

a · b would be 10^20, far past `long long`. Rounding up twice never forms that product.

**Test 4**

```input
1000000000000000000 1 1000000000000000000
```

```output
1000000000000000000 1 0
```

n + a − 1 is fine here. With a = 10^18 and n = 10^18 it would still be 2·10^18, which fits.

**Test 5**

```input
1000000000000000000 4294967296 4294967296
```

```output
232830644 1 1486618624
```

Here a · b is exactly 2^64. Computing it in a signed 64-bit `long long` has undefined behaviour. If the product appears to be zero, dividing by it introduces a second error. Widen an operand before multiplying.

**Test 6**

```input
100000000000000001 10 1000
```

```output
10000000000000001 10000000000001 9
```

10^17 + 1 has more digits than a `double` keeps. `ceil(1.0 * n / a)` gives one box too few.

</details>

</details>

<details>
<summary>03 · The discount</summary>

A shop gives 10 percent off, rounded down to whole cents, to every customer who is a student or older than 65, if their total is at least 20.00 euros. Everybody else pays the full total. For each customer print the price to pay in cents.

**Input** — The first line has t (1 ≤ t ≤ 10^5). Each of the next t lines has the age (1 to 120), a 1 for a student or a 0 otherwise, and the total in cents (0 to 10^9).

**Output** — For each customer the price in cents.

**Sample input**

```input
4
30 1 2500
65 0 5000
66 0 1999
70 1 2000
```

**Sample output**

```output
2250
5000
1999
1800
```

The second customer is exactly 65, not older, and pays the full price. The third is old enough, and 1999 cents is less than 20.00 euros.

<details class="spoiler">
<summary>Hint for 03</summary>

Write the rule in words with brackets: (student or older than 65) and (at least 2000). Which limit includes its number, and which doesn't?

</details>

<details class="spoiler">
<summary>Check 03 against 3 more cases</summary>

`(student == 1 || age > 65) && total >= 2000`, then `total - total / 10`. Without the brackets, `student == 1 || age > 65 && total >= 2000` gives a discount to every student, also for a total of 15.00 euros.

**Test 1**

```input
3
64 0 9999
65 1 2009
120 0 1000000000
```

```output
9999
1809
900000000
```

A student aged 65 with 20.09 euros: the discount is 200 cents, rounded down from 200.9.

**Test 2**

```input
2
20 0 2000
66 1 2505
```

```output
2000
2255
```

A young customer with exactly 20.00 euros pays in full. A student over 65 gets the discount once, not twice.

**Test 3**

```input
2
19 1 1500
80 0 1500
```

```output
1500
1500
```

Neither total reaches 20.00 euros. The student pays 1500 too. 1350 means the brackets are missing.

</details>

</details>

<details>
<summary>04 · Two towns</summary>

Two towns have a and b inhabitants. At the end of every year, at the same moment, p percent of the people of the first town (rounded down) move to the second, and q percent of the people of the second town (rounded down) move to the first. Print both populations after y years. Then print the first year k, from 0 to y, after which the first town has at least as many inhabitants as the second. Year 0 means the start, before anybody moves. If there is no such year, print `NEVER`.

**Input** — One line with a and b (0 to 10^9 each), p and q (0 to 100 each) and y (0 to 1000).

**Output** — Two lines: the two populations after y years, and then k or `NEVER`.

**Sample input**

```input
100 300 10 20 3
```

**Sample output**

```output
210 190
3
```

Year 1: 10 people leave the first town and 60 arrive, so 150 and 250. Year 2: 15 leave and 50 arrive, so 185 and 215. Year 3: 18 leave and 43 arrive, so 210 and 190. Now the first town is larger.

<details class="spoiler">
<summary>Hint for 04</summary>

Both moves are calculated from the populations at the start of the year. Save both before you change either. How large can a · p get?

</details>

<details class="spoiler">
<summary>Check 04 against 4 more cases</summary>

`fromA = a * p / 100` and `fromB = b * q / 100` first, then `a += fromB - fromA` and `b += fromA - fromB`. The total never changes, and that is a quick check. a · p can be 10^11, and one town can reach 2·10^9: use `long long`.

**Test 1**

```input
500 200 50 0 4
```

```output
32 668
0
```

The first town is larger at the start: the answer is year 0.

**Test 2**

```input
0 1000000000 0 100 1
```

```output
1000000000 0
1
```

Everybody from the second town moves in one year, and the first town catches up in year 1.

**Test 3**

```input
1000000000 1000000000 100 100 7
```

```output
1000000000 1000000000
0
```

Both towns swap everybody every year, and they stay equal. Equal counts as "at least as many".

**Test 4**

```input
1 5 0 0 1000
```

```output
1 5
NEVER
```

Nobody ever moves.

</details>

</details>

### Where to return if you get stuck

- **01** wrong at the last flat of a floor or an entrance: the shift in [[LNG-05.02]].
- **02** one box or truck too many or too few: [[LNG-05.04]]. A strange number for huge values: the product a · b, [[LNG-04.03]].
- **03** the wrong customers get the discount: the brackets in [[LNG-05.07]], and the limits in [[LNG-05.06]].
- **04** the total of the two towns changes: the old values in [[LNG-05.08]].

Passing the four tasks means you can turn a story into a formula, put every edge on the right side, and update several values at once without losing one. The practice problems in the sidebar test the same skills on judge problems.
