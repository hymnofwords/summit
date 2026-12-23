---
id: LNG-05.05
title: "Changing a variable in place"
level: L1
hard: false
prereqs: ["LNG-05.03", "LNG-04.01"]
cues: ["+= -= *= /= %=", "compound assignment", "i++ vs ++i", "post increment pre increment", "increment decrement", "x = x + 1 meaning", "assignment is not equality", "a = b = c", "chained assignment", "running total", "running maximum", "x =+ 5 bug", "i + = 7 error", "lvalue required as left operand of assignment", "percent growth every week", "*= with an int and a decimal"]
---

> [!story] The ticket number at the museum door
> A guard at a museum door holds a hand counter. Every time a visitor walks in, the guard clicks it. The display shows 20. The next visitor walks in, and the guard also writes a ticket number for them. Is it ticket 20 or ticket 21? It depends on one thing: did the guard read the display **before** the click or **after** it?

Both answers are fine, as long as you know which one you get. C++ has operators for both, `people++` and `++people`, and they differ in exactly this point. This section is about all the ways to change a variable using its own old value: `+=`, `-=`, `++`, `--` and their relatives. The question to ask each time: **do I need the value before the change, or after it?**

### The picture

> [!picture] A hand counter at a museum door
> The counter holds one number. A click adds one. A second button takes one away. Some counters also let you add a whole group at once. The guard can read the display before or after pressing.
>
> | The hand counter | The program |
> |---|---|
> | The number in the display | The value of `people` |
> | A click | `++people` or `people++`: add 1 |
> | The button that takes one away | `--people` or `people--` |
> | Adding a group of 5 at once | `people += 5` |
> | Reading the display, then clicking | `people++`: gives the old value, stores the new one |
> | Clicking, then reading | `++people`: stores the new value and gives it |

### An assignment is not an equation

Before the short forms, look once more at the long one: `x = x + 1;`. In maths this line is nonsense, because no number equals itself plus one. In C++ it isn't an equation at all. It is an order with two steps:

1. Calculate the right side with the value that is in the box **now**.
2. Put the result into the box on the left. The old value is gone.

So the two sides are different kinds of thing. On the right there is a value. On the left there must be a box. Modern C points out that `=` is not symmetric for exactly this reason [[book:MC:49|(MC, p. 37)]]. `5 = x;` makes no sense, and the compiler says so:

```text
error: lvalue required as left operand of assignment
```

"lvalue" is the compilers' word for "something that can stand on the left of `=`", a box. A number is not a box.

### Short forms: +=, -=, *=, /=, %=

Changing a variable with its own value is so common that every arithmetic operator has a short form [[book:PAPS:44|(PAPS, p. 32)]]. `x += 5` means `x = x + 5`. The others follow the same pattern. The one thing to remember: **the whole right side is calculated first.** The program below started each line from x = 10:

{{trace: LNG-05/right.trace.md}}

The first two rows look alike and give 50 and 23. `x *= 2 + 3` multiplies by the whole 5. An assignment has the lowest rank of all ([[LNG-05.03]]), so `2 + 3` is finished before `*=` works. In the third row, `x -= 4 - 1` takes away 3, not 4 and then 1.

The characters of the operator must touch each other. With a space in the middle, `i + = 7` is not an operator at all:

{{trace: LNG-05/gaps-bug.diag.md}}

The worse mistake is the one that compiles. `x =+ 5;` is read as `x = +5;`: a plain assignment of plus five. For x = 10 it gave 5, with no warning even under `-Wall -Wextra`. Write the operator sign first and `=` second, always: `+=`.

### The type of the box stays

A short form keeps the type of the box. The box doesn't grow into a new type because the right side is a decimal:

{{code: LNG-05/kinds.cpp region=kinds}}

{{trace: LNG-05/kinds.run.md}}

- `price *= 1.15` calculates 11.5 and stores it into an `int`, which cuts it to 11. The compiler doesn't warn with `-Wall`. A Tour of C++ shows the same kind of line, `i = d * i`, with the comment that it cuts [[book:TOUR:ch01.xhtml|§1.4.1]].
- `letter += 2` moves 'a' two letters on, to 'c'. A `char` is a small number, and the box stays a `char`.
- `word += "set"` appends to a text. For a `string`, `+=` means "add at the end".

### Before or after: ++ and --

`++x` and `x++` both add 1 to x. `--x` and `x--` both take 1 away. The difference is the value the expression **gives** to the rest of the line:

![Two counters that both start at 20. people++ first shows 20, then stores 21. ++people first stores 21, then shows 21. Both leave 21 in the box.](img/counter.svg)

> [!pause] Read the display
> people starts at 20. The program prints `people++`, then `++people`, then `people--`, then `--people`, then `(people += 5)`. Predict each number shown and the value afterwards before you look.

{{trace: LNG-05/clicker.trace.md}}

Look at the second row. Before it, people was already 21, because the first line had clicked. `++people` clicks first, to 22, and shows 22. The third row shows 22 and then goes back to 21. Each line starts from wherever the line before left the counter.

Two rules make this easy:

- **On a line of its own,** `x++;` **and** `++x;` **do the same thing.** Nobody looks at the value, so it doesn't matter which one was given. The `for` loop's `i++` is such a case.
- **When the value is used, ask "before or after?".** `int m = k++ * 2;` with k = 3 gives m = 6 and leaves k at 4. `int m = ++k * 2;` gives m = 8 and also leaves k at 4.

PAPS prints the same kind of sequence [[book:PAPS:44|(PAPS, p. 32)]], and Modern C explains the "before" and "after" forms in the same words [[book:MC:50|(MC, p. 38)]]. Both books add the warning that the next part is about.

### An assignment has a value too

Every assignment gives a value: the value just stored. That is why this works:

{{code: LNG-05/chain.cpp region=chain}}

{{trace: LNG-05/chain.run.md}}

Assignments go from right to left. c gets 0, the value 0 goes on to b, then to a. Then `c += 4` changes only c, so the program prints 0, 0 and 4. A chain like this is fine for setting several boxes to the same start value.

It gets tricky when the boxes have different types. In `d = i = 7.5;`, with an `int` i and a `double` d, i gets 7. The value of the assignment `i = 7.5` is what went into i, so d gets 7 too, not 7.5.

> [!watch] Several changes in one line
> Modern C has a blunt rule: never change more than one variable in a statement [[book:MC:50|(MC, p. 38)]]. A line like `a = b = c += ++d;` changes four boxes, and nobody can read it at a glance. These changes inside an expression are called **side effects**. The chain of equal start values above is the one common exception. [[LNG-05.08]] shows what goes really wrong when one line changes and reads the same box.

### Example 1 · People in the museum

**The task.** The guard writes down n changes in the order they happen: a positive number is a group coming in, a negative number is a group going out. The museum is empty at the start, and the number inside is never negative. Print the number inside at the end, and the largest number that was inside at any moment. (1 ≤ n ≤ 2·10^5, every change between −10^9 and 10^9)

```input
6
12 5 -8 10 -4 -15
```

```output
0 19
```

The program needs to keep two things in its head between changes: how many are inside **now**, and the **best so far**. Each change updates the first with `+=`. Then the second is compared with it:

{{code: LNG-05/museum.teach.cpp region=museum}}

By hand: 12, 17, 9, 19, 15, 0. The largest is 19, at the fourth change. The museum ends empty.

The contest version uses the value of an assignment:

{{code: LNG-05/museum.contest.cpp region=museum}}

`inside += change` stores the new number and gives it to `max` in the same step. It is short, and it is a side effect inside an expression. It is safe here because nothing else in the line reads `inside`. If that sentence makes you hesitate, write the two-line version.

**The sizes.** The number inside can reach 2·10^5 · 10^9 = 2·10^14. That needs `long long`.

### Example 2 · A plant that grows

**The task.** A plant is h millimetres tall. Every week it grows by p percent of its current height, rounded down to whole millimetres. How tall is it after w weeks? (1 ≤ h ≤ 10^6, 0 ≤ p ≤ 100, 0 ≤ w ≤ 30)

```input
200 15 3
```

```output
303
```

Week 1: 15 % of 200 is 30, so 230. Week 2: 15 % of 230 is 34.5, rounded down 34, so 264. Week 3: 15 % of 264 is 39.6, so 39, and 303.

{{code: LNG-05/plant.teach.cpp region=plant}}

The growth is computed from the height **before** the change, and then added. `height * percent / 100` multiplies first and divides last, so no fraction is lost too early ([[LNG-04.04]]).

> [!pause] One step shorter?
> Growing by 15 % means multiplying by 1.15. With whole numbers, someone writes `height *= (100 + percent) / 100;`. What does it print for the sample?

{{code: LNG-05/plant-bug.cpp region=bug}}

{{trace: LNG-05/plant-bug.run.md}}

200: the plant never grows. The right side is calculated first and on its own: (100 + 15) / 100 is 1 in whole numbers. Then `height *= 1`. The short form hid the order problem. The contest version keeps the multiplication in front:

{{code: LNG-05/plant.contest.cpp region=plant}}

> [!why] Why the two correct versions always agree
> The teaching version computes h + ⌊h · p / 100⌋. The contest version computes ⌊h · (100 + p) / 100⌋ = ⌊(100 · h + h · p) / 100⌋. The 100 · h part divides by 100 exactly, giving h. So only the h · p part can have a fraction, and it is cut in both versions in the same way. Both give h + ⌊h · p / 100⌋. (⌊ ⌋ means "rounded down".) The stress test checked them on 1000 random inputs anyway.

**The sizes.** After 30 weeks of 100 % growth, a 10^6 mm plant would be 10^6 · 2^30, about 1.07·10^15. In the next step, h · p is about 10^17. Both fit into a `long long`.

### What it costs

`x += 1`, `++x` and `x = x + 1` are three ways to write the same thing. With `-O2`, g++ turned each of them into the same single machine instruction (`learn/work/LNG-05/demos/same.txt`). Choose the form that reads best. There is no speed to win.

### Where the picture breaks

- A hand counter shows one number at a time. `people++` gives one value to the line and stores another. Nothing on a real counter does that.
- A counter only goes up and down by one or by a group. `*=`, `/=` and `%=` change the box in ways no counter can.
- The guard sees the display. In a program, the value before the change is gone unless you saved it in another box, or used the value of `x++`.

### Seven small failures

> [!watch] The sign in the wrong place
> `x =+ 5;` stores 5. For x = 10 the result is 5, with no warning. Write `x += 5;`.

> [!watch] A space inside the operator
> `i + = 7;` does not compile. The compiler sees a plus and then an equals sign where it expects a number: "expected primary-expression before '=' token". `+=` is one sign and must be written together.

> [!watch] The order that `*=` hides
> A plant of 80 cm grows by 50 percent. `height *= (100 + percent) / 100;` first calculates `150 / 100`, which is 1 in whole numbers, and the plant stays at 80. Everything on the right is finished first. Write `height = height * (100 + percent) / 100;`: 120.

> [!watch] A decimal into a whole box
> `price *= 1.15` with an `int` price of 10 gives 11, not 11.5.

> [!watch] Taking away too little
> `x -= 4 - 1` takes away 3. If you meant 4 and then 1, write `x -= 4 + 1`, or `x = x - 4 - 1`, which gives 5 for x = 10.

> [!watch] The old value printed
> `cout << people++;` with 20 people shows 20. If the new number is wanted, write `++people` or click on its own line first.

> [!watch] A chain through a smaller type
> `d = i = 7.5;` with `int i` leaves 7 in d as well. Give each box its own line when the types differ.

### Check yourself

**1. Predict the output:** `int x = 5; cout << x++ << " " << x;`

<details class="answer">
<summary>What does x++ give, and what does it leave?</summary>

`5 6`. `x++` gives the old value 5 and leaves 6 in x. Since C++17 the parts of a `<<` chain are worked out from left to right, so the second x sees the 6.

</details>

**2. What is y after** `int y = 7; y *= 2 + 1;`**?**

<details class="answer">
<summary>How much of the right side does *= take?</summary>

The result is 21. The entire expression `2 + 1` is the right operand of `*=`. For this variable the update means `y = y * (2 + 1)`, giving `7 · 3 = 21`.

</details>

**3. Find the bug:** `score =+ 10;` **should add ten points.**

<details class="answer">
<summary>Read the two characters in order</summary>

The compiler reads `score =+ 10;` as assignment followed by unary plus. If the old score was 7, it becomes 10. Write `score += 10;` to get 17. Starting at zero would hide the mistake because both versions give 10.

</details>

**4. What does** `n -= n;` **do?**

<details class="answer">
<summary>Replace it by the long form</summary>

`n = n - n`, so n becomes 0, whatever it was. For n = 9 the program printed 0.

</details>

**5. With k = 3, compare** `int m = ++k * 2;` **and** `int m = k++ * 2;`**.**

<details class="answer">
<summary>Same k afterwards?</summary>

Both leave k at 4. The first gives m = 8, because the multiplication sees the new value. The second gives m = 6, because it sees the old one.

</details>

**6. Explain in three sentences the difference between** `i++` **and** `++i`**.**

<details class="answer">
<summary>Display before or after the click?</summary>

Both add 1 to i. `i++` gives the value from before the change to the rest of the line, `++i` gives the value from after. When nothing uses the value, as on a line of its own, they are the same.

</details>

### Change one thing

In the story, the guard now gives every visitor a ticket number, and the first visitor of the day gets ticket 1. The counter starts at 0. Which line is right: `ticket = ++count;` or `ticket = count++;`?

`++count` clicks first. The first visitor makes the counter 1 and gets ticket 1, the second gets 2. `count++` would give the first visitor ticket 0. The program printed 1 and 2 for the first version and 0 for the second. If the museum wanted tickets from 0, the other line would be right. The code is the same. Only the question "before or after?" changed.
