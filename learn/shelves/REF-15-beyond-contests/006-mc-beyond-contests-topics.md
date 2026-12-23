---
id: REF-15.006
title: "Modern C beyond contests: threads, signals, jumps, macros and malloc"
level: L8
book: MC
pages: [1, 1]
---

> [!pause] Not needed for contests
> Everything here is about C, not C++. You need it when you read old libraries, program small devices or talk to the operating system. The basics of C stand in [[REF-02.001]] to [[REF-02.004]].

*Modern C* ends with the parts of the language in which a program no longer runs in one straight line. Someone interrupts it, several threads run at once, or a jump leaves ten functions at a stroke.

> [!picture] A workshop with interruptions
> Normally you finish one job after the other. These features break that order.
>
> | Workshop | C |
> |---|---|
> | A colleague works at the same bench | Thread |
> | The key to the only saw | Mutex |
> | Someone rings the bell while you are measuring | Signal |
> | Fire alarm: everyone drops everything and meets outside | `longjmp` |
> | The store room and its list | `malloc` and `free` |

### Threads and locks

A thread is a second course through the same program with the same memory. In C: `thrd_create(&t, f, arg)` starts one, `thrd_join(t, &result)` waits for it. The header is `<threads.h>`, and not every system has it.

**What goes wrong.** `counter = counter + 1` consists of three steps: read, add, write. Two threads can both read 5 and both write 6. We let four threads each add 1 five million times to a normal shared variable. Instead of 20,000,000 we got 5,067,195, then 5,510,225, then 8,285,975. A different wrong number each time: that is what a **race** looks like.

**A lock (mutex)** lets one thread at a time through: `mtx_lock(&m); counter++; mtx_unlock(&m);`. If two threads each hold one lock and wait for the other's, both wait for ever: a **deadlock**. The simple cure: all threads take the locks in the same order.

**Waiting for something.** With a condition variable a thread sleeps until another wakes it: `while (!ready) cnd_wait(&c, &m);`. The `while` is needed, because a thread may wake up without a reason.

### Atomics

`_Atomic int counter;` makes each access indivisible. `counter++` is then right without a lock. In our test the four threads reached exactly 20,000,000, but needed about 200 ms instead of 1 to 2 ms. The memory line with the number travels from core to core. Better: each thread counts in its own variable, and in the end you add four numbers. That was right **and** took 1 to 2 ms.

The basic tool behind many lock-free methods is **compare and exchange**: "if the value is still 5, make it 9, otherwise tell me the new value". `atomic_compare_exchange_strong(&x, &expected, 9)` returns true on success. You repeat until it works.

Atomics also order other memory. One thread writes data and then sets an atomic flag. Whoever sees the flag also sees the data. Without the atomic, compiler and processor may swap the two writes.

### Signals

The operating system knocks: Ctrl+C sends `SIGINT`, a wrong memory access `SIGSEGV`. With `signal(SIGINT, handler)` you set your own function. It can run **between any two machine instructions**. So it may do hardly anything: no `printf`, no `malloc`, because the interrupted program could be inside just those functions. The safe pattern:

```pseudo
global: volatile sig_atomic_t stop = 0
handler: stop = 1
main loop: while stop == 0: do a small piece of work
afterwards: tidy up and save
```

### Long jumps

`setjmp(env)` marks a place and returns 0. `longjmp(env, 7)`, even many calls deeper, jumps back there, and `setjmp` returns a second time, now with 7. All functions in between are gone without a goodbye.

**Worked example.** `main` calls `setjmp`, prints "start" and calls `deep(3)`, which calls itself down to 0 and then jumps. Output: `start`, then `back 7`. The four calls of `deep` never return normally.

The dangers: memory from `malloc` in the skipped functions is never freed. Local variables of `main` that changed after `setjmp` have unknown values, unless they are `volatile`. In C++ never use it: destructors would be skipped. Use exceptions there.

### Functions with any number of arguments

`int sum(int n, ...)` reads its extra arguments with `va_start`, `va_arg(a, int)` and `va_end`. `sum(3, 4, 5, 6)` gives 15. The function does **not** know how many there are, nor of which type. That is why `printf` needs its format text, and why a wrong `%d` reads rubbish.

**Macros with variable arguments.** `#define LOG(fmt, ...) printf("[%d] " fmt "\n", __LINE__ __VA_OPT__(,) __VA_ARGS__)`. `LOG("n=%d", 5)` on line 19 prints `[19] n=5`. `__VA_OPT__(,)` puts in the comma only if arguments follow, so `LOG("hi")` works too. It exists since C23.

**Choosing by type.** `_Generic(x, int: "int", double: "double", default: "other")` picks one branch at compile time. A surprise: for `'a'` the answer is `int`, because in C a character constant is an `int`. In C++ it is a `char`. The header `<tgmath.h>` uses this so that `sqrt` of a `float` calls `sqrtf`: `sizeof sqrt(f)` is 4 for a `float f` and 8 for a `double`.

### What malloc does behind the counter

`malloc(n)` asks a library for `n` bytes. The library fetches large blocks from the system and cuts them up.

- **Header.** Each piece needs a note about its size, so that `free(p)` knows how much comes back. Many small pieces waste memory: a request for 1 byte often takes 16 or 32.
- **Alignment.** The address must suit every type, so it is usually a multiple of 16.
- **Free lists.** Returned pieces wait in lists sorted by size. The next request of the same size is quick.
- **Fragmentation.** 100 MB can be free in total, and still no piece of 1 MB in a row.
- **Large requests** go straight to the system and return there at once.

`realloc` grows a piece, and if there is no room behind it, moves everything. **The old pointer is then invalid.** So write `q = realloc(p, 2n)`, check `q`, and only then `p = q`. With `p = realloc(p, …)` you lose the old memory if it fails.

Four classic mistakes: using after `free`, freeing twice, never freeing, writing past the end. The checking build finds them ([[LNG-01.05]]).

**In a contest** you avoid all this by taking one large array and handing out the next free index: the "pool" that many tree programs use. That is an allocator too, the simplest one: it only counts up.

**1. Understanding.** Why may a signal handler not call `malloc`?

<details class="answer">
<summary>Answer</summary>

The signal can arrive while the main program is in the middle of `malloc`, with its lists half changed. A second call finds a broken state, or waits for a lock that will never be released.

</details>

**2. Transfer.** Two threads move money between two accounts, each account with its own lock. Thread 1 takes A then B, thread 2 takes B then A. What can happen and what helps?

<details class="answer">
<summary>Answer</summary>

Each holds one lock and waits for the other: deadlock. Always lock the account with the smaller number first.

</details>

> [!watch] "It ran correctly a hundred times"
> With races that means little. Our test program gives the right result if the threads happen to run one after the other. With small counts they did. Look for shared writable data, not for failed runs.
