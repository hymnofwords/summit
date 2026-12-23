---
id: LNG-03.05
title: "Whole lines"
level: L1
hard: false
prereqs: ["LNG-03.04"]
cues: ["whole lines", "getline", "getline reads empty string after cin", "cin.ignore", "cin >> ws", "read a sentence with spaces", "stringstream", "split a line into words", "unknown number of values per line", "comma separated input", "\\r at the end of the line", "convert string to int"]
---

> [!story] The playlist with a hole
> Your program prints a playlist. The input has the number of songs and then one title per line: `Red Moon`, `Home`, `One More Cup of Tea`. The program prints three titles, and the first one is empty. The last song is missing. You typed nothing empty. Where does the hole come from?

Look at the input as one strip, with `⏎` for every line end:

`3⏎Red Moon⏎Home⏎One More Cup of Tea⏎`

You read the 3. What is the very next character? Not the R. It is the line end behind the 3. For `cin >>` that was never important, because it skips blanks. Now you want whole lines, and for a tool that reads lines, that small sign means "here a line is finished".

### getline takes a line as it is

A title may contain spaces, and `cin >> title` would stop at the first one. I tried it with the three songs. It printed `Red`, `Moon` and `Home` as the three titles. So there is a second way to read:

`getline(cin, title);` reads **everything** up to the next line end into the `string` called `title`. The line end itself is taken off the strip and thrown away. A `string` grows as needed, so the line can have any length.

| | `cin >> s` | `getline(cin, s)` |
|---|---|---|
| Blanks in front | are skipped | belong to the text |
| Stops | in front of the next blank | at the line end |
| The character it stops at | stays on the strip | is removed and thrown away |
| An empty line | is skipped like any blank | gives an empty text |

The third row causes the hole in the playlist.

### The picture

> [!picture] A roll of raffle tickets
> Raffle tickets hang together on a roll, with a perforated line between two tickets. You pull, and you tear at the perforation.
>
> | The roll | The input |
> |---|---|
> | One ticket, whatever is printed on it | One line, spaces included |
> | The perforation | The line end |
> | Tearing off one ticket | `getline(cin, s)` |
> | The torn ticket has no perforation left on it | The line end is not part of `s` |
> | Cutting a number out of a ticket with scissors | `cin >> n` |
> | The strip of paper that still hangs on the roll after cutting | The line end after n |
> | Tearing off this useless rest first | One extra `getline`, or `cin >> ws` |

After `cin >> n` the rest of the first ticket still hangs on the roll. It has nothing printed on it, only its perforation. The next `getline` tears off this rest and hands you an empty ticket.

### Example 1 · Word count and length of each title

First watch the mistake happen, and then the repair. The program printed the strip after every step. `·` is a space.

{{trace: LNG-03/roll.trace.md}}

![Above: the first getline gets only the line end after the number. Below: when the line of n is finished first, every getline gets one title.](img/roll.svg)

**The task.** The first line has n (1 ≤ n ≤ 1,000). Then n lines follow, each with a song title of up to 100 characters. Words are separated by single spaces. For each title print the number of words and the number of characters, spaces included.

```input
3
Red Moon
Home
One More Cup of Tea
```

```output
2 8
1 4
5 19
```

> [!pause] Count one by hand
> `Red Moon`: how many characters, with the space? And which tool could count the words, if you think back to [[LNG-03.04]]?

{{code: LNG-03/titles.teach.cpp region=titles}}

Four things happen here:

1. `cin >> n;` cuts out the number.
2. `getline(cin, rest);` tears off what is left of the first line. The variable `rest` is never used again.
3. `getline(cin, title);` reads one title per round.
4. `stringstream words(title);` creates a small input stream of your own. Its strip contains only this one title. From there you read exactly as from `cin`, and `while (words >> word)` runs until the words of this line are used up.

Step 4 is the idea to keep. **First take the line, then read from the line.** Inside the small stream the loop can't run over the end of the line into the next title, because there is no next title on that strip. PAPS uses the same pair of tools for problems that have to be read line by line [[book:PAPS:79|(p. 67)]].

`title.size()` is the number of characters in the text, with spaces and without the line end.

**What it costs.** Every character is read once by `getline` and once by the stream. So the time grows with the length of the input. Creating a `stringstream` takes noticeably longer than reading a number. For some thousand lines that doesn't matter.

### Three ways to finish the first line

| Way | What it does | When it goes wrong |
|---|---|---|
| `getline(cin, rest);` | Takes everything up to the line end | Only if n was not the last thing in its line and you still need the rest |
| `cin >> ws;` | Skips all blanks, also several line ends | If the next line is empty or starts with spaces that count |
| `cin.ignore();` | Throws away **one** character | If there is a space behind the number |

The third way stands in many books [[book:PAPS:79|(PAPS, p. 67)]]. One invisible space is enough to break it. I tested the line `2 ` with a space at its end:

{{trace: LNG-03/ignore-one.run.md}}

The brackets are empty. The space was thrown away, and the line end was still there. If you want `ignore`, tell it how far to go:

`cin.ignore(numeric_limits<streamsize>::max(), '\n');` means "throw away any number of characters, up to and including the next line end". With the same input:

{{trace: LNG-03/ignore-all.run.md}}

I recommend the extra `getline`. It is short, you already know it, and it does exactly one thing: it finishes a line.

`cin >> ws` is handy in `getline(cin >> ws, s)`, which jumps to the next line with something on it. But it eats empty lines and leading spaces. For the input `2`, an empty line and `  Home`, it returned `Home` as line 1 and nothing for line 2. If an empty line has a meaning in your problem, don't use it.

The contest version counts the words without a second stream. A word starts at a character that isn't a space and has nothing or a space in front:

{{code: LNG-03/titles.contest.cpp region=titles}}

`s[i]` is the character at position i, counted from 0. Arrays and strings have their own articles. For now it is enough to see that the same job can be done by looking at the line character by character.

### Example 2 · Lines with an unknown number of values

**The task.** Each line of the input has some whole numbers, possibly none. Print the sum of each line. There are at most 1,000 lines with at most 1,000 numbers each, from −10^9 to 10^9.

```input
3 4 5
10

7 -7
```

```output
12
10
0
0
```

Here you have two unknown counts: how many lines, and how many numbers in each. `cin >> x` alone can't solve this, because it doesn't notice the line ends. Two loops can, one for the lines and one for the numbers of a line:

{{code: LNG-03/linesums.teach.cpp region=linesums}}

`getline` can be a condition, like `>>`. It is true as long as there was a line. Look at the third line of the input: it is empty, and it gets its 0. The outer loop counts lines, and the inner one may run zero times.

> [!why] Why the two ends can't be confused
> The inner loop ends when the **small** stream has nothing left. That happens once per line and doesn't touch `cin`. The outer loop ends when `cin` has no more lines. Two streams, two ends.

There is a way without a second stream. `cin.peek()` shows the next character without taking it. You look: if it is a line end, the line is finished. If it is a blank, throw it away. Otherwise read a number:

{{code: LNG-03/linesums.contest.cpp region=linesums}}

Competitive Programming 4 does something similar in C. It reads each number **together with the character behind it** and checks whether that was the line end [[book:CP4-1:55|(p. 25)]]. This works if exactly one blank stands between two numbers. The version with `getline` has no such condition, so I prefer it.

### Cutting at commas, and changing text into numbers

`getline` can stop at any character you like. You pass it as the third argument:

{{code: LNG-03/commas.cpp region=commas}}

{{trace: LNG-03/commas.run.md}}

- `getline(line, city, ',')` reads up to the first comma. The comma is thrown away, as the line end was before.
- `stoi(part)` turns the text `12` into the number 12. To show that it is a number now, the program added 1 to each. For large values there is `stoll`, which gives a `long long`.
- The other direction: write into a `stringstream` with `<<` and take the text with `.str()`. The result `5:30` has four characters.
- For a single number `to_string` is enough. Two texts with a `+` between them are joined, not added. That is why the last line says `530` and not 35.

Both functions for turning text into numbers expect a number at the start. With a word such as `two`, `stoi` ends the whole program with an error.

### Reading single characters

`cin >> c` with a `char` skips blanks. If the blanks count, use `cin.get(c)`, which takes the next character whatever it is. I counted the spaces in `One More Cup of Tea` both ways. With `get` the answer was 4. With `>>` it was 0, because a space never arrives.

### The guest from Windows

Text files made on Windows often end their lines with two characters, `\r` and `\n`. If such a file is read on a Linux judge, `getline` removes the `\n`, and the `\r` stays at the end of your text. You can't see it on the screen. A comparison can:

{{code: LNG-03/carriage.cpp region=carriage}}

{{trace: LNG-03/carriage.run.md}}

`YES` arrived with 4 characters and was not equal to `YES`. After the last character was cut off, it was. If a comparison of two texts fails although they look the same, print their sizes. The `if` in this program is the repair, and it does no harm when there is no `\r`.

### Where the picture breaks

- Raffle tickets all have the same size. Lines can have 0 characters or 100,000.
- You can see a torn rest hanging on the roll. The rest after `cin >> n` is invisible on every screen. You have to know it is there.
- The last ticket on a roll has no perforation behind it. The last line of a file may have none either. `getline` still returns that line, and only the try after it fails.

### Seven small failures

> [!watch] getline directly after a number
> The classic. The first title is empty and the last one is missing. Smallest input: `1`, then one title. The program prints an empty line.

> [!watch] Ignoring a single character only
> Behind the number there is a space before the line break. `cin.ignore()` removes the space, and `getline` still reads an empty line. Remove the whole rest: `cin.ignore(numeric_limits<streamsize>::max(), '\n')`.

> [!watch] Finishing a line that is already finished
> After a `getline` the line end is gone. An extra `getline(cin, rest);` there throws away a real line. You need it only between a `>>` and a `getline`.

> [!watch] One stream for all lines
> If you create the `stringstream` once before the loop and want to reuse it, it stays in its failed state after the first line. Create it inside the loop.

> [!watch] Reading text with spaces by `>>`
> The title is `Red Moon`. `cin >> title` takes `Red`, and `Moon` becomes the next title. From then on each title is one too late. If spaces may occur, use `getline`.

> [!watch] Skipping empty lines by accident
> `getline(cin >> ws, s)` jumps over them. In Example 2 the answer 0 for the empty line would be missing.

> [!watch] stoi on something that is no number
> An empty text or a word ends the program with a runtime error. Check the text first, or read it from a stream, where a failed read is only a failed read.

### Check yourself

**1. The input is** `5⏎a b⏎`. **What do** `cin >> n; getline(cin, s); getline(cin, t);` **put into s and t?**

<details class="answer">
<summary>What hangs on the roll after the 5?</summary>

The formatted read takes the 5 and leaves the newline. The first `getline` consumes that newline and stores an empty string in `s`. The next reads the whole line into `t`, including the space, so `t == "a b"`.

</details>

**2. Two numbers stand on the first line, then a title on the second. Where does the extra** `getline` **go?**

<details class="answer">
<summary>Between which two tools?</summary>

After the second number, directly before the first `getline` that you need. Not after the first number, because the rest of that line still has the second one.

</details>

**3. Every line has a name and then any number of points. How do you read it?**

<details class="answer">
<summary>First the line, then from the line</summary>

`while (getline(cin, line))`, then `stringstream s(line);`, then `s >> name;` and `while (s >> p)` for the points.

</details>

**4. Why does an empty line give a sum of 0 in Example 2, and not the sum of the line before?**

<details class="answer">
<summary>Where is sum created?</summary>

`sum` is created inside the outer loop, with a 0 in it. The inner loop runs zero times, and the 0 is printed.

</details>

**5. A text has size 6, and on the screen you count 5 letters. Name two explanations.**

<details class="answer">
<summary>Which characters can't be seen?</summary>

A space at the start or the end, or a `\r` from a Windows file at the end. A tab is possible too.

</details>

**6. When is** `cin >> s` **the better choice than** `getline`**?**

<details class="answer">
<summary>Does the line matter?</summary>

Whenever the values are separated by blanks and the line borders have no meaning. Then `>>` forgives extra spaces and empty lines. `getline` is for texts with spaces and for problems where the end of the line tells you something.

</details>

### Change one thing

In the broken playlist program, read the count with `getline` as well: `getline(cin, line);` and then `int n = stoi(line);`. No other repair. What happens to the hole?

It is gone. The program printed `Red Moon`, `Home` and `One More Cup of Tea`. The first line was torn off completely, with its line end, so nothing was left hanging.

So the problem was never `getline`, and it was never `>>`. It was the **change** from one to the other. If you read everything with `>>`, or everything with `getline`, there is no rest to think about. If you mix them, finish the line at every change.

### What comes next

You can now read every layout that contests use. The last two sections are about quality: reading a million numbers in time, and printing decimals the way the statement wants them.
