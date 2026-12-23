---
id: LNG-03.01
title: "cout and cin"
level: L1
hard: false
prereqs: ["LNG-01.04"]
cues: ["cout/cin", "first C++ program", "print a number", "read numbers from input", "cin stops at a space", "what does << mean", "cin reads 0", "cin into int got a word", "scanf printf", "missing semicolon", "hello world"]
---

> [!story] Three children, two adults, one banknote
> You sell tickets at a small museum. A family comes in: 2 adults and 3 children. An adult pays 12, a child pays 7. They hand you a 50. What does the visit cost, and how much do you give back?

Work it out before you read on. Two adults cost 24, three children cost 21, so the visit costs 45. You give back 5.

Now look at what you did. You needed five numbers, and you needed to know **which number was which**. If somebody had handed you a note with `2 3 12 7 50` on it and nothing else, you would have needed one more piece of information: the order.

That is the whole situation of a contest program. It gets a row of numbers without names. It has to read them in the agreed order, do the work, and print the answer. This section is about the reading and the printing. After it, you can write your first complete solution.

### A program that prints

Start with the output, because you can see it at once.

{{code: LNG-03/hello.cpp region=hello}}

It prints:

{{trace: LNG-03/hello.run.md}}

Read the program from top to bottom:

- `#include <bits/stdc++.h>` brings in the standard library, and `using namespace std;` lets you use its names without a prefix. Both lines are explained in [[LNG-02.01]]. For now, copy them.
- `int main() {` is where the program starts. Everything between its opening brace and its closing brace runs, one line after the other, from top to bottom.
- The line that starts with `//` is a **comment**. The compiler skips it. It is a note for people.
- `cout` is the program's output. Say "see-out". The arrows `<<` point at it, because the text flows that way: from the right, into `cout`.
- Text in double quotes is printed as it stands. `\n` inside the quotes is the one exception here. It means "end the line".
- `12` has no quotes. It is a number, and `cout` prints its value.
- Every instruction ends with a semicolon.

You can chain as many pieces as you like: `cout << first << second << third;`. They come out from left to right, with nothing between them.

### What cout does with each kind of thing

The next program prints one line for each rule. Cover the output below it, and write down what you expect. An `int` is a whole number. A `char` is a single letter or sign, written in single quotes.

{{code: LNG-03/print.cpp region=print}}

> [!pause] Predict all seven lines
> Take the first line slowly. `trains` is 3 and `late` is 4. What stands between them? And what happens when a letter is stored in an `int`?

{{trace: LNG-03/print.run.md}}

Line by line:

| You wrote | You got | Why |
|---|---|---|
| `trains << late` | `34` | Nothing is printed between two pieces unless you print it |
| `trains << " " << late` | `3 4` | The space is a piece of its own |
| `"trains + late"` | `trains + late` | In quotes it is text, and nobody calculates with it |
| `trains + late` | `7` | Without quotes it is calculated first, then printed |
| `gate << code << 'c'` | `b98c` | The **type** decides: a `char` prints as a letter, an `int` as a number |
| `(trains < late)` | `1` | A true comparison prints as 1, a false one as 0 |
| `7 / 2` and `7 / 2.0` | `3 3.5` | Two whole numbers divide to a whole number. One decimal number is enough to change that |

The fifth line surprises most people. Inside the computer, letters are stored as numbers, and the number of `b` is 98. `gate` and `code` hold the same 98. Only their types differ, and `cout` looks at the type to decide how to show it.

### The picture for reading

> [!picture] A paper strip behind a small window
> Imagine that all the input is written on one long paper strip. The strip runs behind a small window, and you can only pull it in one direction.
>
> | The strip | Your program |
> |---|---|
> | All the characters of the input, one after the other | What you typed, or the file you redirected |
> | Gaps and line ends on the strip | Spaces and presses of Enter |
> | "The next whole number, please" | `cin >> n;` where `n` is an `int` |
> | Pulling past the blanks until something stands in the window | `>>` skips spaces and line ends first |
> | Copying characters as long as they fit the request | `>>` stops at the first character that cannot belong to the value |
> | What has passed the window is gone | Every character is read once |

`cin` is the program's input. Say "see-in". Its arrows `>>` point the other way, from `cin` into a variable. A **variable** is a named box that holds one value. You create it first, by writing its type and its name: `int n;`. Then `cin >> n;` fills it.

One reading step has three parts, and they explain almost every surprise you will meet:

1. **Skip** every space, tab and line end in front.
2. **Take** characters as long as they can belong to a value of this type.
3. **Stop** in front of the first character that does not fit. That character stays on the strip for the next read.

### Example 1 · Five reads, one strip

Here is an input with two spaces at the start, a line end in the middle, and `x9` written without a gap. The table was printed by a program that looks at the strip after every read. `·` is a space and `⏎` is a line end.

{{trace: LNG-03/strip.trace.md}}

![Five reads along a strip of seventeen characters. The blanks in front of each value are skipped, and the final line end is never read.](img/strip.svg)

Three rows deserve a second look.

- **Row 3.** To find `kiwi`, the read went over a line end. For `>>`, a line end is one more blank. You cannot tell from the variables whether the input had one line or two.
- **Row 4.** `letter` is a `char`, so one character is enough, and the read stops after `x`.
- **Row 5.** Nothing had to be skipped. The 9 stood directly behind the `x`, and a number can start there.

> [!pause] Change one type
> Suppose `letter` were a `string`, which holds a whole word. What would it get, and what would be left for `seat`?

It would get `x9`, because a word runs until the next blank. Then `seat` would find nothing to read. The same strip gives different values when you ask for different types.

### Example 2 · The museum program

**The task.** The input has three lines: the number of adults and of children, the price for an adult and for a child, and the amount paid. Print the total price and the change, with a space between them. All counts are from 0 to 1,000, all prices from 0 to 1,000. The amount paid is at least the total and at most 2,000,000,000.

```input
2 3
12 7
50
```

```output
45 5
```

{{code: LNG-03/tickets.teach.cpp region=tickets}}

The program has the three parts that every solution has.

**Make room.** `int adults, children;` creates two boxes for whole numbers. You can create several of the same type in one line, with commas. At this moment the boxes hold nothing useful. Reading one before it is filled is a mistake.

**Read.** `cin >> adults >> children;` fills the two boxes in this order. The program does not see the words "adults" and "children" in the input, only 2 and 3. The order in your code has to match the order in the statement. Nothing else connects them.

**Work and print.** `int total = …` creates a box and fills it in the same step. The last line prints the two answers, the space between them, and the line end.

Why did I split the reading into three lines? For your eyes only. One long `cin >> adults >> children >> adultPrice >> childPrice >> paid;` does the same, and so does an input with all five numbers on one line. I ran the program with the input `2 3 12 7 50` on a single line and with one number per line. It printed `45 5` each time.

Do the sizes fit? The largest total is 1,000 · 1,000 + 1,000 · 1,000 = 2,000,000. An `int` holds whole numbers up to 2,147,483,647, a little over two billion. The amount paid fits too. How to choose a type when it does not fit is the subject of the next article, on types (LNG-04).

The work is the same for every input: five reads, a few operations, one line of output. In the language of [[CON-01.04]], that is constant time and constant memory.

Here is the short version you would write in a contest. Same order, shorter names:

{{code: LNG-03/tickets.contest.cpp region=tickets}}

### Why the order is the only thing that counts

> [!why] The promise behind every read
> Before each `>>`, the strip starts exactly where the last read stopped, and everything in front of that point is already in the right box. If this is true before a read, and the read asks for the type that comes next, it is true again afterwards.

This is why a solution can survive strange spacing and still break completely when one read is missing. Leave one number out, and every read after it gets its neighbour's value. Nothing crashes. The program calculates with the wrong numbers and prints something that looks reasonable.

So after writing the reading part, do one slow check: put a finger on the sample input, go through your `cin` lines, and say for every value which box it lands in.

### When the next thing is not a number

You asked for a whole number, and the strip shows a word. What should happen? Here is a small test. All three boxes start at −1, so that you can see which ones were touched.

{{code: LNG-03/badread.cpp region=badread}}

With the input `7 heavy 5` it prints:

{{trace: LNG-03/badread-word.run.md}}

The first read worked. The second one met the letter `h`, which cannot start a number. It **failed**: it put 0 into `weight` and switched `cin` into a failed state. From then on, every further read fails at once, without even looking at the strip. That is why `shelf` still holds −1, although a perfectly good 5 was waiting.

Two more inputs:

| Input | Printed | What happened |
|---|---|---|
| `7.5 3 5` | `7 0 -1` | An `int` takes the 7 and stops at the point. The next read cannot start with a point |
| `3000000000 4 5` | `2147483647 -1 -1` | Three billion does not fit in an `int`. The read failed and stored the largest `int` |

The second row is worth remembering. If your program prints 2147483647 and you never typed that number, look at your types.

A judge's input always has the promised form. So in a contest, a failed read nearly always means that **your** reading does not match the statement. A failed state is also useful: it can tell you that the input is over. [[LNG-03.04]] is built on that.

### Leave out the questions

Books for beginners often print a question before each read, such as "How old are you?" [[book:PAPS:41|(PAPS, p. 29)]]. With a person at the keyboard that is good manners. On a judge it is a Wrong answer, because the question becomes part of your output and is compared with the expected answer. [[CON-01.01]] shows how strict that comparison is.

Print the answer and nothing else. If you want to see a value while you are testing, print it to `cerr` instead of `cout`. That is a second output for messages. It appears on your screen, but the judge does not compare it. [[LNG-01.06]] shows how to separate the two.

### The older pair: scanf and printf

You will see another style in many books and solutions. It comes from the language C and works in C++ as well.

{{code: LNG-03/stdio.cpp region=stdio}}

`%d` stands for "a whole number goes here". `scanf` needs an `&` in front of every variable, because it has to know where the box is, not what is inside. If you forget it, or if you write `%d` for a variable that is not an `int`, the program may crash or read nonsense. `cin` looks at the type by itself, so this kind of mistake cannot happen there.

Learn uses `cin` and `cout`. You should be able to **read** the older style, because the example programs in [[book:CP4-1:54|Competitive Programming 4, p. 24]] and many accepted solutions are written that way. Don't mix the two styles in one program. [[LNG-02.02]] shows what goes wrong.

> [!booknote] Where to read more
> [[book:PAPS:32|PAPS, p. 20]] builds the first program line by line, and [[book:PAPS:41|p. 29]] adds reading. [[book:CPH:14|The Competitive Programmer's Handbook, p. 4]] needs less than two pages for both. Stroustrup's chapter on [[book:TOUR:OEBPS/xhtml/ch11.xhtml|input and output]] tells you how the arrows are built. You don't need that to use them.

### Where the picture breaks

- A paper strip can be pulled back with two fingers. The input cannot. If you need a value twice, keep it in a variable.
- The strip is finished when you get it. With a person at the keyboard, the rest of the strip does not exist yet. `cin` waits until somebody types more and presses Enter. That is why a program without input looks frozen. It is waiting for you.
- You can glance at a whole strip and see how long it is. A program sees only the next characters.

### Seven small failures

> [!watch] No space between two answers
> `cout << total << change;` prints `455` for the museum. The judge sees one number. Print the space as its own piece.

> [!watch] Arrows in the wrong direction
> `cin << n;` does not compile. The message is long, but its first line says "no match for 'operator<<'". Think of the arrow as the direction in which the data moves.

> [!watch] Quotes around a variable
> `cout << "total"` prints the word total. And text without quotes, such as `cout << total` when no such variable exists, gives "'total' was not declared in this scope".

> [!watch] The forgotten semicolon
> `cout << a` in line 5, without a semicolon, and the compiler reports line 6: "expected ';' before 'return'". You stare at line 6, which is right. The place reported is where the compiler noticed it: look at the end of the line before.

> [!watch] A comparison without brackets
> `cout << a < b` does not mean what it looks like, and here it does not compile. The arrows grab `a` first. Write `cout << (a < b)`.

> [!watch] Division that loses its tail
> With `int total, people;` and the input `7 2`, the piece `total / people` prints 3. If you want 3.5, one of the two has to be a decimal number. [[LNG-03.07]] continues from there.

> [!watch] Using a box that was never filled
> With the input `2 3 12` and four reads, the fourth box keeps whatever it held before. If you never gave it a value, that can be anything. When a result looks like a random huge number, look for a variable that was never filled.

### Check yourself

**1. The input is** `4` **on the first line and** `10 20` **on the second. The code is** `int a, b, c;` **and then one line with three reads. Which values do a, b and c get?**

<details class="answer">
<summary>What is a line end for the arrows?</summary>

The three reads assign `a = 4`, `b = 10` and `c = 20`. Formatted integer extraction skips leading whitespace by default. Replacing the newline with several spaces would give exactly the same assignments.

</details>

**2. What do** `cout << 5 << 5;` **and** `cout << 5 + 5;` **print?**

<details class="answer">
<summary>One piece or two?</summary>

The first prints `55`, two pieces with nothing between them. The second calculates first and prints `10`.

</details>

**3. The strip shows** `12B 7`. **You read an** `int` **and then a** `string`. **What do they get, and what is left?**

<details class="answer">
<summary>Where does the number stop?</summary>

The `int` gets 12, because `B` cannot belong to a number. The `string` gets `B`, and it stops at the space. The 7 is still waiting.

</details>

**4. Your program works on the sample but prints** `50 0` **for the museum family above. All numbers look possible. What would you check first?**

<details class="answer">
<summary>Put a finger on the strip</summary>

The order of the reads. If the two prices are swapped, an adult pays 7 and a child pays 12. The total is 14 + 36 = 50 and the change is 0.

</details>

**5. Why does a failed read make all later reads fail too, and why is that better than carrying on?**

<details class="answer">
<summary>What would the next read get?</summary>

The character that did not fit is still first on the strip, so the program has lost its place. If later reads carried on, they would put numbers into the wrong boxes without a sign that anything went wrong. The failed state can be checked.

</details>

**6. Explain in two sentences why your program must not print "Please enter n:" on a judge.**

<details class="answer">
<summary>Who reads your output?</summary>

A checker compares your whole output with the expected one, and the expected one does not contain that text. Nobody is sitting there to read the question.

</details>

### Change one thing

In the museum program, swap the two price variables in one line: `cin >> childPrice >> adultPrice;`. Predict the output for the sample before you read on.

It prints `50 0`. The program compiles without a warning and the answer looks tidy. A family that pays exactly with one banknote is nothing unusual, so you would not become suspicious.

That is the typical shape of a reading mistake: no error message and a believable number. The sample catches it, and only if you compare with the expected `45 5` instead of nodding at your own output. Run the sample first, every time, and compare every number.

### What comes next

You can read values and print answers. The next section looks at the smallest piece of every answer, the line end, and at the one habit that keeps a large output fast.
