---
id: REF-15.008
title: "Effective Modern C++ beyond contests: tasks, atomics and the Pimpl idiom"
level: L8
book: EMC
pages: [1, 1]
---

> [!pause] Not needed for contests
> Contest programs run in one thread. This card is for programs that must stay responsive or use several cores.

Scott Meyers' items 35 to 40 answer one question: "I want to have something computed at the same time. What is the safest way to say it?" His answer: say **what** you want computed, not **who** should do it. Item 22 adds a trick for large programs, which stands at the end.

> [!picture] Ordering a cake
> You can hire a baker or order a cake. Most people only want the cake.
>
> | Bakery | C++ |
> |---|---|
> | Hire a baker, buy an oven, supervise | `std::thread` |
> | Order a cake and get a receipt | `std::async` and `std::future` |
> | Show the receipt and wait for the cake | `future.get()` |
> | Baker falls ill: the shop tells you when you collect | An exception arrives with `get()` |

### Item 35: tasks before threads

`auto f = std::async(work);` returns a **future**, the receipt. `f.get()` waits and gives the result. Three advantages over `std::thread t(work)`:

- **You get a result.** A thread has no return value; you would need shared variables and locks.
- **Errors arrive.** If `work` throws, `get()` throws the same exception in your thread. With `std::thread` the whole program ends.
- **The library plans.** It may decide not to start a new thread when all cores are busy. A thousand `std::thread`s really are a thousand threads, and the system may refuse with an exception.

Use threads yourself only when you need their special abilities: priorities, fixed cores, or a thread pool of your own.

### Item 36: say it if you mean "at the same time"

`std::async(work)` without more words may do either: start a thread, or wait and run `work` only at `get()`, in **your** thread (deferred). Then "do it in the background" is not guaranteed. If you never call `get()`, a deferred task never runs.

We tried it. `async([]{ return this_thread::get_id(); })` with the default ran on another thread with our compiler. With `launch::deferred` it ran on the same thread as the caller. On another system the default could differ.

A nasty case: a loop `while (f.wait_for(100ms) != future_status::ready)` never ends for a deferred task, because the answer is always "deferred". If you mean it, write `std::async(std::launch::async, work)`.

### Item 37: never let a thread variable die alone

A `std::thread` whose work has not been collected (`join`) or let go (`detach`) ends the **whole program** in its destructor. This happens easily: between start and `join()` stands a `return` or an exception.

The cure is an object that tidies up in its destructor. Since C++20 it is in the library: `std::jthread` calls `join` by itself. It can also ask the thread politely to stop (`request_stop`). The thread must look now and then whether it was asked.

### Item 38: receipts behave differently when thrown away

The destructor of a future usually just forgets the receipt. With one exception: the last future of a task that was started with `launch::async` **waits** until the task is done. So

`std::async(std::launch::async, f);`
`std::async(std::launch::async, g);`

do not run at the same time. The first line throws its future away at once and waits there for `f`. Keep both futures in variables, and they run side by side.

### Item 39: a signal for one occasion

A thread shall wait until another says "ready". Three ways:

| Way | Advantage | Disadvantage |
| --- | --- | --- |
| Condition variable with a flag | works many times | needs a mutex, a flag and a `while` loop |
| Atomic flag asked in a loop | simple | burns computing time while waiting |
| `promise<void>` and `future.wait()` | short, no lock, truly sleeps | works only once |

For "start all threads at the same moment" the third is ideal: `promise<void> go;`, each thread waits on `go.get_future().share()`, and `go.set_value()` lets them all run.

### Item 40: atomic and volatile are not the same

- **`std::atomic<int>`**: for data that several threads use. `x++` cannot be torn apart, and it orders the memory around it.
- **`volatile int`**: for memory that changes by itself, such as a sensor in a device. The compiler may not leave out any access. It says **nothing** about threads.

Our test makes the difference visible. Four threads, five million increments each:

| Variable | Result |
| --- | --- |
| `volatile int` | 5,067,195 (and another number in each run) |
| `atomic<int>` | 20,000,000 |

### Pimpl: hide the inside (item 22)

A header `gadget.h` contains the class with all its private members. For them it must include `<vector>`, `<string>` and `engine.h`. If `engine.h` changes, everything that includes `gadget.h` must be compiled again. In large programs this costs hours.

**Pointer to implementation:** the header shows only

- `class Gadget { public: Gadget(); ~Gadget(); void run(); private: struct Impl; std::unique_ptr<Impl> p; };`

and in `gadget.cpp` stands what `Impl` contains. Users of the header see none of it.

**The trap.** With `unique_ptr<Impl>` the program does not compile if you forget the destructor: "invalid application of `sizeof` to an incomplete type". The compiler would write the destructor itself, in every file that uses `Gadget`, and there it does not know `Impl`. So **declare** it in the header, and write `Gadget::~Gadget() = default;` in the `.cpp` file, after `Impl` is defined. The same goes for moving. With `shared_ptr` the error does not occur, because it remembers at its creation how to delete. In return it is twice as large: 16 bytes instead of 8.

**The price.** Each access goes through a pointer, and each object needs a block on the heap. For a small point with `x` and `y` that would be foolish; for a window with fifty members nobody notices.

### Worked example: sum in four parts

Add 40 million numbers.

1. Cut them into four ranges of 10 million.
2. Start three tasks with `launch::async`, each returns the sum of its range. Keep the futures.
3. Compute the fourth range yourself.
4. Add the four results, with `get()` on three of them.

No shared variable, no lock, no atomic. The threads meet only at `get()`. This pattern, **split, compute apart, combine at the end**, suits most tasks. It is the segment tree idea ([[DS-08.01]]) with people instead of nodes.

**1. Understanding.** Why does an exception in a task not end the program?

<details class="answer">
<summary>Answer</summary>

The library catches it and stores it in the shared state behind the future. `get()` throws it again in the thread that asks. If nobody asks, it is lost silently, so call `get()` even for tasks without a result.

</details>

**2. Transfer.** A program shall show a picture and load the next one in the background. Task or thread?

<details class="answer">
<summary>Answer</summary>

A task with `launch::async`; the picture is the result. Errors while reading arrive with `get()` and can be shown.

</details>

> [!watch] Making it fast with threads before measuring
> For small amounts of work, starting a thread takes longer than the work itself. Measure first ([[LNG-20.08]]), improve the algorithm second, and think about threads third.
