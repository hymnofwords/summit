---
id: LNG-03.04
title: "Reading until the input ends"
level: L1
hard: false
prereqs: ["LNG-03.01", "LNG-03.03"]
cues: ["reading to end of file", "read until EOF", "while cin >> x", "unknown number of inputs", "cin.eof() reads last value twice", "last number counted twice", "cin.clear", "freopen input.txt", "read from a file in C++", "how to end input in the terminal", "Ctrl+Z Ctrl+D"]
---

> [!story] The 3,100 metres that nobody cycled
> Your bike computer writes down the length of every trip in metres: 4200, 900, 15000, 3100. Nothing in the file says how many trips there are. Your first program prints "5 trips, 26300 metres". You made four trips, and they add up to 23,200. Where do the other 3,100 metres come from?

Look at the difference: 26,300 − 23,200 = 3,100. That is exactly the last trip, counted a second time. The program went into its loop five times. In the fifth round there was nothing left to read, and it used the old number again.

This is one of the most common reading bugs there is. It comes from asking the right question at the wrong moment. Once you know the right moment, you can read any input without a count.

### The picture

> [!picture] A hand in the biscuit tin
> It is dark and you are eating biscuits from a tin. You can't see how many are left. How do you find out that the tin is empty? You reach in, and your hand finds nothing.
>
> | The tin | The program |
> |---|---|
> | Reaching in | `cin >> x` |
> | A biscuit in your hand | The read worked, and x has a new value |
> | Your fingers touch the bottom | The read failed, and there is no new value |
> | Eating | The body of the loop |
> | Reach first, then eat if you have something | `while (cin >> x) { … }` |
> | Asking "is it empty?" after every biscuit, with your eyes shut | `while (!cin.eof())` |
> | Biting into an empty hand | Using the old value once more |
>
> You notice the empty tin only by reaching in **once too often**. Four biscuits need five tries.

### The read is also an answer

`cin >> x` does two things. It puts the next value into `x`, and it tells you whether that worked. You can use this answer as a condition:

- `while (cin >> x)` means: try to read. If it worked, go into the loop. If not, continue behind it.

The order is what makes it safe. The read happens first, the test second, and the body uses `x` only after a read that worked.

A small program reached into the tin four times for the input `4 9 2` and wrote down what the stream said each time. Two new names appear in the table. `cin.eof()` answers "has a read already run into the end of the input?". `cin.fail()` answers "did a read fail?".

{{trace: LNG-03/tin.trace.md}}

> [!pause] Compare the two tables
> The second input has no line end after the 2. Which single cell differs, and what does it mean for somebody who asks `cin.eof()` after each number?

It is `cin.eof()` after the third number. With a line end behind the 2, the read stops at that line end and never notices that nothing comes after it. Without the line end, the read runs into the end while it is still looking for more digits.

Now you can explain the five trips. The wrong program looked like this:

{{code: LNG-03/eofbug.cpp region=eofbug}}

{{trace: LNG-03/eofbug.run.md}}

![Try first: the fourth try finds nothing and the loop ends. Ask first: the answer is "not over yet", and the fourth round uses the old value.](img/tin.svg)

After the 3100 there is still a line end, so "is it over?" gets the honest answer "not that I know". The loop goes round again, the read fails, and `metres` still holds 3100. The same program on the same numbers **without** the final line end printed `4 trips, 23200 metres`. It was right by luck. A test file that you type by hand and the judge's file may differ in that one invisible character.

So never use `cin.eof()` as the condition of a reading loop. Let the read itself be the condition.

### Example 1 · All trips until the input ends

**The task.** The input has one whole number per trip, from 1 to 10^9, separated by spaces or line ends. There can be any number of trips, up to 10^6, also none. Print how many there were, the total length, and the longest one.

```input
4200 900 15000
3100
```

```output
4 23200 15000
```

{{code: LNG-03/trips.teach.cpp region=trips}}

The pattern has three parts, and you will use it in many problems. Create the results with their values for "nothing seen yet". Let every successful read improve them. Print after the loop.

**Why it works.**

> [!why] What is true at every test
> Before each try, `count`, `total` and `longest` describe exactly the trips read so far. A successful read adds one trip and the body brings the three values up to date. The first try that fails adds nothing, so after the loop the values describe all trips.

With an empty input the first try fails, the body never runs, and the program prints `0 0 0`. Is that right for your problem? Ask the statement. A list that may be empty needs an answer you have thought about.

**Cost and sizes.** One step per number. The total can reach 10^6 · 10^9 = 10^15, so it has to be a `long long`.

`longest` starts with 0. That is allowed here because every trip has a positive length. For the numbers `-5 -2 -9` the same program prints a largest value of 0, a number that was never in the input. [[LNG-07]] shows how to start such a search correctly.

The contest version uses `scanf`. It doesn't answer yes or no. It returns **how many values** it has read:

{{code: LNG-03/trips.contest.cpp region=trips}}

With two values per line the condition would be `scanf("%d %d", &a, &b) == 2`. Some books compare with `EOF` instead, a special return value that means "the end came first" [[book:CP4-1:54|(CP4, p. 24)]]. Comparing with the number you expect is safer, because it also stops at a word.

In the same way, `while (cin >> a >> b)` reads pairs and goes on only if **both** arrived. With the five numbers `1 2 3 4 5` it makes two rounds, and the lonely 5 is not used.

### The end, or something else?

A read can fail for two reasons: the input is over, or the next thing is not a number. The loop stops in both cases. Which one was it?

{{code: LNG-03/eofword.cpp region=eofword}}

For the input `4 9 2 7 1`:

{{trace: LNG-03/eofword-ok.run.md}}

For the input `4 9 two 7 1`:

{{trace: LNG-03/eofword-word.run.md}}

Here `cin.eof()` is used correctly: **after** a failed read, to ask for the reason. PAPS mentions the same double meaning: the loop ends at the end of the input, and also at a word where a number should be [[book:PAPS:78|(p. 66)]].

### Example 2 · Numbers, then a word, then more

**The task.** The input has some whole numbers, then the word `end`, then the name of the owner. Print the name and the sum.

```input
5 5 10 end Mira
```

```output
Mira 20
```

The first way lets the failure happen and then repairs it:

{{code: LNG-03/stopword.teach.cpp region=stopword}}

After the failed read two things are true. The word `end` is still on the strip, because it was not accepted. And `cin` refuses to read anything. `cin.clear()` switches the refusal off. Then you can read the word as a word.

> [!pause] Forget the clear
> Leave `cin.clear();` out. What will `owner` contain?

Nothing. The reads into `word` and `owner` fail at once, and both stay empty. The program prints a space and 20.

The second way avoids the failure completely. It reads everything as words and turns a word into a number only when it is one:

{{code: LNG-03/stopword.contest.cpp region=stopword}}

`stoi` means "string to integer". I find this version easier to check, because nothing has to be repaired. Use it whenever numbers and words are mixed.

> [!watch] The loop that never ends
> If you read inside a loop and ignore the failure, the word stays on the strip forever. I let such a loop run for five rounds with the input `4 two 9`. It read 4, then it failed four times, and it would still be failing now. If your program hangs while reading, think of a word where you expect a number.

### Ending the input at the keyboard

When you type the input yourself, the program doesn't know whether you are finished or thinking. You have to send the end. In a Windows terminal press Ctrl+Z at the start of a line and then Enter. In Git Bash, Linux and macOS press Ctrl+D at the start of a line. If the input comes from a file with `<`, as in [[LNG-01.06]], the end comes by itself.

### Reading from a named file

Some contests still want you to read from a file such as `walk.in` and to write into `walk.out`. Two lines at the start of `main` are enough:

{{code: LNG-03/files.cpp region=freopen}}

`freopen` connects `cin` with the first file and `cout` with the second. The rest of the program stays as it is. `"r"` means read and `"w"` means write. If the file doesn't exist, `freopen` gives back nothing, and the `if` ends the program with exit code 1. The Guide to Competitive Programming recommends the same two lines, without the check [[book:GCP:28|(p. 11)]].

Note that `"w"` empties an existing file before writing. And on a judge that uses normal input, these two lines mean a wrong answer, because nobody looks into your file. Delete them before you submit there.

In a program of your own, for example one that makes test data, file streams are more pleasant. `cin` and `cout` stay free:

{{code: LNG-03/fstreams.cpp region=fstreams}}

`in` and `out` are names that I chose. They behave like `cin` and `cout`. The line with `if (!in)` asks whether the file could be opened. With `walk.in` missing, the program wrote its message and ended. Without the check it would have printed a sum of 0, which looks like an answer.

### Where the picture breaks

- You can fill a tin up again. After the end of the input nothing more comes. One exception is the keyboard, where you can `clear()` and go on typing, and contests never need that.
- In the tin there is nothing but biscuits. On the strip there may be a word. Then your hand finds something, can't use it, and the tin is not empty.
- Reaching into an empty tin leaves your hand empty. After a failed read at the end, `x` still holds its old value. That is why the bug counts the last trip twice and not a zero.

### Seven small failures

> [!watch] Asking before reading
> `while (!cin.eof())` uses the last value twice if the file ends with a line end. Nearly every file does. Smallest input: one number and a line end.

> [!watch] Reading twice in each round
> `while (cin >> x) { cin >> x; sum += x; }` reads 1 in the condition and overwrites it with 2. For `1 2 3 4` the sum is 6 instead of 10. The condition itself has already read the number.

> [!watch] Testing only with the keyboard
> You type three numbers, and the program waits for more. It is not broken: it does not know that the input is over. Put the input into a file and start `program < input.txt`. There the end comes by itself, as on the judge.

> [!watch] A comma between the numbers
> With `4200, 900, 15000` the program above prints `1 4200 4200`. The comma can't belong to a number, so the second read fails. [[LNG-03.05]] shows how to cut at commas.

> [!watch] Not resetting the stream
> A loop reads numbers until the word `end` comes. After that, every `cin >>` fails, also for the word itself, and all variables keep their old values. Call `cin.clear()` first, and then read the word.

> [!watch] Reading to the end although there is a count
> If the first number is n and you read "until the end", you treat n as one of the values. Read the count first, or you are off by one value.

### Check yourself

**Half a record at the end** A file contains pairs of integers. Someone sends the five numbers 2 3 4 5 6. How many complete pairs should your loop process?

<details class="answer">
<summary>Show the reasoning</summary>

Two. The last 6 starts a record with no partner. Use `while (cin >> a >> b)` so the body runs only after both reads succeed. Checking only the first read can let the final 6 meet a value left over from the previous pair.

</details>

**1. The input has six numbers. How often does** `while (cin >> x)` **try to read?**

<details class="answer">
<summary>Count the empty hand</summary>

Seven times. Six tries work and the seventh fails. The body runs six times.

</details>

**2. Why does the buggy program add the last value again, and not some random number?**

<details class="answer">
<summary>What does a failed read do to x here?</summary>

At the end of the input there are no characters to look at, so the read leaves `metres` as it was. It still holds the last trip.

</details>

**3. The loop stopped, and** `cin.eof()` **is false. What do you know?**

<details class="answer">
<summary>Two reasons, one excluded</summary>

The input is not over. The next thing is there, but it can't be read as the type you asked for, for example a word or a comma.

</details>

**4. Each line has a name and a number of points, and there is no count. Write the loop header.**

<details class="answer">
<summary>Both or nothing</summary>

`while (cin >> name >> points)` with a `string` and an `int`. The body runs only if both reads worked.

</details>

**5. Your program reads to the end of the input. On your computer it seems to hang when you run it without a file. Is it broken?**

<details class="answer">
<summary>What is it waiting for?</summary>

No. It waits for more typed input, because you have not sent the end. Press Ctrl+D, or Ctrl+Z and Enter in a Windows terminal, or give it a file.

</details>

**6. Say in your own words why the read has to be the condition itself.**

<details class="answer">
<summary>When do you learn that the tin is empty?</summary>

You can only find out that nothing is left by trying to read. If the try is the condition, the failed try ends the loop before the body uses a value. If you ask before trying, the answer comes one round too late.

</details>

### Change one thing

Take the good program, `trips.teach.cpp`, and delete everything from the input file, so that it is empty. Then try a file with one line end and nothing else. What does it print?

`0 0 0` in both cases. A line end is a blank, and after skipping it the first try finds the end. Now imagine the task also wants the **average** length. Then you would divide the total by the number of trips, and that is a division by zero.

So the loop handles the empty input by itself, and the line behind it may not. After every `while (cin >> x)`, ask once: does the next line survive a count of zero?

### What comes next

Until now spaces and line ends were the same thing to you: blanks to be skipped. Sometimes the line is what matters, for example for a song title with three words. For that you need a different tool.
