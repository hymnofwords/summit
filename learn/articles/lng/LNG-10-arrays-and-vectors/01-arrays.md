---
id: LNG-10.01
title: Arrays: a row of numbered lockers
level: L1
hard: false
cues: ["store n numbers", "a[i]", "index starts at 0", "int a[100]", "read the whole input first"]
---
> [!story]
> A weather station sends you the noon temperature for each day of one week: 18, 21, 19, 24, 25, 22 and 17 degrees. You want to know how many days were warmer than the week's average.
>
> With what you know so far, you would make seven variables: `t0`, `t1`, up to `t6`. You read into each one, add them up, divide by 7, and then write seven `if` statements, one per variable. It works, but it is clumsy.
>
> Now the station sends a whole year: 365 values. Nobody writes 365 variable names. Worse, the first line of the input says how many values follow, and that number changes from test to test. A loop cannot help you, because a loop cannot say "the next variable name, please". The names `t0`, `t1`, `t2` mean nothing to the computer. They are only labels you typed.
>
> You need one name for the whole collection, and a number that picks out one member of it. That is exactly what an array gives you.

### The picture: a row of numbered lockers

> [!picture] A row of school lockers
> Picture a corridor with a long row of identical lockers, side by side, with no gaps. Each door has a number painted on it. The first locker is number 0, the next is number 1, and so on. Every locker is the same size and holds exactly one thing. To use locker 4, you do not search. You walk straight to the door marked 4, because you know how far along the row it must be.
>
> | In the corridor | In C++ |
> |---|---|
> | The whole row of lockers | The array, for example `temps` |
> | One locker | One element, for example `temps[4]` |
> | The number painted on a door | The index, 4 |
> | The first locker is number 0 | The first element is `temps[0]` |
> | How many lockers the row has | The size (length) of the array, 7 |
> | Every locker has the same width | Every element has the same type, so the same number of bytes |
> | Walking straight to door 4 | Reaching `temps[4]` in one step, without looking at the others |
> | The row was built with a fixed number of lockers | The size is fixed when the array is created |
>
> The picture has limits. They are listed under "Where the picture breaks" below.

### The idea in plain words

An array is one name for a whole row of values of the same type. The values sit next to each other in memory, in order. You pick one value by its position, called its index, and the first position is 0. Because every value has the same size and they are packed with no gaps, the computer can jump to any position in a single step.

### A tiny example by hand

Here is the week of temperatures stored in an array called `temps`. The table below was printed by a small program that asked the computer where each element really sits in memory. The third column is the distance from the start of the array, in bytes. A byte is the smallest unit of memory the computer can address. An `int` takes 4 bytes on this machine.

{{trace: LNG-10/array.trace.md}}

Read the table row by row. Element 0 sits right at the start, so its distance is 0. Element 1 sits 4 bytes further on, because element 0 takes up 4 bytes. Element 2 is 8 bytes from the start, element 3 is 12, and so on. Every step to the right adds exactly 4 bytes. The last column divides the distance by 4, and you get the index back. The index really is "how many elements to skip from the start".

![An array of seven ints drawn as a row of lockers, with each element's byte position underneath](img/lockers.svg)

The last line of the printout shows a useful trick. The whole array takes 28 bytes, one element takes 4, and 28 ÷ 4 = 7 is the length. You will see below when this trick works and when it silently gives the wrong answer.

> [!pause] Quick check
> The temperature 25 is stored in `temps[4]`. How many bytes from the start of the array does it begin, and why?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 16 bytes. Four elements come before it (indices 0, 1, 2 and 3), and each takes 4 bytes, so 4 × 4 = 16.
>
> </details>

### The precise version

**Definitions.**
- An **array** is a fixed number of values of one type, stored side by side in memory.
- Each value is an **element**.
- The **index** of an element is its position, counted from 0.
- The **size** (or length) is the number of elements. An array of size n has indices 0, 1, …, n − 1. There is no element n.

**Declaring an array.** You write the element type, the name, and the size in square brackets:

```text
int temps[7];          seven ints, indices 0 to 6
long long totals[100]; one hundred long longs, indices 0 to 99
bool seen[1001];       1001 true/false values, indices 0 to 1000
```

The size must be a constant that the compiler knows before the program runs. A number such as `7`, or a name declared as `const int MAX_N = 100;`, both work. A value you read from the input does not count. The section "Mistakes" explains why `int a[n];` after `cin >> n;` is a trap.

**Giving starting values.** There are four common forms:

```text
int a[5] = {4, 8, 15, 16, 23};   every element given
int b[5] = {4, 8};               the rest become 0: {4, 8, 0, 0, 0}
int c[5] = {};                   all five become 0
int d[] = {4, 8, 15};            no size written: the compiler counts 3
```

If you give no starting values at all, what you get depends on where the array lives:
- An array declared **outside every function** (a global array) starts with every element equal to 0.
- An array declared **inside a function**, such as `main`, starts with whatever bytes happened to be in that memory. These are called garbage values. Reading one before you write it is a bug.

**Reading n values.** This is the most common use of an array in contest code. The steps are:

1. Read the limits in the statement, for example "1 ≤ n ≤ 100".
2. Declare a global array a little larger than the largest n, for example `int temps[105];`. The global position gives you zeros and keeps a big array out of the small memory area that `main` uses.
3. Read n.
4. Loop i from 0 to n − 1, reading one value into element i.
5. From now on, use the elements in any order, as many times as you like.

In pseudocode:

```pseudo
read n
for i from 0 to n − 1
    read temps[i]
```

**What you cannot do with a plain array.** A C-style array is a very simple object, and it has several limits:
- You cannot copy it with `=`. The line `b = a;` is a compile error ("invalid array assignment").
- You cannot compare two arrays with `==`. The compiler warns that the comparison is deprecated, and it would compare where the arrays live, not what they hold.
- You cannot change its size after it is created.
- When you pass it to a function, the function receives only the address of element 0. The size is lost. The function has no way to know how many elements there are, so you must pass n as a second argument.

The vector in the next section, [[LNG-10.02]], removes every one of these limits. That is why contest code uses vectors for almost everything. Plain arrays are still worth knowing: they appear in older code, in books, and as fast global storage of a fixed size.

> [!booknote] Notation in the books
> PAPS [[book:PAPS:59|p. 59]] and CPH [[book:CPH:45|p. 45]] use 0-indexing, as Learn does. *Modern C* [[book:MC:90|p. 90]] also shows designated initialisers such as `{ [3] = 42 }`. Those are a C feature. In C++ they work only for structs, not for arrays, so Learn does not use them. GCP [[book:GCP:71|p. 57 printed]] writes `int array[n];` with n read at run time. That is a variable-length array, which g++ accepts as an extension but standard C++ does not allow. With the `-pedantic` flag, g++ says "ISO C++ forbids variable length array".

### Why finding element i takes one step

**The reason in one breath:** the elements have equal size and no gaps, so the position of element i is a sum the computer can work out at once, without visiting the elements before it.

**The full argument.** Let the array start at memory address S. Let each element take w bytes (w = 4 for `int`, 8 for `long long`).
1. Element 0 starts at S, because nothing comes before it.
2. Element 1 starts right after element 0 ends, which is at S + w.
3. Element 2 starts after two elements, at S + 2w.
4. Continuing the same way, element i starts after exactly i elements, at S + i · w. Each step of the pattern adds one more element of width w, and there are no gaps to account for.

The computer can compute S + i · w with one multiplication and one addition. That takes the same time whether i is 3 or 3,000,000. This is what "O(1) access" means: the cost does not grow with the size of the array.

This formula also explains why indices start at 0. With 0-indexing, the index is exactly the number of elements to skip. If the first index were 1, the formula would become S + (i − 1) · w, and every access would need an extra subtraction.

**Check on the tiny example.** For `temps[4]`: S + 4 · 4 = S + 16. The trace table shows 16 bytes from the start for index 4. For `temps[6]`: S + 6 · 4 = S + 24, and the table shows 24.

### What it costs

| Operation | Time | Why |
|---|---|---|
| Read or write `a[i]` | O(1) | One address computation |
| Read n values into the array | O(n) | One step per element |
| Find a value when you do not know its index | O(n) | You may have to look at every element ([[LNG-10.03]]) |
| Insert a value in the middle | O(n) | Every later element must shift one place right |

**Memory.** An array uses (size) × (bytes per element):
- 2·10^5 `int`s take 800,000 bytes, about 0.8 MB.
- 10^6 `int`s take 4 MB.
- 10^6 `long long`s take 8 MB.

A typical memory limit is 256 MB, so arrays of a few million elements are fine. The size of memory areas, and why big arrays should be global, are covered in the article on pointers and memory (LNG-13).

**Which type?** Pick the element type from the largest value an element can hold, and pick the type of any total separately. Values up to 10^9 fit in `int`, but the sum of 100 of them can reach 10^11, which needs `long long`.

### The code

**Teaching version.** It reads n temperatures into a global array, prints them from last to first, then prints their sum.

{{code: LNG-10/array.teach.cpp}}

Line by line:
- `const int MAX_N = 100;` names the largest n the statement allows. A named constant is clearer than a bare 100 scattered through the code.
- `int temps[MAX_N + 5];` is declared outside `main`, so all 105 elements start at zero. Only the first `n` entries record days. Reading `temps[n]` can silently count an extra zero-degree day even when that slot lies inside the array.
- The reading loop runs `i` from 0 while `i < n`. That visits exactly n indices: 0 to n − 1. The condition `i < n` (not `i <= n`) is the heart of correct array loops.
- The printing loop starts at `n - 1`, the last valid index, and runs while `i >= 0`. Starting at `n` would read one element past the end.
- `if (i > 0) std::cout << ' ';` prints a space between values but not after the last one. Most judges ignore a trailing space, but it is a good habit to control output exactly.
- `long long sum` holds the total. The comment explains why `int` is not enough.

**Contest version.** In a contest you write the same idea in fewer lines and usually make the array global with the full maximum size.

{{code: LNG-10/array.contest.cpp region=snippet}}

- `200'005` uses a digit separator, the apostrophe, which C++14 allows. It is the same number as 200005, easier to read.
- `ll` is a short name for `long long`, declared once with `using ll = long long;`.
- The array is global, so it is zero-filled and lives outside `main`'s small memory area.

Both versions were checked against an independent program on 1,000 random inputs and 6 hand-made edge cases, including n = 1, all values equal, and 100 values of 10^9.

### A bigger example: days warmer than the average

**The task.** Read n temperatures (1 ≤ n ≤ 100, each between −10^9 and 10^9). Print how many days were strictly warmer than the average of all n days, then print their indices.

**First reading.** To compare a day with the average, you must know the average. To know the average, you must have read every day. So the first day cannot be judged when you read it. You must keep it until the end. This is the moment an array becomes necessary: the answer for early items depends on items that come later.

**Plan.**
1. Pass 1: read every value into the array and add it to `sum`.
2. Pass 2: walk the array again and compare each value with the average.

**Avoiding fractions.** The average of our week is 146 / 7 = 20.857…, which is not a whole number. Comparing with a fraction invites rounding trouble. Instead, multiply both sides of "temps[i] > sum / n" by n. Because n is positive, the direction of the inequality stays the same, and the test becomes "temps[i] × n > sum". Now everything is a whole number.

**By hand, on our week.** The sum is 146 and n = 7.

| Index | Temperature | Temperature × 7 | Greater than 146? |
|---:|---:|---:|:---:|
| 0 | 18 | 126 | no |
| 1 | 21 | 147 | yes |
| 2 | 19 | 133 | no |
| 3 | 24 | 168 | yes |
| 4 | 25 | 175 | yes |
| 5 | 22 | 154 | yes |
| 6 | 17 | 119 | no |

Four days were warmer than average: indices 1, 3, 4 and 5. Day 1 is a close call: 147 against 146. With a rounded average of 20.9 you would still get it right, but with a rounded average of 21 you would wrongly drop it. The whole-number test cannot make that mistake.

**The code.** The interesting part is the second pass:

{{code: LNG-10/above.teach.cpp region=compare}}

`temps[i] * n` is safe from overflow because `temps` holds `long long` values: 10^9 × 100 = 10^11 fits easily. The full program also prints the indices, or "-" when no day is above average. That happens when all days are equal, because then nobody is strictly above the average. The program was checked on 1,000 random inputs against a version that compares with a `long double` average.

### Where the picture breaks

- **Storage and initialisation are separate.** A local `int a[3];` reserves space but leaves the integers indeterminate. Reading one before assigning it has undefined behaviour in C++17. Use `int a[3]{};` for three zeros. Arrays of integers at global scope start at zero even without the braces.
- **In a corridor, a door number that does not exist is obvious.** You would walk to the end of the row and stop. In C++, `temps[9]` on a 7-element array is not stopped by anything. The computer computes S + 9 · 4 and reads whatever lies there, which belongs to something else. This is the single most important difference, and [[LNG-10.06]] is about catching it.
- **Lockers in a school are usually numbered from 1.** Array indices start at 0.
- **A real locker can hold anything that fits.** Every element of an array has the same type, such as `int` or `double`. You cannot keep a word in one element and a number in the next.

### Mistakes and misconceptions

> [!watch] Looping one step too far
> `for (int i = 1; i <= n; i++) cin >> a[i];` with `int a[n_max]` writes to `a[n]` when n equals the array size. Smallest breaking input: an array of size 3 and n = 3. The loop writes `a[3]`, one past the last element. Use `for (int i = 0; i < n; i++)`. If you prefer 1-indexing for a problem, declare the array one larger and say so in a comment.

> [!watch] Trusting a local array to start at zero
> `int cnt[3]; cnt[0]++;` inside `main` adds 1 to a garbage value. With warnings on, g++ says "'c' is used uninitialized". Smallest breaking input: any input at all. The fix is `int cnt[3] = {};` or a global array.

> [!watch] A variable-length array
> `cin >> n; int a[n];` compiles with g++, so it looks fine. It is not standard C++, other compilers reject it, and a large n can crash the program, because the array is placed in the small memory area of `main`. Smallest breaking input: n = 10,000,000 makes it crash on a typical Windows set-up. Use a global array of the maximum size, or a vector.

> [!watch] Copying or comparing arrays with `=` and `==`
> `b = a;` does not compile. `a == b` compiles with a warning, but it compares the arrays' addresses, so two arrays holding the same numbers compare as different. Smallest breaking input: `int a[1] = {5}, b[1] = {5};` gives `a == b` false. Copy and compare element by element, or use vectors, which support both.

> [!watch] Using `sizeof` to find the length inside a function
> In `int f(int values[])`, the parameter is really an address, so `sizeof(values)` is the size of an address (8 bytes on a 64-bit machine), not of the array. The "length" comes out as 2 for any `int` array. g++ warns: "'sizeof' on array function parameter will return size of 'int*'". Pass the length as a separate parameter.

> [!watch] An `int` total that overflows
> Storing values in `int` is fine when each is at most 10^9. Adding 10^5 of them is not: the true sum can reach 10^14, far above the `int` limit of about 2.1·10^9. Smallest breaking input: three values of 10^9 already overflow an `int` sum. Make the total `long long`.

> [!watch] Thinking an array name in a condition tests whether it is empty
> `if (a)` is always true for an array, because the array has an address and an address is never "nothing". g++ warns: "the address of 'a' will never be NULL". To test whether you have elements, test n.

### Check yourself

**1. Predict the output.** `int a[5] = {3, 1, 4};` is declared inside `main`. What does `cout << a[1] + a[3] + a[4];` print?

<details class="answer">
<summary>Answer</summary>

1. The list gives a[0] = 3, a[1] = 1, a[2] = 4, and the missing elements a[3] and a[4] become 0, because a partial list fills the rest with zeros. So 1 + 0 + 0 = 1. This is true even inside a function: once you write `= {…}`, the missing elements are zero.

</details>

**2. Find the bug.** `int a[5]; for (int i = 0; i <= 5; i++) a[i] = i * i;`

<details class="answer">
<summary>Answer</summary>

The loop runs for i = 5 and writes a[5], but the valid indices are 0 to 4. The condition must be `i < 5`. The program may still appear to work, because nothing checks the index. That is what makes the bug dangerous.

</details>

**3. True or false, with a reason.** A global `bool seen[1000];` starts with every element false.

<details class="answer">
<summary>Answer</summary>

True. Arrays declared outside every function are zero-initialised, and for `bool` zero means false. The same array declared inside `main` would start with garbage.

</details>

**4. Compute by hand.** A `long long` takes 8 bytes. In `long long t[10];`, how many bytes after the start of the array does `t[6]` begin?

<details class="answer">
<summary>Answer</summary>

6 × 8 = 48 bytes. Six elements come before it, each 8 bytes wide.

</details>

**5. What changes if …** the statement says n ≤ 10^5 and each value is at most 10^9, and you must print the sum?

<details class="answer">
<summary>Answer</summary>

The values still fit in `int`, but the sum can reach 10^14, so the sum must be `long long`. The array must have at least 10^5 elements, so declare it global, for example `int a[100005];`.

</details>

**6. Explain it back.** In three sentences, explain why reading `a[500000]` takes no longer than reading `a[3]`.

<details class="answer">
<summary>Answer</summary>

The elements all have the same size and sit next to each other with no gaps. So the address of element i is the start address plus i times the element size. The computer computes that with one multiplication and one addition, whatever i is, so it never visits the elements in between.

</details>

### Variants and next steps

- **Arrays of other types** work the same way: `double prices[50]`, `char grade[30]`, `bool seen[1001]`. Only the width w changes.
- **Arrays of arrays** give you a table of rows and columns. They are in [[LNG-10.05]].
- **A row that can grow** is the vector, in [[LNG-10.02]]. In practice you will use vectors far more often than plain arrays.
