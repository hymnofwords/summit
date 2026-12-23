---
id: LNG-16.02
title: "The call stack"
level: L1
hard: false
prereqs: [LNG-16.01, LNG-13.03]
cues: ["call stack", "stack frame", "push and pop", "LIFO", "going down and coming up", "local variables per call", "return address", "trace a recursion", "work before or after the call", "activation record"]
---

### Where do the waiting clones live?

In the last section, a clone asked another clone, which asked another. While the innermost clone was busy, all the others were waiting. Each of them had a half-finished job: "I am waiting for the answer, and then I add `3`." Somewhere, the computer must remember all these half-finished jobs. It must remember for each one *which* function was running, *what* its variables held, and *where* to continue once the answer arrives.

The place where it keeps this is called the **call stack**. You have met the stack as a region of memory in [[LNG-13.03]]. Now we look at how it works while a recursion runs. It explains three things: the order in which things happen, why every call has its own variables, and why a very deep recursion can run out of room ([[LNG-16.05]]).

> [!picture]
> **Everyday picture: a pile of notes on a desk.** You are cooking from a recipe. Step 3 says: "Make the sauce, see recipe B." You write on a note: "Recipe A, step 3, waiting for the sauce, I have already chopped the onions." You put the note on the desk and open recipe B. Step 2 there says: "Make the stock, see recipe C." Another note goes on top of the first. When recipe C is finished, you take the top note away and continue exactly where it says. Only the top note matters now. The notes below must wait.
>
> | In the kitchen | In the program |
> |---|---|
> | A note | a **stack frame**, one per call |
> | The note says where you stopped | the point where the call continues after it returns |
> | The note lists what you have already done | the values of the parameters and local variables |
> | A new note goes on top | a call **pushes** a frame |
> | You finish the top recipe and remove its note | a return **pops** the top frame |
> | Only the top note is active | only the newest call is running |
> | The first note goes on the desk first and leaves last | **last in, first out** |

![A stack with factorial(4) at the bottom and factorial(1) at the top; four rules about pushing and popping](img/stack.svg)

### The idea in plain words

Every time a function is called, the computer creates a **frame** for that call. The frame holds:

- the values of the parameters of this call,
- the local variables of this call,
- the place in the caller where the program must continue after the return.

The frame is placed on top of the stack. When the function returns, its frame is removed, and the frame below becomes the top again. The one on top is the call that is running. All frames below belong to calls that have started and not yet ended.

A stack allows only two operations: put something on the top, and take the top thing off. The thing that went in last comes out first. This rule is called **LIFO**, last in, first out.

This is not special for recursion. Every function call works this way. With ordinary calls the stack stays shallow: `main` calls `f`, which calls `g`. With recursion, the same function appears many times in the stack, one frame for each unfinished call.

### The precise version

Let us follow `factorial(4)`, defined by `factorial(n) = n * factorial(n − 1)` with `factorial(1) = 1`. The table lists every event, and shows the stack after it, bottom first.

{{trace: LNG-16/stack.trace.md}}

Read the table from the top.

- Steps 1 to 4 are calls. Each call pushes a frame, and the stack grows from one frame to four. No multiplication has happened yet. Every call is waiting.
- Step 5 is the first return. `factorial(1)` is the base case. It returns `1` and its frame disappears.
- Steps 6 to 8 are returns. After each one, the frame below receives the answer, multiplies, and returns in turn. The stack shrinks back to one frame and then to none.

The picture has two phases. **Going down**, the calls are made and the stack grows. **Coming up**, the answers are returned and the stack shrinks. The recursive case is split by the call into a part *before* it and a part *after* it. The multiplication `n * …` is in the second part: it happens on the way up.

The same split can be seen with output. This program prints a line before the recursive call and a line after it:

{{code: LNG-16/order.cpp}}

{{code: LNG-16/order.run.md}}

The lines "going down" appear in the order `3, 2, 1`. The base case prints its own line. Then the lines "coming up" appear in the order `1, 2, 3`, the reverse. This reversal is typical for recursion. The stack hands out the work in the reverse of the order in which it was taken in.

Look at the values of `local`. When the program is coming up, each call still has the `local` of its own going-down phase: `10` for `n = 1`, `20` for `n = 2`, `30` for `n = 3`. The three calls did not overwrite each other. Each one has its own frame and so its own copy of every parameter and every local variable.

### Example 1: where to put the work

Look at the two orders of work for the same recursion, a countdown from `n`:

- **Work before the call:** print `n`, then call with `n − 1`. The output is `3 2 1`.
- **Work after the call:** call with `n − 1`, then print `n`. The output is `1 2 3`.

Only the line has moved. The program has the same calls, and the same frames. This gives you a free tool. If you need to process something in the reverse of the order in which you meet it, put the work after the recursive call. For example, converting a number to binary: the last digit is found first (`n % 2`), but it must be printed last. Put the `cout` after the call, and the digits come out in the right order.

For the other direction, where each call needs a value from the one before it, pass it down as a parameter. This is the distinction between **passing information down** (parameters) and **passing results up** (return values).

### Example 2: a call tree

In [[LNG-16.01]] the counter `hanoiMoves(3)` made a chain of four calls. Now imagine printing the instructions for moving the disks. You have to move the small tower twice, between different pegs. You cannot print the first set of instructions twice because the starting and ending pegs have changed.

Start with three disks. Draw a dot for each call to the printer, including calls that stop at zero disks. There is one call with `3`, two with `2`, four with `1` and eight with `0`. That makes `1 + 2 + 4 + 8 = 15` calls. Now pause at the first `0`. Only `3 → 2 → 1 → 0` is on the stack. The other branches have yet to start.

**How long does it take?** Add the work done inside each call, leaving out work you already counted in its children. Here each call does a fixed amount, so counting calls tells you how the time grows. A call that prints a list of `n` items takes more work than one that prints a single number.

**How much stack does it need?** Follow the longest path. For `n` disks the printer needs at most `n + 1` frames at once, even though every extra disk roughly doubles the total number of calls.

For Euclid's algorithm on `(18, 30)`, Modern C draws four levels, each with its own `a`, `b` and `r`: level 0 has `a = 18`, `b = 30`; level 1 has `a = 12`, `b = 18`; and so on, down to `a = 0` where the function returns. The book's point is the one made above: each level has its own copies.

### How big is a frame?

A frame takes some bytes. With the compiler used here and an optimised build, a small recursive function used 96 bytes per level in this measurement. The program prints the distance between the addresses of one variable in successive calls:

{{code: LNG-16/frame.cpp}}

{{code: LNG-16/frame.run.md}}

A different function would give a different number. A function with more local variables, or with a local array, gives a larger frame. The size depends on the compiler, the optimisation level, and the function. Do not memorise `96`. Remember the method: depth times frame size is the stack that the recursion needs.

> [!why]
> **Why a stack and not a queue.** Think about which call must continue first when a function returns. It is the one that called it, and that is the *most recent* unfinished call, because every call finishes before the one that started it can. Calls are nested like brackets: `( ( ( ) ) )`. The innermost bracket closes first. A structure that always hands back the newest item is a stack. A queue would hand back the oldest item, which is the outermost call. That one cannot continue, because it is still waiting for the inner ones. So the nesting of calls forces the last-in, first-out rule.

### What it costs

Try adding a fourth disk. The counter adds one call. The printer now has to describe two three-disk moves and the move in between. Its output grows from seven lines to fifteen. Even a much faster function call cannot save you from having to write every line.

The memory cost is the depth times the frame size. For depth `d`, it is `O(d)`. It is taken from the stack, which is much smaller than the heap, usually about 1 to 8 megabytes, depending on the system. This limit is the subject of [[LNG-16.05]].

### Where the picture breaks

A pile of notes on a desk can grow as high as the desk allows, and a cook may notice that it is toppling. The call stack has a fixed size that is set when the program starts, and nothing warns you as it fills up. When it is full, the next call crashes the program.

Also, in the kitchen a note is only a reminder. In the program the frame holds the actual values. If you give a function a large array as a local variable, that array lives in the frame, and the frame is large. Deep recursion with large local variables fills the stack quickly. Use `vector`, or a reference to data outside the function, for large data.

### Common mistakes

> [!watch]
> **Expecting the calls to share variables.** Symptom: you change a local variable in the inner call and expect the outer call to see it. Cause: each call has its own copy. Fix: pass a reference `T&`, use a global, or return the value.

> [!watch]
> **Output in the wrong order.** Symptom: digits or numbers come out reversed. Cause: the print is before the recursive call, but the order needed is the reverse. Fix: move the print after the call. The reverse is also true.

> [!watch]
> **A large local array in a recursive function.** Symptom: a crash at a small depth. Cause: each frame holds the whole array. Fix: keep the array outside the function, or use a `vector` passed by reference ([[LNG-13.03]]).

> [!watch]
> **Mixing up time and depth.** Symptom: a program with only 30 levels takes too long. Cause: many branches can use the same stack space one after another. Fix: count all calls for time, check the work inside each one, then count the longest active chain for stack space.

> [!watch]
> **Forgetting what happens after the call.** Symptom: a value is wrong on the way up. Cause: you reuse a variable that the inner call has changed, because it was passed by reference. Fix: copy the value before the call, or pass by value.

> [!watch]
> **Believing the stack frees memory early.** Symptom: memory use stays high until the first return. Cause: nothing is removed before the base case is reached. Fix: remember that the stack is at its tallest exactly when the base case runs.

> [!watch]
> **Returning a reference to a local variable.** Symptom: the result is right in one test and rubbish in the next. Cause: `vector<int>& f() { vector<int> v; … return v; }` gives back an address in a frame that no longer exists. Fix: return the vector by value, `vector<int> f()`. The compiler does this without a costly copy.

### Check yourself

**Calls made versus calls still waiting** A function on n makes two calls on n − 1, one after the other, and stops at zero. Starting at 3, how many calls run altogether? How many are active together at most?

<details class="answer">
<summary>Show the reasoning</summary>

There are 1 + 2 + 4 + 8 = 15 calls. The deepest live chain is 3, 2, 1, 0, so only four calls are active. The left branch returns before its sibling starts. Count all calls to estimate work when each does constant local work. Count the deepest chain to estimate stack use for fixed-size frames.

</details>

1. **Q1:** For `factorial(3)`, what is the largest number of frames on the stack at one time?

<details class="answer">
<summary>Show answer</summary>

Three: `factorial(3)`, `factorial(2)` and `factorial(1)`, which is when the base case runs.

</details>

2. **Q2:** In what order do the lines "coming up" appear for `countdown(3)`?

<details class="answer">
<summary>Show answer</summary>

`n = 1`, then `n = 2`, then `n = 3`. The innermost call returns first.

</details>

3. **Q3:** The root is at depth `0`. Every call at depths `0` through `29` makes two calls. Calls at depth `30` return at once. How many frames are active at the busiest moment? How many calls run altogether?

<details class="answer">
<summary>Show answer</summary>

There are `31` frames from depth `0` through depth `30`. At depth `k` there are `2^k` calls, so the total is `1 + 2 + … + 2^30 = 2^31 − 1`. Only one path is active at once.

</details>

4. **Q4:** Where do you put the `cout` to print the binary digits of `n` from the most significant to the least?

<details class="answer">
<summary>Show answer</summary>

After the recursive call on `n / 2`. The innermost call prints the highest digit first, and the outer calls then print the lower digits.

</details>

5. **Q5:** Why does every call have its own `n`?

<details class="answer">
<summary>Show answer</summary>

Each call gets a new frame, and the parameters and local variables live in the frame. A second call does not reuse the frame of the first.

</details>

### Variants and extensions

- **Stack in the library.** `std::stack` is the data structure with the same two operations. It appears in [[LNG-17]] and again in the data-structure articles. Brackets matching is its classic use.
- **Debugging by drawing.** To debug a recursion on paper, draw the call tree with the arguments, and write the returned value next to each node.
- **Debuggers show it.** A debugger can show the call stack at any moment. When a program crashes, the list of frames tells you which calls were active.
- **Frames and optimisation.** Compilers sometimes remove the stack growth for simple recursions, which [[LNG-16.05]] shows.
- **Threads.** Every thread has its own stack. Contest programs use one thread, so you have one stack.

### What to practise next

- **Drill 1:** trace `digitSum(1999)` in a table of events, with the stack after each event, as in the factorial table.
- **Drill 2:** write a function `printBinary(n)` that prints `n` in binary using recursion, and check it on `0`, `1`, `6`, `10`.
- **Drill 3:** for the recursion `f(n) = f(n − 1) + f(n − 1)` with `f(0) = 1`, give the largest stack depth and the number of calls for `n = 5`.

### Quick recap

- Each call gets a frame with its own parameters, local variables, and a place to continue. The frames form a stack.
- A call pushes a frame. A return pops the top frame. Only the top call runs. The rest wait.
- Work before the recursive call happens going down. Work after it happens coming up, in the reverse order.
- For stack depth, count frames along the longest path. For time, add the work across all calls. Counting calls alone works when each does a fixed amount.
- Frames use real memory: depth times frame size.
