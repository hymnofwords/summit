## The 60-second version

**A program reads values in a fixed order and prints exactly what the statement asks for.** `>>` skips blanks, takes what fits the type, and stops. `getline` takes a whole line. Everything else in this article is about knowing when to stop and how to print.

- `cin >> a >> b;` fills boxes in the order of the input. Spaces and line ends make no difference. A word where a number should be makes this read and all later ones fail ([[LNG-03.01]]).
- `cout << a << " " << b << '\n';` prints exactly these pieces. Nothing is added between them. Print a separator **in front of** every item except the first ([[LNG-03.02]]).
- `'\n'` ends a line. `endl` ends it and sends the output away. With a million lines that was 1.95 seconds against 0.07 ([[LNG-03.02]]).
- t test cases: one round per case, fresh variables inside, and every value of the case is read, even if you know the answer already ([[LNG-03.03]]).
- No count given: let the read be the condition, `while (cin >> x)`. Never ask `cin.eof()` before reading ([[LNG-03.04]]).
- Text with spaces, or lines that matter: `getline`. After a `>>`, finish the old line first ([[LNG-03.05]]).
- Two lines at the top of `main` made reading a million numbers 11 times as fast ([[LNG-03.06]]).
- Decimals: `cout << fixed << setprecision(9)` for answers with an allowed error. Whole units with `/` and `%` for exact money ([[LNG-03.07]]).

## Use this when

**You write your first programs on Ladder days 8 and 9.** Read sections 01, 02 and 03 in order and solve task 01 below. Sections 04 to 07 can follow over the next days.

**The output is right on the sample, and only the first test case is right.** Old values or an unread rest: [[LNG-03.03]].

**You don't know how many values come.** The loop of [[LNG-03.04]], or line by line with [[LNG-03.05]] if every line is its own task.

**A text is empty, or it stops after the first word.** [[LNG-03.05]].

**Your program prints 2147483647, or a 0 where a number was.** A read failed. See the small test in [[LNG-03.01]].

**You get Time limit exceeded, and the algorithm is simple enough.** Count the numbers in the input and look for `endl`: [[LNG-03.06]] and [[LNG-03.02]].

**The output uses scientific notation or shows too few digits.** See [[LNG-03.07]].

**A contest wants you to read from a file.** Two lines with `freopen`, in [[LNG-03.04]].

**Not this article:**
- What a checker compares, and how statements describe their input: [[CON-01.02]] and [[CON-01.03]].
- Running with input files and comparing with the expected output: [[LNG-01.06]].
- Why the two fast lines work, and interactive problems: [[LNG-02.02]].
- How large an `int` or a `long long` is: the article on types (LNG-04).
- Loops themselves: [[LNG-07]].

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **Can I say for every number of the sample which variable it lands in?** Use a finger. If not, the reading is the problem ([[LNG-03.01]]).
2. **Is there a count, a stop value, or nothing?** Find the sentence in the statement. It chooses your loop ([[LNG-03.03]], [[LNG-03.04]]).
3. **Does every round read its complete test case?** Also the values you don't need, also after the answer is known ([[LNG-03.03]]).
4. **Are all results created inside the round?** ([[LNG-03.03]])
5. **Do the line borders mean anything?** If yes, read lines. If no, use `>>` and forget about them ([[LNG-03.05]]).
6. **Where does the next field start?** When switching from `>>` to `getline`, discard the rest of the current line only if the next record starts on a new line ([[LNG-03.05]]).
7. **Can a read fail?** Print the values you have read to `cerr`, in the first lines of `solve` ([[LNG-03.01]]).
8. **What do I print for zero items?** An empty input, an empty line, n = 1 ([[LNG-03.04]]).
9. **Is my output the same down to the spaces and lines?** Put it into a file and compare ([[LNG-03.02]]).
10. **Was a fraction lost before it was printed?** Look for a division of two whole numbers ([[LNG-03.07]]).
11. **Are there more than 10^5 numbers or lines?** Fast lines at the top, no `endl` ([[LNG-03.06]]).

## Cheat card

**Read.**

| You want | You write |
|---|---|
| Two numbers | `int a, b; cin >> a >> b;` |
| A word | `string s; cin >> s;` |
| One character, blanks skipped | `char c; cin >> c;` |
| One character, blanks included | `cin.get(c)` |
| A whole line | `getline(cin, s)` |
| A line after a number | `string rest; getline(cin, rest); getline(cin, s);` |
| t test cases | `int t; cin >> t; while (t--) { … }` |
| Until `0 0` | `while (cin >> a >> b && (a != 0 \|\| b != 0))` |
| Until the input ends | `while (cin >> x)` |
| Every line, any number of values | `while (getline(cin, s)) { stringstream in(s); while (in >> x) … }` |
| Cut at commas | `getline(in, part, ',')`, then `stoi(part)` |
| From a file | `if (!freopen("in.txt", "r", stdin)) return 1;` |

**Print.**

| You want | You write |
|---|---|
| A row with spaces between | `if (i > 0) cout << ' '; cout << x;` and one `'\n'` after the loop |
| A blank line between blocks | `if (tc > 1) cout << '\n';` at the start of the round |
| Nine places after the point | `cout << fixed << setprecision(9) << x` |
| 5 cents as 0.05 | `cout << c / 100 << "." << setw(2) << setfill('0') << c % 100` |
| A note for yourself | `cerr << x << '\n'` |

**At the top of main.** `ios::sync_with_stdio(false); cin.tie(nullptr);` and after that no `scanf` or `printf`.

**Stays on:** `fixed`, `setprecision`, `setfill`. **Only for the next thing:** `setw`.

**Measured** (a million numbers or lines): `cin` as it starts 1.19 s, with the fast lines 0.11 s, `scanf` 0.39 s. `endl` 1.95 s, `'\n'` 0.07 s.

**Most common mistakes.** Reads in the wrong order. No space between two answers. Leaving a test case early. `while (!cin.eof())`. `getline` directly after `>>`. `setprecision` without `fixed`. `7 / 2` where 3.5 was meant.

### Practice assignment · Five problems

Every problem has a small calculation and an input that wants something from you. Together they use all seven sections. Plan about an hour and a half.

**Do the sample by hand before you code.** Put a finger on the input and say which variable each value lands in. Then write down one input that could break your program. Only after that, open the extra tests.

**Run your code.** Open `learn/work/LNG-03/Practice`, write your solution in the matching file and run `node check.mjs 01` from that folder. The checker compares spaces, line ends and blank lines. For answers with a decimal point it allows an error of 10^−6.

#### 01 · The bill in euros

A museum sells tickets to adults and children. The prices are in **cents**. Print the total and the change in euros, each with exactly two digits after the point.

**Input** — Three lines: the number of adults and of children (0 to 10^6 each), the price for an adult and for a child in cents (0 to 10^9 each), and the amount paid in cents (at least the total, at most 10^18).

**Output** — Two lines, in the form of the sample.

**Sample input**

```input
2 3
1250 705
5000
```

**Sample output**

```output
Total: 46.15
Change: 3.85
```

The bill is 2500 + 2115 = 4615 cents.

<details class="spoiler">
<summary>Hint for 01</summary>

Two questions decide this problem. Which type can hold the largest total? And what does your program print when the cents are 5 and not 50?

</details>

<details class="spoiler">
<summary>Check 01 against 3 more cases</summary>

Stay with whole numbers: euros are `cents / 100`, and the rest is `cents % 100`, filled up to two digits.

**Test 1**

```input
0 0
500 500
0
```

```output
Total: 0.00
Change: 0.00
```

**Test 2**

```input
1 1
2 3
10
```

```output
Total: 0.05
Change: 0.05
```

If you got `0.5`, the zero in front is missing.

**Test 3**

```input
1000000 1000000
1000000000 999999999
999999999999999999
```

```output
Total: 19999999990000.00
Change: 9980000000009999.99
```

The number of digits is too large for a `double`. If your last digits differ, look for a division by 100.0.

</details>

<details>
<summary>02 · Split times</summary>

A runner's laps are timed one by one. For each runner print the **split times**, which are the total times after each lap, and then the average lap.

**Input** — The first line has t, the number of runners (1 ≤ t ≤ 10^4). Each runner has a line with n, the number of laps, and a line with n lap times in seconds, each from 1 to 10^9. All n together are at most 2·10^5, and each n is at least 1.

**Output** — Two lines per runner. First the n split times, with one space between them. Then the average lap. An absolute or relative error of at most 10^−6 is allowed.

**Sample input**

```input
2
3
70 65 66
1
1000000000
```

**Sample output**

```output
70 135 201
67.000000000
1000000000
1000000000.000000000
```

The first runner needed 70, then 70 + 65 = 135, then 135 + 66 = 201 seconds.

<details class="spoiler">
<summary>Hint for 02</summary>

You can print each split time in the same round in which you read the lap. Nothing has to be stored. What must start at zero again for the next runner?

</details>

<details class="spoiler">
<summary>Check 02 against 3 more cases</summary>

One variable `total`, created inside the round of the runner. The average is `1.0 * total / n`.

**Test 1**

```input
1
2
1 2
```

```output
1 3
1.500000000
```

If you print 1, two whole numbers were divided.

**Test 2**

```input
2
3
1000000000 1000000000 1000000000
3
1 1 2
```

```output
1000000000 2000000000 3000000000
1000000000.000000000
1 2 4
1.333333333
```

3000000000 doesn't fit in an `int`. And if your average looks like `1e+09`, then `fixed` is missing.

**Test 3**

```input
3
1
5
1
5
1
5
```

```output
5
5.000000000
5
5.000000000
5
5.000000000
```

If the second runner shows 10, the total was not set back.

</details>

</details>

<details>
<summary>03 · The parcel desk</summary>

A clerk writes down every parcel of the day: the city it goes to and its weight in kilograms. In the evening you want to know how many there were, how heavy they were together, and where the heaviest one goes.

**Input** — One parcel per line: a city (one word without spaces) and a weight from 0.001 to 10^6 with at most three digits after the point. There are at most 10^5 parcels. Nobody says how many, and there may be none.

**Output** — One line: the number of parcels, the total weight with three digits after the point, and the city of the heaviest parcel. If several are equally heavy, take the first. If there are no parcels, print `none` for the city.

**Sample input**

```input
Oslo 2.5
Lima 10.25
Kyiv 0.125
```

**Sample output**

```output
3 12.875 Lima
```

<details class="spoiler">
<summary>Hint for 03</summary>

One read can bring two values and still be a condition. What do your variables have to contain before the first parcel, so that the program is right when none comes?

</details>

<details class="spoiler">
<summary>Check 03 against 4 more cases</summary>

`while (cin >> city >> kg)`. The city starts as `none`, and it changes only when a parcel is **heavier** than the heaviest so far.

**Test 1** is an empty input. The output is `0 0.000 none`.

**Test 2**

```input
Bern 1.5
Riga 1.5
```

```output
2 3.000 Bern
```

With `>=` in place of `>` you get Riga.

**Test 3**

```input
Rome 1000000
Rome 999999.999
```

```output
2 1999999.999 Rome
```

Without `fixed` this total appears as `2e+06`.

**Test 4** is the sample again, without a line end after the last weight. If one of the two versions counts a parcel too many, look at your loop condition.

</details>

</details>

<details>
<summary>04 · Points for songs</summary>

Listeners rate songs with 1 to 10 points. Each song has two lines: the title, and below it all its ratings. Some songs have no ratings. Then the second line is empty.

**Input** — The first line has n, the number of songs (1 ≤ n ≤ 1,000). Then two lines per song: a title with 1 to 100 characters, which may contain spaces, and a line with 0 to 1,000 ratings.

**Output** — One line per song, in the form of the sample. Always print the word `ratings`, also for one.

**Sample input**

```input
3
Red Moon
4 5 3
Home

One More Cup of Tea
10
```

**Sample output**

```output
Red Moon: 12 points from 3 ratings
Home: 0 points from 0 ratings
One More Cup of Tea: 10 points from 1 ratings
```

<details class="spoiler">
<summary>Hint for 04</summary>

Which of the two tools, `>>` or `getline`, can tell you that a line is empty? Read every line of this problem with that one. Then read the ratings from the line, not from `cin`.

</details>

<details class="spoiler">
<summary>Check 04 against 4 more cases</summary>

Finish the line of n first. In each round take the title with `getline`, take the ratings line with `getline`, and put that line into a `stringstream` that is created in the round.

**Test 1**

```input
1 
Red Moon
5 5
```

```output
Red Moon: 10 points from 2 ratings
```

There is a space behind the 1 in this input. With a single `cin.ignore()` the title becomes empty.

**Test 2**

```input
2
1999
7
7 Rings
1 2 3
```

```output
1999: 7 points from 1 ratings
7 Rings: 6 points from 3 ratings
```

A title may look like a number.

**Test 3**

```input
1
Home

```

```output
Home: 0 points from 0 ratings
```

The last line is empty. The song still gets its answer.

**Test 4** is the sample without the final line end.

</details>

</details>

<details>
<summary>05 · The ferry log</summary>

This one mixes everything. A harbour keeps a log of its ferries. For each ferry there is a line with its name, and then the weights of the vehicles in kilograms. The clerk starts a new line whenever the old one is full, so the weights of one ferry may be spread over several lines. The number 0 ends the list of a ferry. It is the last number on its line.

**Input** — The first line has t, the number of ferries (1 ≤ t ≤ 100). For each ferry: a line with the name (1 to 50 characters, spaces allowed), then 0 to 1,000 weights from 1 to 10^9, separated by spaces or line ends, then a 0.

**Output** — For each ferry two lines: the name, and then the number of vehicles and their total weight. Print a blank line **between** two ferries.

**Sample input**

```input
2
Sea Star
1200 900
3500 0
Old Tom
0
```

**Sample output**

```output
Sea Star
3 5600

Old Tom
0 0
```

<details class="spoiler">
<summary>Hint for 05</summary>

The names need one tool and the weights need the other. Mark every place in the input where you change from weights to a name. How often does that happen, and what is still unread there?

</details>

<details class="spoiler">
<summary>Check 05 against 2 more cases</summary>

Every round begins with an unfinished line: the first one behind t, and all later ones behind a 0. So the extra `getline` belongs **inside** the loop, before the name. The weights are read with `>>` until the 0, which is not counted. The blank line is printed at the start of every round except the first.

**Test 1**

```input
1
Number 7
1000000000 1000000000
1000000000
0
```

```output
Number 7
3 3000000000
```

The total is larger than an `int`. There is one ferry, so there is no blank line.

**Test 2**

```input
3
A
0
B b
5
0
C
1 2 3 4 0
```

```output
A
0 0

B b
1 5

C
4 10
```

If ferry A is right and the second name is empty, the line behind a 0 was not finished.

</details>

</details>

#### Where to return if you get stuck

- **01** · [[LNG-03.07|Printing decimals]], the example with money, and [[LNG-03.01|cout and cin]] for the order of the reads.
- **02** · [[LNG-03.02|Line ends]] for the row, [[LNG-03.03|Reading t test cases]] for the round, [[LNG-03.06|Fast input and output]] for the size.
- **03** · [[LNG-03.04|Reading until the input ends]].
- **04** · [[LNG-03.05|Whole lines]].
- **05** · [[LNG-03.03|Stop values]], [[LNG-03.05|finishing a line]] and [[LNG-03.02|blank lines between blocks]].
