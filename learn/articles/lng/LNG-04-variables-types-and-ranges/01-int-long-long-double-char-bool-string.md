---
id: LNG-04.01
title: "Variables and their types"
level: L1
hard: false
prereqs: ["LNG-03.01"]
cues: ["what is a variable", "int long long double char bool string", "declare a variable", "assignment", "swap two variables", "uninitialized variable", "was not declared in this scope", "const", "auto", "char is a number", "print a bool", "escape quotes"]
---

> [!story] Two scores change sides
> At half-time two teams change sides, and the numbers on your scoreboard have to change with them. Left shows 4, right shows 9. You write two lines: `left = right;` and `right = left;`. The board now shows 9 and 9. Where did the 4 go?

Think about it before you read on. Nothing is wrong with either line, and no error appears. The 4 was lost between them.

To see it, you need to know what a **variable** is. It is a place in memory with a name, and it holds one value at a time. This section shows how such a place gets its name, what may be put into it, and what happens to the old value.

### The picture

> [!picture] Labelled storage boxes
> Think of a shelf with boxes. Every box has a label, and a slot in the lid that lets only one kind of thing through.
>
> | The shelf | The program |
> |---|---|
> | A box | A piece of memory |
> | The label on the box | The **name** of the variable |
> | The shape of the slot | The **type**: whole number, decimal, text … |
> | The thing inside | The **value** |
> | Putting a new box on the shelf | Declaring: `int left = 4;` |
> | Putting something in: the old thing is thrown away | Assigning: `left = 9;` |
> | Looking inside | Using the name: `cout << left;` |

The type belongs to the box and not to the thing inside. It is fixed on the day the box is made. The value can change a million times.

Books also use the word **object**. It means the box itself, the piece of memory. A variable is an object that has a name.

### Making a box, filling a box

{{code: LNG-04/snips.cpp region=box}}

The first line is a **declaration**. You write the type once only, when the box is made. The second line is an **assignment**. It has no type in front, because the box exists already.

The sign `=` is not the equals sign from your maths lessons. Read it as "gets": `left` gets 9. It always works in the same two steps:

1. Calculate the right side completely.
2. Put the result into the box on the left side.

That is why a line such as `x = x + 1;` makes sense. If x holds 5, the right side is 6, and then the 6 goes into x. There is a short form, `x += 1;`, and LNG-05 has more of them. The question "are these two equal?" has its own sign, `==` with two characters. `x == 6` changes nothing. It is either `true` or `false`.

It also explains this program:

{{code: LNG-04/later.cpp region=later}}

> [!pause] Does the delivery price follow?
> After the last assignment, `price` is 30. What does the program print for `withDelivery`?

{{trace: LNG-04/later.run.md}}

Still 25. An assignment is one step at one moment, not a rule that stays true. When the line ran, `price + 5` was 25, and this 25 was put into the box. Nobody remembers where it came from.

### Example 1 · Change places

Now the scoreboard, line by line. A program printed the content of the boxes after every step:

{{trace: LNG-04/boxes.trace.md}}

The first table is the version from the story. `left = right;` throws the 4 away. The next line reads `left` and finds the new 9. There is no 4 left anywhere.

The second table uses a third box. First save the value that is about to disappear. Then overwrite it. Then take the saved value back.

![Four moments of the exchange. The spare box holds 4 while left is overwritten with 9, and at the end right gets the 4.](img/exchange.svg)

Let's use this in a small task.

**The task.** Three players sit in a row. Everybody moves one seat to the left, and the first player goes to the last seat. The input has the three shirt numbers, whole numbers between −10^18 and 10^18. Print them in the new order.

```input
512 730 248
```

```output
730 248 512
```

{{code: LNG-04/rotate.teach.cpp region=rotate}}

`a = b;` throws away the old a, so a copy has to be made first. After that, b is free to be overwritten, because its value is already in a. The order of the lines follows one question: **whose value is still needed?**

> [!why] Why no value gets lost
> Before each assignment, the value that it destroys is stored somewhere else. The old a is in `first`. The old b is in a. The old c is in b. At the end `first` goes into c, and every number has exactly one place.

It works the same for any number of boxes in a circle: save one value, then move the others, each into the box that was freed a moment ago. One extra box is always enough.

C++ has a ready-made exchange of two boxes. It is called `swap` and does the three steps for you:

{{code: LNG-04/rotate.contest.cpp region=rotate}}

### The six types you need now

{{code: LNG-04/types.cpp region=types}}

{{trace: LNG-04/types.run.md}}

| Type | Holds | Written in code as |
|---|---|---|
| `int` | Whole numbers up to about 2·10^9, also below zero | `23`, `-7` |
| `long long` | Whole numbers up to about 9·10^18 | `730000518224`, `5LL` |
| `double` | Decimal numbers, with about 15 good digits | `12.5`, `-0.001`, `1e9` |
| `char` | One single character | `'F'`, `'7'`, `'\n'` |
| `bool` | One of two values, `true` or `false` | `true`, `3 < 2` |
| `string` | Text of any length | `"Mira Okafor"` |

How do you choose?

- Counting something, or a position? `int`. If the value can become larger than 2·10^9, `long long`. [[LNG-04.02]] shows how to find out.
- Something with a fraction? `double`. First ask whether you can count in smaller whole units, such as cents. [[LNG-04.06]] shows why.
- One character? `char`. A word or a name? `string`.
- Yes or no? `bool`.

Two details of the output are worth a look. The `bool` was printed as `1`. And the price came out as `12.5`, with the digits that `cout` finds useful. [[LNG-03.07]] shows how to change that.

Inside a long number you may write single quotes to make it readable: `730'000'518'224`. The compiler ignores them.

### One character is a small number

A `char` box holds a number from 0 to 127 for the usual characters. A table, called ASCII, says which number stands for which character. `cout` looks at the type and shows the character.

{{code: LNG-04/chars.cpp region=chars}}

{{trace: LNG-04/chars.run.md}}

- Line 1: C is number 67. `c + 1` is a calculation, so the result is an `int`, and you see 68. With `char( … )` around it you get the next letter.
- Line 2: the character `'7'` is **not** the number 7. Its code is 55, and that is why `digit + 1` is 56. Subtract `'0'` and you have the real digit. The digits stand one after the other in the table, so `'7' - '0'` is 7.
- Line 3: a `bool` can hold only 0 and 1. Every other number becomes 1, even a 5. `boolalpha` switches the output to words.
- Line 4: inside double quotes, `\"` is a quote and `\\` is one backslash. A character with a backslash in front is called an **escape**. Two texts that stand side by side, `"AB" "CD"`, are joined to one. This helps with long lines.

You will use the second line very often, whenever digits are given as text.

### A box with nothing in it

You can make a box without putting something in:

{{trace: LNG-04/uninit-bug.diag.md}}

The warning says that `total` is used although nobody gave it a value. The box is not empty then. It holds whatever was left in this piece of memory. On my machine the program printed 5 three times, as if total had been 0. That is the nasty part. It looks right today, and on the judge it is another number.

The rule is easy: **give every variable a value when you make it.** There is one exception. Directly before a read, `int x; cin >> x;` is fine, because the read fills the box. For a `string` you don't have to do anything. It starts as an empty text. Empty braces mean zero: `int total{};` is the same as `int total = 0;`.

### Values that must not change

Some values are fixed for the whole program, such as the number of seats. Write `const` in front. From then on, every attempt to change it is an error:

{{trace: LNG-04/const-bug.diag.md}}

"Read-only variable" is the box with a locked lid. You get two things from it. Nobody changes the value by accident, and the number has a name. `SEATS` tells you more than 180. If another 180 in the same program means minutes, give it its own name. The day one of them changes, you will be glad.

You will also see `constexpr`. It is the stricter version: the value has to be known while the program is being compiled. For numbers like the one above, both are fine. For a small set of named choices, such as four directions, there is also `enum`. You can live without it for a long time.

### Shorter ways to write types

`long long` is long to type. Two old friends from [[LNG-02.06]] help:

{{code: LNG-04/snips.cpp region=alias}}

After the first line, `ll x = 5;` makes a `long long`. After the second one, `LL x = 5;` does the same. One of the two lines is enough.

With `auto`, the compiler chooses the type by looking at the first value:

| Line | Type of the box |
|---|---|
| `auto x = 5;` | `int` |
| `auto y = 5.0;` | `double` |
| `auto z = '5';` | `char` |
| `auto n = 5LL;` | `long long` |

`auto` doesn't mean "any type, changing later". The box gets its type once, like every other box. The first line also shows the danger: if you wanted room for large numbers, `auto x = 5;` gives you an `int`. Use `auto` where the type is long and uninteresting. Write the type where the range matters.

### Braces for the first value

You may meet `int bottles{7};` in books. It makes the same box as `int bottles = 7;`, with one difference:

{{trace: LNG-04/braces-bug.diag.md}}

`int litres = 7.8;` was accepted without a word, and litres holds 7. The version with braces refuses a value that doesn't fit into the slot. Stroustrup recommends braces for this reason [[book:TOUR:OEBPS/xhtml/ch01.xhtml|(1.4.2)]]. Most contest programs use `=`, and then you have to watch out yourself. [[LNG-04.04]] is about this kind of loss.

### Where the picture breaks

- Taking something out of a real box leaves it empty. Reading a variable makes a **copy**. After `left = right;` both hold a 9.
- A shelf shows you which box is empty. A variable without a first value shows you a number, and you can't see that it means nothing.
- A 64-bit `double` can represent every 32-bit `int` exactly, but sufficiently large `long long` values can lose precision. Conversion in the other direction truncates toward zero, so `int x = -3.9;` stores `-3`. If the truncated value is outside the destination type’s range, the behaviour is undefined.

### Seven small failures

> [!watch] Type written twice
> `int points = 10;` and later `int points = 12;` gives "redeclaration of 'int points'". The second line wants to make a new box with a label that is taken. Write `points = 12;`.

> [!watch] A name with another spelling
> `int total = 5; cout << Total;` does not compile: "'Total' was not declared in this scope; did you mean 'total'?". For C++, `total` and `Total` are two different names. Look at the word in quotes in the message, and compare it letter by letter with the declaration. Capital letters count.

> [!watch] A name that isn't allowed
> Names consist of letters, digits and `_`, and they can't start with a digit. `2nd` is an error. Words of the language, such as `long` or `for`, are taken.

> [!watch] Single and double quotes mixed up
> `char c = "A";` and `string s = 'A';` are both errors. `'A'` is one character, `"A"` is a text with one character.

> [!watch] Two variables, one value
> `int a, b = 3;` looks as if both became 3. Only `b` does. `a` holds whatever was in its memory before, often 0 at home and something else on the judge. Give each variable its own value: `int a = 3, b = 3;`.

> [!watch] Quotes around a name
> `cout << "x" << x;` prints `x7`. With quotes you get the letter, without them the content of the box.

> [!watch] A variable that lives too short
> A box that is made between `{` and `}` is gone after the `}`. If you need the value later, make the box before the `{`. [[LNG-03.03]] uses the same rule to start every test case with fresh boxes.

### Check yourself

**1. What are a, b and c after these lines?** `int a = 2, b = 7, c = 1; a = b - c; b = a + a; c = b - a; b = c; a = a - 1; c = c * 3;`

<details class="answer">
<summary>Make a table with three columns and go line by line</summary>

a is 5, b is 6 and c is 18. After the first three assignments you have 6, 12, 6. Then b gets 6, a gets 5, and c gets 18. b stays 6 when c changes.

</details>

**2. What does** `x = x * x;` **do if x holds 6?**

<details class="answer">
<summary>Which side is calculated first?</summary>

The right side is 36, and then x gets 36. It is not an equation that has to be solved.

</details>

**3. You read the digit 8 into a** `char d`**. How do you get twice its value?**

<details class="answer">
<summary>What number is stored in the box?</summary>

`(d - '0') * 2`, which is 16. `d * 2` would be 112, because the code of `'8'` is 56.

</details>

**4. Why does the exchange need a third box, and why is one enough?**

<details class="answer">
<summary>Which value is thrown away first?</summary>

The first assignment destroys one value, so that one has to be saved. The other value is already stored twice at this moment, and its old box can be overwritten.

</details>

**5. Which types would you choose for: a person's age, the number of people on Earth, a temperature with one decimal, the answer to "is it raining?", a phone number?**

<details class="answer">
<summary>For the last one: would you ever add two of them?</summary>

`int`, `long long` (8·10^9 is too large for an `int`), `double`, `bool`, and `string`. A phone number can start with 0 or +, and nobody calculates with it.

</details>

**6. Explain to somebody who knows only maths why** `n = n + 1` **isn't nonsense.**

<details class="answer">
<summary>What does the sign mean here?</summary>

It isn't a statement about n that is true or false. It is an instruction: calculate n + 1 with the value n has now, and put the result into n.

</details>

### Change one thing

In the program for the three players, move one line. Write `b = c;` before `a = b;`. Everything else stays. What is printed for 512, 730 and 248?

`248 248 512`. The line `b = c;` throws the 730 away before a could get it. So a and b both end up with 248.

The program still compiles and still runs. Nothing but the order of two lines has changed. When your program loses a value, go through it as in the tables above, with one column for each box. You will find the line that overwrites too early.
