---
id: LNG-20.05
title: "Fast readers"
level: L5
hard: false
prereqs: [LNG-20.04]
cues: ["fast input", "fread", "time limit because of input", "sync_with_stdio", "custom reader", "getchar is slow"]
---

> [!story] Shopping for a year
> You need a carrot. You walk to the shop, buy one, and walk back. Then you need an onion. You walk again. Anybody would say: write a list, and bring a full bag. The way costs time, the single carrot costs nothing.
>
> Reading input works in the same way. Each request to the operating system is a way to the shop. Converting digits into a number is fast. So fetch a large block at once and take the digits from the bag.

### The picture: a full bag

> [!picture] Shop, bag, kitchen
> The bag is emptied in the kitchen, and only when it is empty does one go again.
>
> | When shopping | In the program |
> |---|---|
> | the shop | the operating system with the input |
> | one way with a bag | `fread`: up to 65,536 characters at once |
> | the bag | the array `buf` |
> | taking out one vegetable | `get()`: the next character |
> | "empty?" | `pos == len`: fetch again |
> | the shop is closed | `len == 0`: end of the input |

![A big block is read once and digits are taken from it in memory.](img/reader.svg)

### The idea in plain words

`cin >> x` can do much more than you need: other languages, other number systems, error states, and mixing with `scanf`. All of this is checked for every number. Two lines switch off the most expensive part. If that is still not enough, read blocks with `fread` and build the numbers yourself: `x = x·10 + digit`.

### A tiny example by hand

{{trace: LNG-20/reader.trace.md}}

The sign is remembered and applied at the end.

> [!pause] Predict first
> What does the reader do with the two spaces before the number?
>
> <details class="answer">
> <summary>Answer</summary>
>
> It skips everything that is neither a digit nor a minus sign.
>
> </details>

### The precise version

**The two lines** at the beginning of `main`:

- `ios::sync_with_stdio(false);`: `cin` no longer has to agree with `scanf` and gets a buffer of its own. After this, do not mix the two.
- `cin.tie(nullptr);`: before each reading, `cout` is no longer emptied.

**An own reader:**

{{code: LNG-20/reader.teach.cpp region=solve}}

`get` gives the next character and refills the bag when it is empty. `next` skips, notes the sign, and collects digits. It returns `false` at the end of the input.

### Why it works

**The number.** After reading the digits `d1 d2 … dk`, `x` is the number they form: each new digit moves the old ones by one place (times 10) and is added.

**The border of the block.** A number can be cut in two by the end of the block. This does no harm: `get` refills in the middle of a number, and `next` does not notice anything. Whoever calculates directly in the buffer must treat this case.

**`c - '0'`.** The characters for the digits stand one after another in every character set. So the difference is the value.

**In one breath.** Fetch much at once, and convert cheaply.

**Check on the tiny example.** `4·10 + 7 = 47`, with the sign −47 ✓.

### What it costs

Two million numbers up to 10^9 in absolute value, a file of 22.8 MB:

| Method | time |
|---|:---:|
| `cin` without the two lines | 2.11 s |
| `scanf` | 0.67 s |
| `cin` with the two lines | 0.16 s |
| own reader with `fread` | 0.042 s |

The two lines bring a factor of 13, and they cost nothing. The own reader is four times faster again. (On Windows with this compiler. On Linux judges, the first two are closer together, but the order is usually the same.)

### Example problem E1: number and sum

> **Problem.** Read all numbers until the end of input and print their count and sum.
>
> Limits: the sum fits in 64 bits.
>
> Example: the input `-1` gives `1 -1`.

**From first reading to a plan.** Loop on the reader.

**Testing.** The result was compared with `while (cin >> x)` on random input with varied spacing, including negatives, empty input and an input larger than one buffer.

{{code: LNG-20/reader.contest.cpp region=snippet}}

### When do you need which?

| Input | Method |
|---|---|
| up to about 10^5 numbers | any |
| up to 10^6 or 2·10^6 | `cin` with the two lines |
| more, or a tight limit | own reader |
| interactive problem | `cin` and `endl` or `flush`, no block reading |

Write the two lines into your template. Then you need not think about it again ([[LNG-01]]).

> [!pause] Quick check
> A problem has `n = 2·10^5` numbers and a limit of 1 second. Is `cin` without the two lines a danger?
>
> <details class="answer">
> <summary>Answer</summary>
>
> By the table about 0.2 seconds. Possible, but it is a fifth of the time for nothing.
>
> </details>

### Output

Here the same thought applies: collect, then send.

**`endl` is two commands:** new line **and** empty the buffer. 200,000 lines into a file took 0.345 seconds with `endl`, and 0.012 seconds with `'\n'`: a factor of 29. It is the most frequent cause of a time limit exceeded for no reason.

**A large output:** append everything to a `string` and print it at the end with one command. `to_string` creates a small string each time; `std::to_chars` writes directly into an array.

**An own writer** does the reverse of the reader: `x % 10` gives the last digit, `x / 10` the rest. The digits come out backwards. So fill a small array from behind. Watch out for `x = 0` (one digit!) and negative numbers.

**Example.** 305: `305 % 10 = 5`, `30 % 10 = 0`, `3 % 10 = 3`. From behind: 3 0 5 ✓.

### The writer in detail

Write 305 and −7, separated by a space, into an output array `out`.

1. 305: the digits from behind are 5, 0, 3. In a small array of 20 places, fill the last places: `… 3 0 5`. Copy this part to `out`.
2. A space.
3. −7: note the sign, write `-`, and go on with 7.
4. At the end of the program: one `fwrite` of everything.

If `out` is nearly full, empty it in between. The largest number has 19 digits and a sign. So "fewer than 24 places free" is a safe test.

**Two digits at a time.** Division is the expensive part. With `x % 100` and a table of the 100 pairs "00" to "99", half of the divisions are enough. That is worth it only with millions of numbers.

### A number that is cut in two

The bag holds 8 characters in this example, and the input is `12 3456 78`. The first bag contains `12 3456 ` and the second `78`. Now with a bag of 6: the first contains `12 345`, the second `6 78`. The reader is in the middle of the number, with `x = 345`, when `get` finds the bag empty. It fetches the next one and returns `6`: `x = 3456` ✓. The function `next` has noticed nothing.

A reader that searches for spaces with a pointer directly in the bag would have found the end of the bag there and returned 345, followed by 6. This mistake appears only in inputs larger than one bag, so never in small tests. That is why the tests for this section contain an input larger than one buffer. If you write your own reader, first test it with a bag of 5 characters. Then every second number is cut in two.

### Other kinds of input

**Characters and words.** `get` can do that as well: skip characters up to a space (32) and below, then collect. For a grid, this is much faster than `cin >> char`, which skips spaces and checks its state for every single character. The middle way: read whole lines as a `string`.

**Decimal numbers.** Read the whole part, then the digits after the point, and divide by the power of 10. For prices with two digits, calculate in cents at once, as whole numbers.

**Everything at once.** `fread` into one array as large as the whole input: then there is no refilling, and `get` is only `*p++`. That is a little faster still, but it needs memory for the whole input, 23 MB in the example.

**`getchar_unlocked`** (Linux) is `getchar` without protection against several threads: fast enough for many purposes and shorter than an own buffer. On Windows it is called `_getchar_nolock`.

**`std::from_chars`** converts digits from memory into a number, without checks for languages. Together with one large `fread`, it is a clean way without own arithmetic.

### Reading less

The fastest input is the one you do not read. Sometimes a program can stop early, because the answer is already clear. With several test cases in one file this is a trap: the rest of the present case must still be read, or the next one begins in the middle. So usually: read everything, then calculate.

If the statement gives a formula for the data ("`a_{i+1} = (a_i·x + y) mod m`"), the authors wanted to spare you the input. Then the limits are often `n = 10^7`, and memory becomes the next question.

### Where the picture breaks

> [!picture] Where the shopping differs
> You know beforehand what you need. The program does not know how much there is.
>
> | The picture suggests | What is true |
> |---|---|
> | you buy what is on the list | one takes what comes, up to a full bag |
> | the bag is always full | the last one is not, and with a terminal each line is one bag |
> | you can put something back | not provided for here; whoever needs it moves `pos` back by one |
> | a larger bag is always better | from about 64 kilobytes on, hardly anything changes |

### Mistakes and misconceptions

> [!watch] The two lines, and then `scanf` or `printf` mixed with `cin` and `cout`
> The buffers know nothing of one another. The order of the output gets mixed up, or input is lost.

> [!watch] An own reader in interactive problems
> `fread` waits until the bag is full or the input ends. But the other side is waiting for your answer. Both wait for ever.

> [!watch] Overflow at the smallest number
> −2^63 cannot be built as `−(2^63)`, since `2^63` is too large for `long long`. If it can occur, collect negatively: `x = x·10 − digit`.

> [!watch] Storing `getchar()` in a `char`
> The end of the input is reported as -1. Where `char` has no sign, this becomes 255, the test `c == EOF` is never true, and the loop runs for ever. Where it has one, the letter with the code 255 looks like the end. Use `int c`.

> [!watch] A minus sign as a separator
> For the input `3-5` the reader reads 3 and −5. In dates such as 2026-12-23 this is not what you want.

> [!watch] The buffer as a local variable of a function that is called often
> Then the rest of the block is lost at each return. There must be exactly **one** reader object for the whole program.

> [!watch] Ending each line with `endl`
> `endl` does not only write a line break, it also sends the output off at once. In a loop with a million lines this was 29 times slower than `'\n'` in our measurement. Use `'\n'`, and send off only in interactive problems.

### Check yourself

**1. Compute by hand.** How often is `fread` called for 22.8 MB in blocks of 65,536 bytes?

<details class="answer">
<summary>Answer</summary>

About `22,777,117 / 65,536 ≈ 348` times, plus one call that reports the end.

</details>

**2. Compute by hand.** The steps for reading `305`?

<details class="answer">
<summary>Answer</summary>

`0·10 + 3 = 3`, `3·10 + 0 = 30`, `30·10 + 5 = 305`.

</details>

**3. Predict.** The input is empty. What does E1 print?

<details class="answer">
<summary>Answer</summary>

`0 0`. The first call of `next` finds nothing and returns `false`, so no number is added.

</details>

**4. True or false.** `ios::sync_with_stdio(false)` makes the output faster too.

<details class="answer">
<summary>Answer</summary>

True: `cout` then collects as well. But `endl` spoils it again.

</details>

**5. Find the bug.** A program for a quiz with an online opponent hangs. It uses `'\n'`.

<details class="answer">
<summary>Answer</summary>

The output stays in the buffer, and the opponent waits for it. In interactive problems, use `endl` or `cout.flush()` after each question.

</details>

**6. What changes if.** numbers are written in hexadecimal?

<details class="answer">
<summary>Answer</summary>

Multiply by 16, and recognise the letters a to f: `c − 'a' + 10`.

</details>

**7. Explain it back.** Why is reading in blocks faster, although the same number of characters is processed?

<details class="answer">
<summary>Answer</summary>

Each request to the system has a fixed price: changing over, checking, copying. In blocks this price is paid 348 times and not millions of times.

</details>

### Change one thing

You want to know how many characters have been read so far, for an error message. Predict what must be added.

A counter for finished blocks: with each `fread`, add the old `len`. The position is this sum plus `pos`. The function `get` stays just as fast, since the counter changes only on refilling.

### Quick recap

- The two lines belong in every program that uses `cin`.
- `'\n'` in place of `endl`, except in interactive problems.
- Own reader: `fread` in blocks, `x = x·10 + digit`, sign at the end.
- Never mix two systems of input.
- One reader object for the whole program.
