---
id: LNG-13.03
title: "Stack vs heap"
level: L1
hard: false
prereqs: [LNG-13.02, LNG-09.03, CON-01.04]
cues: ["stack vs heap", "stack overflow", "0xC00000FD", "stack frame", "dynamic allocation", "new", "delete", "memory leak", "vector handle", "segmentation fault large array"]
---

### A program that crashes before it reads its input

This program looks harmless. It makes an array of three million numbers, fills it and prints the last one.

{{code: LNG-13/stack-crash.cpp}}

It compiles without an error. On the computer used for this article, running it with the input `7` printed nothing at all and ended with exit code `0xC00000FD`. That is Windows' code for a **stack overflow**. On Linux the same kind of crash is reported as "Segmentation fault".

The array needs 12 MB. The machine has far more memory than that, and a judge's limit of 256 MB would be no problem either. So there was plenty of memory. The array was in the wrong *part* of memory.

Move the array out of `main`, or make it a `vector`, and the same work succeeds:

{{code: LNG-13/stack-fixed.cpp}}

{{code: LNG-13/stack-fixed.run.md}}

This section explains the two places where a program keeps its working data, why one of them is small, and which habits keep you away from this crash.

> [!picture]
> **Everyday picture: a cook's worktop and a warehouse.** A cook has a small worktop. Everything on it is within reach. Each job gets a strip of the worktop, and when the job is done the strip is free for the next one. Behind the building is a huge warehouse. Getting a shelf there takes a request at the counter, and the shelf stays yours until you give it back.
>
> | In the kitchen | In C++ |
> |---|---|
> | The worktop | The stack, a few megabytes |
> | One job's strip | A stack frame: the local variables of one function call |
> | Freeing the strip after the job | The frame is removed when the function returns |
> | A job that starts a smaller job | A function call inside a function: a new frame next to the first |
> | Putting a whale on the worktop | A huge local array: stack overflow |
> | The warehouse | The heap, limited by the memory limit |
> | Asking at the counter for a shelf | `new`, or a `vector` that grows |
> | The slip of paper with the shelf number | A pointer, or the vector's handle |
> | Giving the shelf back | `delete`, or the vector's destructor |

![Stack frames for main and solve on the left, with a vector handle pointing to a million ints on the heap, and a static area below](img/stack-heap.svg)

### The idea in plain words

**The stack** holds the local variables of all functions that are currently running. When a function is called, its variables get space. When it returns, that space is free again. Nobody has to ask and nobody has to clean up. The price is that the whole area is small and its size is fixed when the program starts.

**The heap** is the large remainder. Your program asks for a block of any size while it is running and gets an address back. The block stays until it is given back, even after the function that asked for it has returned. The price is a little more work per request, and somebody must give the block back.

There is a third area for global variables, called **static storage**. It exists for the whole run. [[LNG-13.04]] is about it.

### How the stack grows and shrinks

The stack follows one rule: the last frame added is the first one removed. That must be so, because a function cannot return before the functions it called have returned. Here is a small program with three functions, watched at each event:

{{trace: LNG-13/frames.trace.md}}

While `triple` runs, three frames are there at once. When it returns, its frame goes and `scoreOf` continues where it was. The deepest moment decides how much stack the program needs, not the total number of calls. A loop that calls a small function a million times never has more than one of those frames at a time.

A function that calls itself is different. Each waiting call keeps its frame, so a depth of 100,000 calls means 100,000 frames. [[LNG-16]] returns to that.

### How small is small?

The stack size is chosen by the system or by the program file, not by your code.

| Where | Usual stack size |
|---|---:|
| The Windows compiler used here | 2 MB |
| Other Windows compilers | often 1 MB |
| Linux, default setting | 8 MB |
| Contest judges | from a few MB up to the full memory limit |

Two megabytes hold `524 288` values of type `int`, and some of that space is already in use. So a local `int a[1000000]` is too large here, while `int a[1000]` is nothing to worry about. On a judge with a big stack the same program may run well. That makes the bug unpleasant: it depends on where you run it.

### The precise version

| | Stack | Heap |
|---|---|---|
| What lives there | Local variables, parameters, bookkeeping for returns | Blocks you request: `new`, and the elements of `vector`, `map` and others |
| When the space appears | When the function or block is entered | When the request is made |
| When it goes away | When the block ends | When it is given back |
| Size | Must be known when compiling | Can be decided while running |
| Cost of getting space | Almost nothing | A search for a free block, often tens of nanoseconds |
| Starting values | Rubbish, unless you initialise | Rubbish with `new int[n]`, zeros with `vector<int>(n)` |
| When it is full | The program crashes at once | `new` throws `std::bad_alloc`, or the judge reports a memory limit error |

The line "size must be known when compiling" needs a comment. GCC accepts `int a[n]` with a variable `n` as an extension. The space comes from the stack, without any check. With a large `n` it crashes like the opening program. It is not standard C++, so do not use it.

### Example 1: a vector lives in both places

{{code: LNG-13/snippets.cpp region=heap-array}}

The variable `sq` is a local variable, so it is on the stack. But it is small. It contains three pointers: where the elements begin, where they end, and where the reserved space ends. That makes 24 bytes. This run prints the size of several such handles:

{{code: LNG-13/sizes.run.md}}

A `vector<int>` is 24 bytes whether it holds nothing or fifty million numbers. The numbers themselves are on the heap. When a vector goes out of scope, its destructor gives the heap block back. When you return it as here, only the handle is handed over, and no element is copied.

So `vector` gives you the best of both places: heap space for the data and automatic cleaning from the stack.

### Example 2: doing it by hand with `new`

Without `vector`, a program asks for the block itself.

{{code: LNG-13/snippets.cpp region=new-delete}}

`new int[n]` reserves the space and returns the address of the first element. `delete[] a` gives it back. Every `new[]` needs exactly one `delete[]`, and every `new` without brackets needs one `delete` without brackets.

Four things can go wrong, and each is a classic:

1. You forget the `delete[]`. The block stays reserved until the program ends. This is a **memory leak**.
2. You delete twice. That is undefined behaviour and often corrupts the heap.
3. You use the block after deleting it. The pointer still holds the old address, but the shelf has been given away.
4. You return early, between `new` and `delete[]`, and you are back at number one.

A `vector` does its own requests and returns, so you cannot forget one or do it twice. In contest code, write `vector`. Read `new` when you meet it.

> [!why]
> **Why frames can be removed without any searching.** Calls nest. If `f` calls `g`, then `g` must finish before `f` continues. So at any moment the frames on the stack are, from oldest to newest, the chain of calls still waiting. The function that returns next is always the newest one. Its frame is at the end of the used area. Removing it means moving one marker back by the size of the frame, and adding a frame means moving the marker forward. No list of free gaps is needed, because no gaps can appear in the middle. The heap has no such order. Blocks are given back in any sequence, gaps do appear, and the library must keep track of them.

### Example problem: reading a big table

You must read a table with up to `3000 × 3000` numbers and print its row sums. Three declarations are possible inside `solve()`:

- `int g[3000][3000];` needs `36` million bytes on the stack. It crashes here, and may crash on a judge.
- `vector<vector<int>> g(n, vector<int>(m));` allocates row storage dynamically. This avoids putting the grid on the call stack. Budget for the cells, the row objects and the temporary row used during construction.
- `vector<int> g(n * m);` stores the cells in one contiguous block. Use a wide enough type for both the allocation count and the index `r * m + c`. For non-negative `int` dimensions, converting `n` to `size_t` before multiplying avoids a signed product overflow. Check the product and memory budget before allocating.

A global `int g[3000][3000];` is also fine. But look at the question again. Row sums need only one running total, so you can add each number as it arrives and store nothing. The best memory is the memory you do not need.

### What it costs

Entering a function costs a few instructions, whatever the size of its frame. One heap request costs more, roughly as much as a few dozen additions. That difference only matters when you make very many small requests.

Compare two ways to store a million rows of three numbers. A `vector<vector<int>>` makes a million heap requests. It also stores a 24-byte handle for each row, twice as much as the 12 bytes of data. A `vector<array<int, 3>>` makes one request and stores only the data. The second is usually much faster.

Another hidden cost is creating a vector inside a loop. If an inner loop runs a million times and declares `vector<int> tmp(10);` each time, that is a million requests and a million returns. Declare it once outside and reuse it.

### Where the picture breaks

A cook can see that the worktop is full. C++ does not warn you. The compiler accepts the huge local array without a word, and the crash comes at run time.

The kitchen also suggests that the worktop and the warehouse are made of different materials. They are the same kind of memory, equally fast to read. The stack is often quicker in practice because the same small area is used again and again and stays in the cache. A heap block that you use often is as quick.

In a good kitchen a freed strip is wiped clean. In the machine nothing is wiped. The next function finds the old bits in its frame. That is why an uninitialised local variable holds rubbish, and why that rubbish sometimes looks like a sensible number.

### Common mistakes

> [!watch]
> **A big array inside a function.** Symptom: the program ends at once with no output, exit code `0xC00000FD` or "Segmentation fault". Cause: the array is larger than the stack. Fix: use a `vector`, or make the array global.

> [!watch]
> **Declaring** `int a[n]` **with** `n` **from the input.** Symptom: samples pass and the largest test crashes. Cause: GCC takes the space from the stack without checking. Fix: `vector<int> a(n);`.

> [!watch]
> **Searching for the crash in the wrong place.** Symptom: a debugging line at the top of `main` does not appear, so you suspect the code before it. Cause: the frame for the whole function is set up on entry, or the text was still waiting in the output buffer. Fix: debug with `cerr`, and check the size of local arrays first.

> [!watch]
> **Pairing** `new[]` **with plain** `delete`. Symptom: odd crashes far away from the real mistake. Cause: the two forms are not interchangeable, and mixing them is undefined behaviour. Fix: match them, or use a `vector` and write neither.

> [!watch]
> **Requesting small blocks in a hot loop.** Symptom: an `O(n)` solution that runs several times slower than it should. Cause: one heap request per step. Fix: declare the vector outside the loop and call `clear()` or `assign()`.

> [!watch]
> **Trusting a local variable to start at zero.** Symptom: the answer changes between runs or between optimisation levels. Cause: the frame contains old bits. Fix: `int sum = 0;` and `int cnt[26] = {};`.

> [!watch] **A recursion without a stop for small input.** Symptom: "stack overflow" for `n = 0`, although the largest test passes. Cause: `f(n)` stops only at `n == 1`, and `f(0)` calls `f(−1)`, `f(−2)` and so on. The stack is full after some ten thousand calls. Fix: stop with `n <= 1`, and test the smallest input first.


### Check yourself

1. **Q1:** A function declares `vector<int> a(1000000);`. How many bytes does `a` take on the stack, and how many on the heap?

<details class="answer">
<summary>Show answer</summary>

About 24 bytes on the stack for the handle. The elements take `4 000 000` bytes on the heap.

</details>

2. **Q2:** `main` calls `f`, `f` calls `g` and returns, then `main` calls `h`. What is the largest number of frames present at once?

<details class="answer">
<summary>Show answer</summary>

Three: `main`, `f` and `g`. When `h` runs, only `main` and `h` are there.

</details>

3. **Q3:** The stack is 2 MB. Does a local `long long d[300000];` fit?

<details class="answer">
<summary>Show answer</summary>

It needs `2 400 000` bytes. The stack has `2 097 152`. It does not fit.

</details>

4. **Q4:** Why is returning a `vector` from a function safe, although it is a local variable?

<details class="answer">
<summary>Show answer</summary>

You return the object, not an address. Its handle is passed on to the caller, and the heap block now belongs to the caller's vector. Returning a *reference* to the local vector would not be safe.

</details>

5. **Q5:** A recursive function uses 100 bytes of stack per call. Roughly how deep can it go with 2 MB?

<details class="answer">
<summary>Show answer</summary>

About `2 097 152 / 100 ≈ 20 000` calls, a little less because some space is already used.

</details>

6. **Q6:** Where do the million numbers live in `vector<int> v(1000000);` inside `main`, and where in `int a[1000000];` inside `main`?

<details class="answer">
<summary>Answer</summary>

The vector keeps its numbers on the heap; only three pointers lie on the stack. The plain array lies completely on the stack: 4 MB, which is too much for a stack of 1 or 2 MB.

</details>

### Variants and extensions

- **A larger stack.** You can ask for more when building on Windows, with `-Wl,--stack,268435456`. [[LNG-01]] covers the build settings. A judge uses its own settings, so check its help pages.
- **The type** `std::array`. `array<int, 1000>` is a fixed-size array with vector-like functions. A local one is on the stack, so the size warning applies to it as well.
- **Replacing recursion by your own stack.** A `vector` can hold the unfinished work on the heap. Depth is then limited by the memory limit.
- **Other containers.** `set` and `map` make one heap request per element. That is one reason why they are slower than a sorted vector.

### What to practise next

- **Drill 1:** run the opening program with smaller and smaller arrays until it survives. Compare the size with your stack.
- **Drill 2:** rewrite an old solution that has a fixed-size array so that it uses a `vector` sized from the input.
- **Drill 3:** print `sizeof` of a `vector<int>` before and after adding a thousand elements. Explain the result to yourself.

### Quick recap

- Local variables live on the stack. Frames come and go with function calls, newest first.
- The stack is small: 2 MB with the compiler used here. Big local arrays crash the program.
- The heap is large. Blocks live there until they are given back.
- A `vector` keeps a 24-byte handle where you declare it and its elements on the heap.
- Write `vector`, not `new`. For huge arrays use a vector or global storage.
