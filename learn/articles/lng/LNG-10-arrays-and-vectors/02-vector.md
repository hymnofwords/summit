---
id: LNG-10.02
title: std::vector: a row that grows
level: L1
hard: false
prereqs: [LNG-10.01]
cues: ["unknown number of items", "push_back", "read until end of input", "vector<int> a(n)", "pass a vector to a function", "size and capacity"]
---
> [!story]
> You are reading numbers until the input ends, and you want to keep only the even ones. How many will there be? You cannot know until you have read them all. It could be none, or every single number.
>
> With a plain array you must choose a size before you start. If the statement says "at most 2·10^5 numbers", you can declare an array of 2·10^5 and keep a counter of how many boxes you have filled. That works, but you are now doing by hand three jobs that the language could do for you: remembering the count, checking that you have room, and passing the count to every function along with the array.
>
> Now imagine 1,000 students, each with a different number of marks, from 1 to 1,000. A 1000 × 1000 table of fixed arrays wastes almost all of its room, and you still have to keep 1,000 separate counters.
>
> What you want is a row of boxes that knows its own length and can grow by one whenever you need it to. C++ has exactly that, called `vector`.

### The picture: moving to a bigger flat

> [!picture] Moving to a flat twice as big whenever yours is full
> You live in a small flat with a fixed number of rooms. Each new piece of furniture needs a room. While you have free rooms, a new piece goes straight into the next one. When the flat is completely full and a new sofa arrives, you rent a flat with twice as many rooms, carry everything across, put the sofa in, and give back the old keys. Moving is hard work, but because each move doubles your space, moves become rarer and rarer.
>
> | In the story | In a vector |
> |---|---|
> | The flat | The block of memory the vector owns |
> | The number of rooms | `capacity()`: how many elements fit before the next move |
> | Rooms with furniture | `size()`: how many elements you have stored |
> | A new piece of furniture | `push_back(x)` |
> | Free rooms: the piece goes straight in | `size() < capacity()`: the element is written into the next box at once |
> | Full flat: rent one twice as big and carry everything | Full block: get a block twice the size, copy every element, free the old block |
> | Your old address stops working after the move | References and iterators into the old block are no longer valid |
> | Moves get rarer as the flat grows | Copies stay below 2 per push on average |
>
> The picture breaks in a few places, listed in "Where the picture breaks".

A second picture helps with one question: why is the average cost of `push_back` small, when some pushes are slow? It is the **piggy bank**, and it appears in the proof below.

### The idea in plain words

A vector is an array that manages itself. It keeps its elements side by side, like an array, so `v[i]` is still a one-step jump. It also remembers how many elements it holds. When you add an element and there is no room left, it quietly moves everything to a block twice as big. Because the block doubles each time, these moves are rare, and on average adding an element costs a small constant amount of work.

### A tiny example by hand

Here is a real `vector<int>` receiving the numbers 1 to 17, one `push_back` at a time. A program printed every row. "Moved to a new block?" is yes when the capacity changed during that push. When the vector moves, it carries across every element it already had, so "elements carried" equals the old size.

{{trace: LNG-10/growth.trace.md}}

Follow the moves:
- Push 1: the empty vector has no block, so it gets one of size 1. Nothing to carry.
- Push 2: the block of 1 is full. A block of 2 is made, and 1 element is carried.
- Push 3: full again. A block of 4, carrying 2.
- Pushes 4: room is free, no move.
- Push 5: a block of 8, carrying 4. Then pushes 6, 7 and 8 are free.
- Push 9: a block of 16, carrying 8. Pushes 10 to 16 are free.
- Push 17: a block of 32, carrying 16.

After 17 pushes, the vector has carried 31 elements in total. The last column shows twice the number of pushes, 34. The carried total stays below it on every row. That is the promise of the proof below.

![Before and after the ninth push_back: size and capacity](img/vector-block.svg)

> [!pause] Quick check
> After push number 12 in the table, how many more `push_back` calls can happen before the next move?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Four. The capacity is 16 and the size is 12, so there are 16 − 12 = 4 free boxes. Pushes 13, 14, 15 and 16 fill them, and push 17 causes the next move.
>
> </details>

### The precise version

A `vector` lives in the `<vector>` header. The type of the elements goes in angle brackets: `vector<int>`, `vector<long long>`, `vector<string>`. Every element has that type.

**Creating a vector.**

| You write | You get |
|---|---|
| `vector<int> v;` | An empty vector, size 0 |
| `vector<int> v(5);` | Five elements, each 0 |
| `vector<int> v(5, -1);` | Five elements, each −1 |
| `vector<int> v = {4, 1, 3};` | Three elements: 4, 1, 3 |
| `vector<int> w = v;` | A full, separate copy of v |

When elements are created without a value, numbers start at 0, `bool` starts at false, and `string` starts empty. This is true wherever the vector is declared, unlike a plain local array.

**Adding and removing at the end.**
- `v.push_back(x)` adds x after the last element. The size grows by 1.
- `v.pop_back()` removes the last element. The size shrinks by 1. The vector must not be empty.
- `v.back()` is the last element and `v.front()` is the first. Both need a non-empty vector.

**Size.**
- `v.size()` is the number of elements.
- `v.empty()` is true when the size is 0. It reads better than `v.size() == 0`.

**Reaching one element.**
- `v[i]` is element i, for 0 ≤ i < size. It is not checked: a wrong i is undefined behaviour, as with arrays.
- `v.at(i)` is the same element, but it checks i first. A wrong i throws an error called `out_of_range`, which stops the program with a message. It is slightly slower, which is why `[]` is the usual choice once the code is correct. [[LNG-10.06]] shows how to get the checks back while you test.

**Changing the size in one go.**
- `v.resize(n)` makes the size exactly n. Extra elements are added as 0, or elements beyond n are removed.
- `v.assign(n, x)` replaces the whole content with n copies of x.
- `v.clear()` removes every element. The size becomes 0.

**Looping.**
- With an index: `for (int i = 0; i < (int)v.size(); i++)`. The `(int)` matters. `size()` returns an unsigned number, which cannot be negative. Comparing it with a signed `int` makes g++ warn, and subtracting from it can wrap around to a huge value ([[LNG-10.06]] shows the disaster).
- With a range-for loop, when you do not need the index:
  - `for (int x : v)` gives you a copy of each element. Changing x does not change v.
  - `for (int& x : v)` gives you the element itself. Writing `x *= 2;` doubles the element inside v.
  - `for (const auto& x : v)` gives you the element itself, read-only, with no copying. This is the best choice for elements that are expensive to copy, such as strings.

**Copying, comparing and passing.** Unlike plain arrays, vectors behave like ordinary values:
- `w = v;` copies every element. Afterwards w and v are separate: changing one does not touch the other.
- `v == w` is true when both have the same size and the same elements in the same order.
- `v < w` compares them like words in a dictionary: the first position where they differ decides, and a vector that runs out first is smaller. So {1, 2} < {1, 3} and {1, 2} < {1, 2, 0}.
- A function can take a vector in three ways:
  - `void f(vector<int> v)` receives a copy. Changes stay inside f. Copying costs time proportional to the size.
  - `void f(vector<int>& v)` receives the original. Changes are seen by the caller.
  - `void f(const vector<int>& v)` receives the original, read-only, with no copy. Use this whenever f only reads.
- A function can return a vector: `vector<int> makeSquares(int n)`. Returning does not copy the elements one by one. The compiler moves the vector out, which costs O(1).

**How push_back grows the block.** The heart of the vector is this rule:

```pseudo
push_back(x):
    if size = capacity
        newCapacity ← 1 if capacity = 0, otherwise 2 × capacity
        make a new block of newCapacity boxes
        copy elements 0 to size − 1 into the new block
        free the old block
    put x in box number size
    size ← size + 1
```

The doubling factor is a choice the library makes. g++'s library doubles, as the trace showed. Another library may use a different factor, such as 1.5. Any fixed factor bigger than 1 keeps the average cost constant. Only the exact numbers change.

> [!booknote] Where the books show the inside of a vector
> *A Tour of C++* [[book:TOUR:ch12.xhtml|§12.2]] shows that a vector object holds three pieces of information: where the block starts, where the used part ends, and where the block ends. On this machine, `sizeof(vector<int>)` is 24 bytes, three addresses of 8 bytes each, whatever the number of elements. The elements themselves live in the separate block. CP4 [[book:CP4-1:85|p. 55 printed]] notes the doubling in a footnote.

### Why push_back is fast on average

**The reason in one breath:** a move that carries k elements can only happen after about k cheap pushes since the previous move, so the expensive moves are paid for by the cheap pushes before them.

**The piggy bank picture.** Suppose every `push_back` drops 3 coins into a piggy bank. Writing the new element costs 1 coin. The other 2 coins are saved. When the block of size k is full and the vector must carry k elements, the bank needs k coins. Since the last move, k / 2 new elements have been pushed (the block went from k / 2 to k), and each saved 2 coins. That is k coins, exactly enough. The bank never goes negative, so the total cost is at most 3 coins per push.

> [!why] The piggy bank in numbers
> Look at push 9 in the trace. The block of 8 is full, so 8 elements must be carried. Since the previous move (at push 5), pushes 5, 6, 7 and 8 each saved 2 coins: 8 coins. Exactly what the move needs.

**The full proof.** Claim: after n pushes into an empty vector that doubles, the total number of elements ever carried is less than 2n.

1. Moves happen only when the size reaches a power of two: the push that finds the size equal to 1, 2, 4, 8, … and the capacity equal to the size. The move carries exactly that many elements.
2. Let 2^k be the largest power of two that is smaller than n. The moves carry 1, 2, 4, …, 2^k elements. A move that carries 2^(k+1) would need a push number bigger than n, so it has not happened.
3. The sum 1 + 2 + 4 + … + 2^k equals 2^(k+1) − 1. This is the "add one and everything doubles" fact: adding 1 to 1 + 2 + 4 gives 8.
4. Since 2^k < n, we get 2^(k+1) < 2n, so the total carried is 2^(k+1) − 1 < 2n.

Each push also writes its own element once, so all n pushes together do less than 3n element writes. Divided by n, that is fewer than 3 per push, whatever n is. This is called **amortised O(1)**: a single push can be slow, but the average over any sequence of pushes is bounded by a constant.

**Check on the trace.** n = 17. The largest power of two below 17 is 16 = 2^4. The moves carried 1 + 2 + 4 + 8 + 16 = 31 elements, and 2^5 − 1 = 31. And 31 < 34 = 2 × 17.

**Why not grow by one box at a time?** Then every push would be a move. Push number k would carry k − 1 elements, and n pushes would carry 0 + 1 + … + (n − 1) = n(n − 1) / 2 elements. For n = 10^5, that is 4,999,950,000 copies, about 50 seconds at 10^8 simple steps per second. With doubling it is fewer than 200,000.

> [!pause] Quick check
> If the block grew by a fixed 1,000 boxes each time instead of doubling, would push_back still be amortised O(1)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. Moves would happen every 1,000 pushes, and the m-th move would carry about 1,000 × m elements. With n pushes there are about n / 1000 moves, carrying in total about 1000 × (1 + 2 + … + n/1000), roughly n² / 2000. That grows like n², so the average per push grows like n. Only growth by a constant factor gives a constant average.
>
> </details>

### What it costs

| Operation | Time |
|---|---|
| `v[i]`, `v.at(i)`, `v.back()`, `v.size()` | O(1) |
| `push_back` | O(1) amortised: usually instant, occasionally O(size) |
| `pop_back` | O(1) |
| `vector<int> v(n)`, `resize(n)`, `assign(n, x)` | O(n) |
| Copy `w = v`, compare `v == w` | O(size) |
| Insert or erase in the middle | O(size), because later elements shift ([[LNG-10.07]]) |

**Memory.** For a `vector<int>`, estimate storage as `sizeof(v) + v.capacity() * sizeof(int)`, plus allocator overhead. A 24-byte vector object and a doubling growth rule are examples from particular implementations. During a move, the old and new storage may both be live.

**Is a vector slower than an array?** Reading `v[i]` compiles to the same address computation as an array. GCP measures a vector as almost as fast as an ordinary array [[book:GCP:73|(p. 59 printed)]]. Stroustrup's advice in *A Tour of C++* is to use `vector` as your default container and measure before deciding otherwise.

**How much room is left?** After `v.reserve(10)`, a three-element vector can take at least seven more pushes without reallocating. The eighth might require a move. Check `v.capacity() - v.size()` for the exact number of free slots. Reserving space can itself move the elements, so take any references you need afterwards.

### The code

**Teaching version: a growing array built by hand.** To see that there is no magic inside `push_back`, here is the doubling rule written with ordinary code. The storage is a block whose size we never change in place. We only ever replace it with a bigger one, exactly as the pseudocode says.

{{code: LNG-10/growvec.teach.cpp region=grow}}

Line by line:
- `block` holds the storage. `used` counts how many boxes hold real values. So `used` plays the role of `size()` and `block.size()` the role of `capacity()`.
- `copies` counts every element carried to a new block. The program checks at the end that `copies` stays at most 2 × (number of commands), so the stress test checks the proof as well as the answers.
- In `pushBack`, the `if` runs only when every box is in use. The new capacity is 1 for an empty vector, otherwise double.
- The `for` loop carries boxes 0 to `used − 1` across. This loop is the expensive part, and it runs rarely.
- `block.swap(bigger)` exchanges the two blocks in O(1). The old block now belongs to `bigger`, which is destroyed at the closing brace, so its memory is freed.
- Finally the new value goes into box `used`, the first free one, and `used` grows by 1.

The full program reads commands such as `push 5`, `pop`, `back`, `size`, `get 2` and `set 2 7`. It was checked against the real `std::vector` on 1,000 random command lists and 3 hand-made ones.

**Contest version: the vector lines you will type every day.** In a contest you use `std::vector` itself. These are the idioms, all in one compiling program:

{{code: LNG-10/vec.contest.cpp region=idioms}}

It prints three lines. The first is `0 1 4 9`: the four squares left after `pop_back` removed 16. The second is the same list backwards. The third is `16 3 8 1`: the removed last element, the size of a after `assign(3, 7)`, the size of b after `resize(8)`, and `1` because c is empty after `clear()`.

### A bigger example: keep the even numbers

**The task.** The input is a list of integers, each between −10^9 and 10^9, and the count is not given. Print how many of them are even, then print the even ones from last to first. If there are none, print 0 and then "none".

**First reading.** Two details matter. The count is unknown, so we read until the input ends. And the order must be reversed, so we must keep the even numbers until the end: the last even number is printed first, and we only know which one is last after reading everything. That rules out printing as we go. We need storage that grows: a vector.

**The key lines.**

{{code: LNG-10/evens.teach.cpp region=collect}}

- `while (std::cin >> x)` reads one number per round. When nothing is left, the read fails and the loop stops. This is how you read "until the end of the input".
- `x % 2 == 0` tests evenness. It also works for negative numbers: in C++, −4 % 2 is 0, and −3 % 2 is −1. That second fact is a trap for the opposite test. Checking oddness with `x % 2 == 1` fails for −3, because the remainder is −1, not 1. The safe habit is to compare the remainder with 0.
- `push_back` grows the vector only when needed.

The printing part converts the size to `int` once, then walks from `count − 1` down to 0. For the input `3 8 -4 7 0 15 22`, the program prints `4` and then `22 0 -4 8`. Zero counts as even, which is easy to forget.

The program was checked against an independent version on 1,000 random inputs and 6 edge cases: a single odd number, a single even number, negative values, all odd, the extreme values ±10^9, and 17 even numbers to force several moves.

### Where the picture breaks

- **A vector never moves to a smaller flat by itself.** After `pop_back` or `clear`, the size shrinks but the capacity stays. The memory is kept for future pushes. (`shrink_to_fit()` asks the vector to give memory back, and it rarely matters in contests.)
- **Free rooms are not yours to use.** In a real flat you may put a chair in any empty room. In a vector, the boxes between size and capacity exist, but reading or writing them with `v[i]` is a bug, exactly like an index past the end of an array. After `v.reserve(10)`, the size is still 0, and `v[0] = 5` is undefined behaviour.
- **Moving is instant for the reader of the code.** A real move takes days and you notice it. A vector moves silently inside `push_back`. The only visible sign is that saved references and iterators stop being valid.
- **The flat holds furniture of any kind.** A vector holds elements of one type only.

### Mistakes and misconceptions

> [!watch] Creating the vector before you know n
> `int n; vector<int> a(n); cin >> n;` builds the vector while n is still garbage, often 0 or a huge number. Smallest breaking input: n = 3. The vector may have size 0, and `a[0]` is out of range. Read n first, then create the vector.

> [!watch] Mixing a sized vector with push_back
> `vector<int> a(n); for (int i = 0; i < n; i++) { int x; cin >> x; a.push_back(x); }` ends with 2n elements: n zeros, then the n values. Smallest breaking input: n = 1 and value 5 gives {0, 5}. Either create it empty and push, or create it sized and assign `a[i]`.

> [!watch] Indexing into reserved but unused space
> `v.reserve(5); v[0] = 7;` writes into a box that is not part of the vector. The size is still 0. With the checking build (`-D_GLIBCXX_DEBUG`), this stops the program with "attempt to subscript container with out-of-bounds index 0". Without it, the program may appear to work. Use `push_back` or `resize`.

> [!watch] Passing a big vector by value in a loop
> `bool contains(vector<int> v, int x)` copies v on every call. Called 10^5 times on a vector of 10^5 elements, that is 10^10 element copies: a certain time limit exceeded. Smallest breaking case: any test with large n and many calls. Write `const vector<int>& v`.

> [!watch] Keeping a reference across push_back
> `int& first = v[0]; v.push_back(9); cout << first;` reads from the old, freed block if the push caused a move. The same goes for iterators: with the checking build, using one after a move stops with "attempt to dereference a singular iterator". Smallest breaking input: a vector of 4 elements with capacity 4. Look the element up again after the push instead of keeping a reference.

> [!watch] Expecting range-for to change the vector
> `for (int x : v) x *= 2;` doubles a copy and throws it away. v is unchanged. Smallest breaking input: v = {1}. Use `for (int& x : v)`.

> [!watch] Subtracting from size()
> `for (int i = 0; i < v.size() - 1; i++)` looks harmless. On an empty vector, `v.size() - 1` is not −1: size() is unsigned, so it wraps around to 18,446,744,073,709,551,615, and the loop runs off the end. g++ also warns about comparing signed and unsigned. Smallest breaking input: an empty vector. Write `int n = (int)v.size();` first, then use `n - 1`.

### Check yourself

**Capacity and the first seat** Start with an empty vector of integers. Call reserve(4), then push_back(9). Which indices exist now?

<details class="answer">
<summary>Show the reasoning</summary>

Only index 0. Reserving room does not create elements. Replace reserve(4) with resize(4) and try again from empty. Four zeroes already exist before the push, so 9 lands at index 4. Ask whether you need room for four future values or four values you can overwrite today.

</details>

**1. Predict the output.**
`vector<int> v = {5, 6}; v.push_back(7); v.pop_back(); v.push_back(8); cout << v.size() << ' ' << v.back();`

<details class="answer">
<summary>Answer</summary>

`3 8`. After the push, v is {5, 6, 7}. pop_back removes 7, giving {5, 6}. The next push gives {5, 6, 8}. The size is 3 and the last element is 8.

</details>

**2. Find the bug.**
`vector<long long> best; best.reserve(n); for (int i = 0; i < n; i++) cin >> best[i];`

<details class="answer">
<summary>Answer</summary>

`reserve` gives capacity but not size. The size is still 0, so every `best[i]` is out of range. Use `vector<long long> best(n);` and keep the loop, or keep `reserve` and read into a temporary that you push_back.

</details>

**3. True or false, with a reason.**
After `vector<int> w = v; w[0] = 100;`, the value of `v[0]` is 100.

<details class="answer">
<summary>Answer</summary>

False. `w = v` copies every element into a separate block. Changing w afterwards does not affect v. (With a plain array, `w = v` would not even compile.)

</details>

**4. Compute by hand.**
Starting from an empty vector with g++'s doubling, how many elements in total have been carried to new blocks after 40 push_backs? What is the capacity at the end?

<details class="answer">
<summary>Answer</summary>

Moves happen at pushes 2, 3, 5, 9, 17 and 33, carrying 1, 2, 4, 8, 16 and 32 elements. The total is 63, which is less than 2 × 40 = 80, as the proof promises. The last move made a block of 64, so the capacity is 64.

</details>

**5. What changes if …**
the function `void addOne(vector<int> v) { for (int& x : v) x++; }` is called on a vector, and then the vector is printed?

<details class="answer">
<summary>Answer</summary>

Nothing changes in the caller's vector. The parameter is a copy, so the loop increments the copy, which disappears when the function ends. To change the caller's vector, take `vector<int>& v`.

</details>

**6. Explain it back.**
In three sentences, explain why a `push_back` that copies 1,000,000 elements does not make "push_back is O(1) on average" false.

<details class="answer">
<summary>Answer</summary>

That expensive push happens only when the block of 1,000,000 is full. Since the previous move, about 500,000 cheap pushes happened, and together they did very little work. Spread over all pushes, the total copying stays under twice the number of pushes, so the average is a constant.

</details>

### Variants and next steps

- **Other element types.** `vector<long long>`, `vector<string>`, `vector<pair<int, int>>` all work the same way.
- **A packed vector behaves differently.** A `vector<bool>` can pack several flags into one byte. To change a single bit, the library gives you a small object that acts like a reference. On common implementations `for (auto& b : flags)` fails because that object is temporary. Use an index loop, or `vector<char>` when you need ordinary references.
- **A vector of vectors** gives rows of different lengths, such as each student's marks: [[LNG-10.05]].
- **Inserting and erasing in the middle** uses iterators: [[LNG-10.07]].
- **Strings** are close cousins of `vector<char>` with extra tools for text. The strings article (LNG-11) covers them.
