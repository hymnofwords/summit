## The 60-second version

A reference to a vector element can become invalid even while the vector itself is alive. **Ask which object owns the storage and what could end that object’s lifetime.** After an append that reallocates, look the element up again by index. If you insert or erase before it, the index may change too. For large arrays, budget for all copies that can be alive together.

- `&x` is the address of `x`. Array elements stand side by side, so `a[i]` starts `i * sizeof(element)` bytes after `a[0]` ([[LNG-13.01]]).
- A pointer is an object that stores an address, and it can be empty or moved. A reference is a second name for one object, for life ([[LNG-13.02]]).
- Local variables live on the stack, which is 2 MB with the compiler used here. The elements of a `vector` live on the heap ([[LNG-13.03]]).
- Global arrays start at zero, once. Their size is the largest index plus one. Between tests, reset only what you touched ([[LNG-13.04]]).
- 256 MB holds about 64 million `int` values. A `10^4 × 10^4` table of `int` needs 382 MB and fails ([[LNG-13.05]]).
- A vector that grows moves its elements. Every reference, pointer and iterator into it may be dead afterwards ([[LNG-13.06]]).
- Smart pointers say who deletes an object. In contests, nodes in a `vector` with indices as links do the same job ([[LNG-13.07]]).

## Use this when

**You are on Ladder day 53.** Read [[LNG-13.01]] and [[LNG-13.02]], then solve task 01 (`Jars on a shelf`). Focus on the ampersand in parameter lists and on the order of the assignments.

**You are on Ladder day 54.** Read [[LNG-13.03]], [[LNG-13.04]] and [[LNG-13.05]], then solve tasks 02 (`Will the table fit?`) and 03 (`Badges at the door`). Focus on rounding up, on `long long`, and on the reset between tests.

**You want to go one step further.** Read [[LNG-13.06]] and skim [[LNG-13.07]], then solve task 04 (`Coupling carriages`). It is a linked list without a single pointer.

**Your program stops at once, without output, with exit code** `0xC00000FD` **or "Segmentation fault".** Look for a big local array: [[LNG-13.03]].

**The first test case is right and the later ones are wrong.** Something global was not reset: [[LNG-13.04]].

**The verdict is Memory limit exceeded.** Add up elements times bytes, then pick a remedy: [[LNG-13.05]].

**The answer is right on small inputs and changes on larger ones, and you keep a** `&` **into a vector.** Index again after the `push_back`: [[LNG-13.06]].

**You see** `unique_ptr`, `shared_ptr` **or "use of deleted function".** Look it up in [[LNG-13.07]].

**Not this article:**
- When to pass by value, by reference or by `const` reference: [[LNG-09.02]].
- Scope, shadowing and global counters: [[LNG-09.03]].
- How a vector grows, and what `reserve` does: [[LNG-10.02]].
- How deep recursion can go: [[LNG-16]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Is there a large array inside a function?** Move it out, or use a `vector` ([[LNG-13.03]]).
2. **Is every array at least as long as its largest index plus one?** Ask whether the index is a position or a value ([[LNG-13.04]]).
3. **Are there several test cases?** List all global variables and check where each one is reset ([[LNG-13.04]]).
4. **Does the reset cost more than the test?** Clear only the touched positions, or use a stamp ([[LNG-13.04]]).
5. **Does the sum of all arrays fit the limit?** Multiply elements by bytes, in `long long` ([[LNG-13.05]]).
6. **Does a function change a copy?** Look for a missing `&` in the parameter list or in the range loop ([[LNG-13.02]]).
7. **Is a reference, pointer or iterator kept while its container changes?** Use an index ([[LNG-13.06]]).
8. **Can a pointer be empty?** Test it against `nullptr` before you follow it ([[LNG-13.02]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Change the caller's variable | `void f(int& x)` |
| Read a big object without a copy | `void f(const vector<int>& a)` |
| Change elements in a range loop | `for (auto& x : a)` |
| "The element, or nothing" | return an index, with `-1` for none, or `T*` with `nullptr` |
| Member through a pointer | `p->x` |
| Cell `(r, c)` in a flat table | `a[r * cols + c]` |
| A big array sized by `n` | `vector<int> a(n);` |
| A table indexed by value | global `int cnt[MAXV + 1];` |
| Reset after a test | `for (int v : a) cnt[v] = 0;` |
| No reset at all | store the test number: `last[v] = id;` |
| Megabytes needed | `(count * bytes + 1048575) / 1048576` |
| Use an element, then grow the vector | `int x = a[i]; a.push_back(x);` |
| Remove by condition | `erase_if(v, test);` |
| Linked nodes | `vector<int> value, next;` with `-1` for the end |

**Numbers to remember.** `char` 1 byte, `short` 2, `int` 4, `long long`, `double` and pointers 8, a `vector` handle 24. In 256 MB: 67 million `int`, 33 million `long long`. An `n × n` table of `int` fits up to about `n = 8000`.

**The three most common bugs.** A million-element array declared inside `main`. A global table that still holds the previous test. A reference into a vector used after `push_back`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise references (01), memory arithmetic (02), a global table with a careful reset (03) and a linked list stored in arrays (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-13/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Jars on a shelf

Read `n` and `q` (`3 ≤ n ≤ 1000`, `1 ≤ q ≤ 10^4`), then `n` integers: the contents of the jars `0 … n − 1`. Then read `q` commands, one per line:

- `S i j` swaps the contents of the jars `i` and `j`.
- `R i j k` moves the content of `i` to `j`, the content of `j` to `k`, and the content of `k` to `i`. The three numbers are different.
- `A i x` adds `x` to jar `i`.

All numbers have an absolute value of at most `10^9`. Print the final contents on one line.

**Sample input**

```input
4 3
10 20 30 40
S 0 3
R 0 1 2
A 1 5
```

**Sample output**

```output
30 45 20 10
```

<details class="spoiler">
<summary>Hint for 01</summary>

Write a helper with three reference parameters. Save the value that is overwritten first. Many additions can push a jar past the range of `int`, so store `long long` and pass `long long&`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One rotation that starts at the last jar

```input
3 1
1 2 3
R 2 0 1
```

```output
3 1 2
```

**Test 2** — A sum beyond the range of `int`

```input
3 3
1000000000 1000000000 5
A 0 1000000000
A 0 1000000000
S 0 2
```

```output
5 1000000000 3000000000
```

**Test 3** — Three rotations bring everything back

```input
5 3
1 2 3 4 5
R 0 1 2
R 0 1 2
R 0 1 2
```

```output
1 2 3 4 5
```

**Test 4** — A swap of a jar with itself

```input
3 2
-1 0 7
S 1 1
A 1 -4
```

```output
-1 -4 7
```

</details>

#### 02 · Will the table fit?

Read `q`, then `q` lines with a type name, `rows`, `cols` and `limit`. The type is `char` (1 byte), `short` (2), `int` (4) or `longlong` (8). `rows` and `cols` are between `1` and `10^9`, and `limit` is a number of megabytes. For each line, print the megabytes that a table with `rows × cols` elements needs, rounded up, and then `YES` if that is at most `limit`, otherwise `NO`. One megabyte is `1 048 576` bytes.

**Sample input**

```input
3
int 1000 1000 256
int 10000 10000 256
short 10000 10000 256
```

**Sample output**

```output
4 YES
382 NO
191 YES
```

<details class="spoiler">
<summary>Hint for 02</summary>

The largest case is `10^9 · 10^9 · 8 = 8 · 10^18` bytes, which still fits into a `long long`. Round up with `(bytes + MB - 1) / MB`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Exactly at the limit, and one element above it

```input
2
int 67108864 1 256
int 67108865 1 256
```

```output
256 YES
257 NO
```

**Test 2** — The largest possible table

```input
1
longlong 1000000000 1000000000 1024
```

```output
7629394531250 NO
```

**Test 3** — One byte still needs one megabyte after rounding

```input
2
char 1 1 1
char 1024 1024 1
```

```output
1 YES
1 YES
```

**Test 4** — The limit decides

```input
2
longlong 5000 5000 190
longlong 5000 5000 191
```

```output
191 NO
191 YES
```

</details>

#### 03 · Badges at the door

Read `t`, the number of days. For each day read `n`, then `n` badge numbers between `0` and `1 000 000`. For each day print two numbers: how many different badges were scanned, and how many of those were scanned exactly once. The sum of all `n` is at most `2 · 10^5`, and `t` can be as large as `10^5`.

**Sample input**

```input
2
5
7 3 7 1 3
2
7 3
```

**Sample output**

```output
3 1
2 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use a global `int scans[1'000'001]` and count every badge. In a second loop over the same list, look at each count and set it to `0` at once. A count of `0` then means "already handled", and the table is clean for the next day.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The largest badge number

```input
1
1
1000000
```

```output
1 1
```

**Test 2** — Badge `0`, on several days

```input
3
3
0 0 0
1
0
2
0 1
```

```output
1 0
1 1
2 2
```

**Test 3** — Badges that return on the next day

```input
2
4
5 5 6 6
4
6 5 8 9
```

```output
2 0
4 4
```

**Test 4** — Large numbers twice

```input
2
3
1000000 999999 1000000
2
999999 1000000
```

```output
2 1
2 2
```

</details>

#### 04 · Coupling carriages

A train starts empty. Read `q` (`1 ≤ q ≤ 2 · 10^5`), then `q` commands. `I x y` couples a new carriage `x` directly behind carriage `y`. If `y` is `0`, carriage `x` goes to the front. `D x` uncouples carriage `x`, and the two parts of the train close up. Carriage numbers are between `1` and `200 000`. An inserted carriage is never in the train already, and `y` and the carriage in `D x` always are. Print the train from front to back, or `EMPTY`.

**Sample input**

```input
5
I 4 0
I 7 4
I 2 4
D 4
I 9 7
```

**Sample output**

```output
2 7 9
```

<details class="spoiler">
<summary>Hint for 04</summary>

Keep two arrays, `nxt` and `prv`, indexed by carriage number. Let `0` stand both before the front and after the end. An insertion sets four links, so save the old follower of `y` first. Removing `x` sets two.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — The train becomes empty

```input
2
I 5 0
D 5
```

```output
EMPTY
```

**Test 2** — Remove a carriage whose neighbour in front has changed

```input
4
I 1 0
I 2 0
I 3 2
D 1
```

```output
2 3
```

**Test 3** — A carriage comes back later

```input
6
I 1 0
I 2 1
I 3 2
D 2
D 3
I 2 1
```

```output
1 2
```

**Test 4** — The largest number, and a new front

```input
3
I 200000 0
I 100 200000
I 50 0
```

```output
50 200000 100
```

</details>
