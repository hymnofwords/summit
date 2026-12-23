---
id: LNG-16.01
title: "Base and recursive case"
level: L1
hard: false
prereqs: [CON-01, LNG-09]
cues: ["recursion", "base case", "recursive case", "termination", "smaller subproblem", "reduction", "recursion fairy", "sum 1 to n", "digit sum", "gcd", "peasant multiplication", "tower of hanoi count", "infinite recursion"]
---

### How many people are in front of me?

You stand in a long queue and cannot see the front. You want to know how many people stand ahead of you. You cannot count them, because the queue bends round a corner. But you can do this: tap the shoulder of the person in front and ask, "How many people are ahead of *you*?" That person has the same problem as you, so they do the same thing and ask the person in front of them.

The question travels forward, person by person, until it reaches the one at the very front. That person needs no help: nobody stands ahead of them, so the answer is `0`. They tell the one behind them, who adds `1` and passes it back. The answer travels back down the queue, each person adding one, until it reaches you.

Nobody in this story did anything complicated. Everyone did one small step: ask the next person, add one. And one person, the first, did something different: answered at once. That is the whole idea of **recursion**. A job is solved by handing a smaller copy of the same job to somebody else, and by having one smallest job that is answered at once.

> [!picture]
> **Everyday picture: handing a smaller copy of the job to a clone of yourself.** Imagine you can make a clone of yourself. You are asked to add the numbers `1` to `3`. You think: "I will ask my clone to add `1` to `2`, and then I add `3` to its answer." The clone thinks the same: "I will ask my clone to add `1` to `1`, and then add `2`." The next clone makes another clone for "add `1` to `0`". That one knows the answer without help: an empty sum is `0`. The answers `0`, `1`, `3`, `6` travel back up the chain.
>
> | In the story | In C++ |
> |---|---|
> | The job, "add `1` to `n`" | the function `sumTo(n)` |
> | The clone | a new call of the same function |
> | The smaller job, "add `1` to `n − 1`" | the argument `n - 1` |
> | The clone that needs no help | the **base case**, `if (n == 0) return 0;` |
> | "Add `n` to the clone's answer" | the **recursive case**, `return n + sumTo(n - 1);` |
> | Each clone waits for the next one | each call waits until the inner call returns |
> | The answers travelling back | the return values |

![sumTo(3) asks sumTo(2), which asks sumTo(1), which asks sumTo(0); the answers 0, 1, 3 and 6 come back](img/clones.svg)

### The idea in plain words

A **recursive** function is a function that calls itself. For this to make sense, it must have two kinds of cases:

- The **base case**: an input so small that the answer is known at once. There is no further call. It is where the chain stops.
- The **recursive case**: for every other input, the function makes a call with a **smaller** input, and then uses the answer to build its own.

The word "smaller" carries the weight. Each call must move closer to a base case. If it does not, the chain never ends, and the program crashes.

Erickson, in the book *Algorithms*, gives a nice way to think about it. When you write a recursive function, pretend that someone else solves the smaller job for you, and that you do not care how. He calls this helper the "Recursion Fairy". Your only tasks are to solve the smallest cases yourself and to reduce the bigger cases to smaller ones. In maths, the fairy has a formal name: the induction hypothesis. You assume that the function works for smaller inputs. Then you show that it works for the current one.

### The precise version

Here is the function from the picture:

{{code: LNG-16/snippets.cpp region=sum-to}}

Read it in the order the computer does.

1. `sumTo(0)` meets the base case, `n == 0`, and returns `0` at once.
2. `sumTo(1)` skips the base case. It calls `sumTo(0)`, gets `0`, and returns `1 + 0 = 1`.
3. `sumTo(2)` calls `sumTo(1)` and returns `2 + 1 = 3`.
4. `sumTo(3)` calls `sumTo(2)` and returns `3 + 3 = 6`.

The first line of a recursive function is usually the base case. Modern C, by Gustedt, makes it a rule: "In a recursive function, first check the termination condition." If the check comes later, a call can reach the recursive line with an input that has no smaller partner.

A good recursive function can be written by answering three questions:

1. **What is the smallest job, and what is its answer?** This gives the base case.
2. **How do I make a job smaller?** This gives the argument of the recursive call.
3. **How do I turn the smaller answer into mine?** This gives the expression after the call.

For `sumTo`, the answers are: `n == 0` and the answer `0`; use `n - 1`; add `n`.

### Example 1: digits of a number

The sum of the digits of `1999` is `1 + 9 + 9 + 9 = 28`. How would a clone help here? Cut off the last digit. The last digit is `n % 10`. The rest of the number is `n / 10`. The rest is a smaller number with one digit fewer, and its digit sum is a smaller job of the same kind.

{{code: LNG-16/snippets.cpp region=digit-sum}}

The base case is any number with one digit: its digit sum is itself. For `1999`, the calls are `digitSum(1999)`, `digitSum(199)`, `digitSum(19)` and `digitSum(1)`. The base case answers `1`. Then the returns add `9`, `9` and `9`.

Why does this stop? Each call divides `n` by `10`, so the number of digits goes down by one. A number with `d` digits reaches a one-digit number after `d − 1` steps. The reduction is real progress.

### Example 2: Euclid's algorithm

The greatest common divisor of `18` and `30` is `6`. Euclid found that `gcd(a, b)` equals `gcd(b, a % b)`: replacing the larger number by its remainder does not change the common divisors. In code:

{{code: LNG-16/snippets.cpp region=gcd-rec}}

The base case is `b == 0`, because `gcd(a, 0) = a`. Take `gcd(18, 30)`. The first call goes to `gcd(30, 18)`, then to `gcd(18, 12)`, then `gcd(12, 6)`, then `gcd(6, 0)`, which returns `6`. Four levels, and each level passes the answer up unchanged.

Notice that this function does no work after the recursive call. It passes on whatever the clone says. That kind of recursion has a name, **tail recursion**, and [[LNG-16.06]] shows why it is the easiest to turn into a loop.

Here the smaller job is not "smaller by one". The pair `(a, b)` becomes `(b, a % b)`, where `a % b < b`. The second number strictly decreases, and it cannot go below `0`. That is the progress argument.

Modern C also advises making the preconditions of a recursive function explicit, and to check them once in a wrapper. For this function, nothing needs checking: it works for any non-negative `a` and `b`, except for `gcd(0, 0)`, where it returns `0`.

### Example 3: multiplying with only halving

Erickson's book starts with an old way of multiplying, called peasant multiplication. To compute `x · y`, halve `x` and double `y`. When `x` is odd, add one extra `y`.

{{code: LNG-16/snippets.cpp region=peasant}}

Check `13 · 7`. `13` is odd, so `13 · 7 = 6 · 14 + 7`. Then `6 · 14 = 3 · 28`, and `3 · 28 = 1 · 56 + 28`, and `1 · 56 = 0 · 112 + 56`. The base case gives `0`. The returns add up: `0 + 56 = 56`, `56 + 28 = 84`, `84 + 7 = 91`. And `13 · 7 = 91`.

The reduction here halves `x`. So the depth is about `log₂ x`, not `x`. That is why the same trick turns up in fast power ([[LNG-16.03]]).

### Example 4: counting the moves of the Tower of Hanoi

The Tower of Hanoi is a puzzle with three pegs and `n` disks of different sizes. At the start, the disks form a tower on the first peg, with the largest at the bottom. You move the tower to another peg, one disk at a time, and you may never put a disk on a smaller one. Both Erickson and the book *Concrete Mathematics* use it to show how recursion thinks.

The thought goes like this. The largest disk is the problem. It can move only when every other disk is out of the way, on the spare peg. So the plan has three steps:

1. Move the top `n − 1` disks to the spare peg. This is a smaller version of the same puzzle.
2. Move the largest disk to the target peg. One move.
3. Move the `n − 1` disks from the spare peg on top of it. Again, a smaller version.

Do not worry how the smaller towers move. That is the clone's business. The base case is `n = 0`: no disks, no moves. Let `T(n)` be the number of moves. Then `T(0) = 0`, and `T(n) = 2 · T(n − 1) + 1`.

{{code: LNG-16/snippets.cpp region=hanoi-count}}

{{trace: LNG-16/hanoi.trace.md}}

The numbers `0, 1, 3, 7, 15, 31, 63` match `2^n − 1`. A proof by induction shows that this always holds.

> [!why]
> **Why** `T(n) = 2^n − 1`. For `n = 0`, `2^0 − 1 = 0`, which is right. Assume that the formula is right for `n − 1`, so `T(n − 1) = 2^(n−1) − 1`. Then `T(n) = 2 · T(n − 1) + 1 = 2 · (2^(n−1) − 1) + 1 = 2^n − 2 + 1 = 2^n − 1`. The assumption is exactly what the Recursion Fairy gives: the smaller job is solved correctly. The step from `n − 1` to `n` uses only the plan above. The formula also says how fast the work grows: for `n = 64`, the legend's number of disks, `2^64 − 1` moves are needed. At one move per second, that is more than 500 billion years.

There is one detail worth checking before you leave the puzzle. The formula contains a `2`. Does the program make two calls, or does it double one answer? Look at the return line before reading on.

### What it costs

A chain of `d` calls takes `O(d)` time if each call does a fixed amount of work. With fixed-size frames it uses `O(d)` stack space. For `sumTo(n)` both costs grow with `n`. For `digitSum` the chain follows the digits. For `gcd` the depth grows only as `O(log n)`.

**Count the calls in the code.** For three disks, `hanoiMoves(3)` asks for `hanoiMoves(2)` once. It gets `3` back and computes `2 · 3 + 1 = 7`. The whole chain is `3 → 2 → 1 → 0`. Four calls tell us that moving the disks takes seven moves. The answer grows exponentially, but computing the count takes only `n + 1` calls.

What if we wrote the recursive call twice and added the answers? We would get the same number, but each branch would repeat the work of the other. That is the trap we will meet in Fibonacci ([[LNG-16.03]]).

The depth also matters on its own: the program keeps all unfinished calls in memory at the same time. [[LNG-16.02]] shows how, and [[LNG-16.05]] shows where it ends.

### Where the picture breaks

A clone in a story has its own head and its own paper. A recursive call also gets its own copy of the parameters and local variables, which is the right part of the picture. But real clones do not take turns. They all exist at once, and they are all waiting, except the newest. In a computer, each unfinished call holds some memory until it returns.

Also, a clone in a story can recognise that the job is silly. A function cannot. If the recursive case does not make the job smaller, or the base case is missing, the program makes clone after clone until the memory runs out.

### Common mistakes

> [!watch]
> **No base case.** Symptom: the program crashes with no useful output, sometimes after a long pause. Cause: nothing stops the chain of calls. Fix: write the base case first. The compiler may even warn: "infinite recursion detected".

> [!watch]
> **A base case that is never reached.** Symptom: the same crash, with a base case in place. Cause: the recursive call does not get closer to it, for example `sumTo(n + 1)` or `n == 0` for a negative start. Fix: check that each call really makes the input smaller, and what happens for inputs outside the expected range.

> [!watch]
> **Forgetting to use the answer.** Symptom: the result is always `0` or always the base value. Cause: the recursive call is made, but its return value is ignored or not returned. Fix: `return n + sumTo(n - 1);`, with the `return`.

> [!watch]
> **A base case that is too small.** Symptom: wrong answers only for tiny inputs. Cause: a function that looks at `n - 2` has a base case for `n == 0` only, and `n == 1` goes wrong. Fix: list every input that the recursive case cannot handle.

> [!watch]
> **Doing the work twice.** Symptom: the program is far slower than the idea suggests. Cause: the function calls itself twice with nearly the same input. Fix: count the calls. If they double at each level, consider storing answers ([[LNG-16.03]]).

> [!watch]
> **Trusting the clone too early.** Symptom: you trace the whole chain in your head and get lost. Cause: trying to follow every call at once. Fix: check three things only: the base case is right, the recursive step makes the input smaller, and the step is right *if* the smaller answer is right.

> [!watch]
> **Changing the number after passing it.** Symptom: endless calls, although a base case exists. Cause: in `return n + sumTo(n--);` the call receives the **old** value of `n`, and only afterwards is `n` lowered. Fix: pass the smaller value directly: `sumTo(n - 1)`.

### Check yourself

1. **Q1:** What are the base case and the recursive case of `digitSum`?

<details class="answer">
<summary>Show answer</summary>

The base case is `n < 10`, where the answer is `n`. The recursive case is `n % 10 + digitSum(n / 10)`.

</details>

2. **Q2:** How many calls does `sumTo(4)` make, counting the first?

<details class="answer">
<summary>Show answer</summary>

Five calls. The arguments are `4 → 3 → 2 → 1 → 0`. The last call does no further recursion, but it still runs the base case and must be counted.

</details>

3. **Q3:** What goes wrong if `gcd` has `if (b == 0) return a;` removed?

<details class="answer">
<summary>Show answer</summary>

When `b` reaches `0`, the next call computes `a % 0`, a division by zero. The program crashes. The base case stops the chain exactly there.

</details>

4. **Q4:** How many moves does the plan need for 4 disks?

<details class="answer">
<summary>Show answer</summary>

Move the top three disks aside in seven moves. Move the largest disk once, then move the three smaller disks onto it in seven more moves. Thus `T(4) = 2 · T(3) + 1 = 15`.

</details>

5. **Q5:** Why is `f(n) = f(n + 1)` with a base case at `n == 0` a bad recursion?

<details class="answer">
<summary>Show answer</summary>

The input grows away from the base case. For `n > 0`, it never reaches `0`, so the calls never stop.

</details>

6. **Q6:** Let `f(0) = 1` and `f(n) = 2 * f(n - 1)`. What is `f(3)`?

<details class="answer">
<summary>Answer</summary>

8. `f(3)` asks `f(2)`, that asks `f(1)`, and that asks `f(0) = 1`. On the way back the result doubles three times: 2, 4, 8.

</details>

### Variants and extensions

- **Several base cases.** Some functions need two: a Fibonacci-like rule needs both `n == 0` and `n == 1`, because the recursive case looks two steps back.
- **Counting versus doing.** The Hanoi counter can reuse the number of moves for the smaller tower. Printing every move requires both transfers. Try tracing both versions for two disks.
- **Several parameters.** `gcd(a, b)` changes both. For each parameter, ask what gets smaller.
- **Mutual recursion.** Two functions can call each other. It works under the same rules, and it is rare in contests.
- **Recursion as a proof.** The "Recursion Fairy" is induction. Writing a recursive function and proving it correct by induction are the same activity.

### What to practise next

- **Drill 1:** write `power10(n)` recursively, returning `10^n` for `n ≤ 18`. Name the base case and what gets smaller.
- **Drill 2:** write a recursive function `countDigits(n)`. Check `0` carefully.
- **Drill 3:** write a recursive function that returns `true` if a string is a palindrome, comparing the first and last letter and recursing on the middle part.

### Quick recap

- A recursive function calls itself on a smaller job. It needs a base case that stops the chain.
- Write the base case first. Then make the job smaller. Then combine the answer.
- Check three things: the base case is right, each call gets closer to it, and the step is right if the smaller answer is right.
- Euclid's gcd, the digit sum and the halving product show the pattern. The Tower of Hanoi count `T(n) = 2 · T(n − 1) + 1` solves to `2^n − 1`.
- In `2 * hanoiMoves(n - 1) + 1`, the function runs once for the smaller tower. The multiplication doubles the result.
