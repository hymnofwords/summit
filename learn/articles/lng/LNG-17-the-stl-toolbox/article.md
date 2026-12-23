## The 60-second version

Which operation will your program repeat most often? **Choose a container that makes that operation cheap.** Then check the largest input. A search that feels instant on ten values can dominate the run when you repeat it a million times.

- Read any `v[i]` in constant time. Inserting or erasing near the front shifts the rest. For many removals use `erase_if` or erase–remove ([[LNG-17.01]]).
- Sort the letters of a word to get a key for anagrams. Comparing two strings may examine every character if their prefixes match ([[LNG-17.02]]).
- A `pair` compares `first`, then `second`. Put the sort key in `first`. Map entries are `pair<const K, V>`, so loop with `auto&` ([[LNG-17.03]]).
- A `set` keeps unique keys in order. A `multiset` allows copies. `erase(x)` removes all copies. To erase one, use `find` and check against `end()` first ([[LNG-17.04]]).
- `m[key]` creates a missing key. Look with `count` or `find`. `unordered_map` is `O(1)` on average and can be attacked, so use a mixing hash or a `map` ([[LNG-17.05]]).
- Use a `stack` for newest first, a `queue` for oldest first and a `priority_queue` for highest priority first. A `deque` also lets you read the middle by index ([[LNG-17.06]]).
- `end()` marks the stop. Never read through it. A vector that reallocates loses all its old iterators. After `erase`, use the returned iterator ([[LNG-17.07]]).
- Use `0LL` for a `long long` sum with `accumulate`. Search sorted vectors with `lower_bound`. To visit every arrangement with `next_permutation`, start sorted ([[LNG-17.08]]).
- Estimate time and memory separately. An array pays for every possible key. A tree stores only the keys you use, with extra space for links ([[LNG-17.09]]).

## Use this when

**You are on Ladder day 65.** Read [[LNG-17.01]] and [[LNG-17.02]]. Then do the vector and string drills, and run the `moves` and `key-cost` programs once.

**You are on Ladder day 66.** Read [[LNG-17.03]] and [[LNG-17.04]], then solve task 01 (`Neighbours of a number`). Focus on `lower_bound`, `upper_bound`, and the case where no neighbour exists.

**You are on Ladder day 67.** Read [[LNG-17.05]], then solve task 02 (`Most common word`). Focus on the tie rule and on `count` against `[]`.

**You are on Ladder day 68.** Read [[LNG-17.06]], then solve task 03 (`Joining ropes`). Focus on the min-heap and on `long long`.

**You are on Ladder day 71.** Read [[LNG-17.07]], [[LNG-17.08]] and [[LNG-17.09]], then solve task 04 (`Window spread`). Focus on erasing one copy from a `multiset`.

**You need the nearest value, or "first at least** `x`**", with changes in between.** Use a `set` and its member `lower_bound`: [[LNG-17.04]].

**You count things whose keys are words or large numbers.** Use `map` or `unordered_map` with `++m[key]`: [[LNG-17.05]].

**You need the smallest item again and again.** Use `priority_queue` with `greater<>`: [[LNG-17.06]].

**The program is right and gets time limit exceeded.** Look for `insert` or `erase` at the front of a vector, a `set` with `10^6` or more operations, and the free `lower_bound` on a set: [[LNG-17.09]].

**Not this article:**
- Sorting with comparators and `stable_sort`: [[LNG-15]].
- Custom comparators, anti-hash traps and more STL traps: [[LNG-18]].
- How heaps and balanced trees work inside: [[DS-04]].
- Ranks and range queries on changing data: [[DS-07]] and [[DS-08]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **How many operations, and what is each worth?** Write the budget next to the limits before coding ([[LNG-17.09]]).
2. **Are the keys small numbers?** Then an array beats every container ([[LNG-17.09]]).
3. **Do you modify the middle of a vector in a loop?** Use `erase(remove(…))`, or build a new vector ([[LNG-17.01]]).
4. **Does a lookup use** `m[key]`**?** It creates the entry. Use `count` or `find` ([[LNG-17.05]]).
5. **Is there a call on a** `set` **or** `map` **that is not a member?** Replace `lower_bound(s.begin(), …)` by `s.lower_bound(…)` ([[LNG-17.04]]).
6. **Can a container be empty at** `top()`, `front()`, `pop()`, `*begin()` **or** `*max_element(…)`**?** Test `empty()` first ([[LNG-17.06]], [[LNG-17.08]]).
7. **Is an iterator or reference kept across an insert, erase or** `push_back`**?** Take it again ([[LNG-17.07]]).
8. **Is the sum or product large?** Start `accumulate` with `0LL`, and keep `long long` fields in pairs ([[LNG-17.08]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Remove every `x` from a vector | `v.erase(remove(v.begin(), v.end(), x), v.end());` |
| Remove by a rule (C++20) | `erase_if(v, [&](int a) { return a % k == 0; });` |
| Sorted copy of a word | `sort(w.begin(), w.end());` |
| Count a character | `count(s.begin(), s.end(), 'a')` |
| Sum without overflow | `accumulate(v.begin(), v.end(), 0LL)` |
| Index of the first `x` | `find(v.begin(), v.end(), x) - v.begin()` |
| Index of the largest | `max_element(v.begin(), v.end()) - v.begin()` |
| First element `≥ x` in a sorted vector | `lower_bound(v.begin(), v.end(), x)` |
| Count copies in a sorted vector | `upper_bound(…, x) - lower_bound(…, x)` |
| First element `≥ x` in a set | `s.lower_bound(x)` (the member) |
| Largest element of a nonempty set | `*s.rbegin()` |
| Remove one copy if present | `auto it = m.find(x); if (it != m.end()) m.erase(it);` |
| Count words | `++m[word];` with `map<string,int>` |
| Look without creating | `m.count(key)` or `m.find(key)` |
| Group by a key | `g[key].push_back(i);` |
| Min-heap | `priority_queue<int, vector<int>, greater<>> pq;` |
| Use and remove the top | `auto x = st.top(); st.pop();` |
| Erase while walking | `it = s.erase(it);` and no `++it` in that branch |
| All orders of `n` items | `iota(…); do { … } while (next_permutation(…));` |

**Numbers to estimate with.** On this build a four-byte `int` in a vector uses one slot. A tree node storing the same key can take about 40 bytes before allocator overhead. A million keys could mean roughly 4 MB or 40 MB. Check the actual memory limit before choosing.

**The three most common bugs.** `m[key]` used as a test. A free `lower_bound` or `find` on a `set`. `top()` on an empty container.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a sorted `set` with `lower_bound` and `upper_bound` (01), counting with a `map` and settling ties (02), a min-heap with `long long` totals (03) and a sliding window in a `multiset` (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-17/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Neighbours of a number

Read `n` and `q` (`1 ≤ n, q ≤ 10^5`), then `n` whole numbers between `1` and `10^9`, the shelf. Then read `q` queries `x`, each between `0` and `10^9`. For each query print two numbers on one line: the largest shelf number that is at most `x`, and the smallest shelf number that is at least `x`. Print `-1` for a side that does not exist. The shelf may contain equal numbers.

**Sample input**

```input
5 4
10 20 20 30 50
5
20
35
60
```

**Sample output**

```output
-1 10
20 20
30 50
50 -1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Put the numbers into a `set`. `s.lower_bound(x)` is the first number that is at least `x`. `s.upper_bound(x)` is the first number greater than `x`, and the element before it is the largest number that is at most `x`. Check `end()` and `begin()` before you read or step back. Use the member functions, not the free ones.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One number, queries below, equal to and above it

```input
1 3
7
6
7
8
```

```output
-1 7
7 7
7 -1
```

**Test 2** — Equal numbers on the shelf

```input
4 2
3 3 3 3
3
4
```

```output
3 3
3 -1
```

**Test 3** — The extremes `1` and `10^9`, and a query of `0`

```input
3 4
1 1000000000 500000000
0
1
999999999
1000000000
```

```output
-1 1
1 1
500000000 1000000000
1000000000 1000000000
```

**Test 4** — Queries between and outside the shelf

```input
6 3
2 4 6 8 10 12
7
1
13
```

```output
6 8
-1 2
12 -1
```

</details>

#### 02 · Most common word

Read `n` (`1 ≤ n ≤ 10^5`), then `n` words of lower-case letters. The total length of all words is at most `10^6`. Print the word that occurs most often, a space, and the number of times it occurs. If several words tie, print the alphabetically smallest.

**Sample input**

```input
7
red blue red green blue red green
```

**Sample output**

```output
red 3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Count with `map<string, int>` and `++count[word]`. A `map` walks its keys in alphabetical order, so the first word that reaches a new maximum is the smallest among the ties, if you update only when the count is strictly larger. With an `unordered_map`, you must write the tie rule yourself.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single word

```input
1
zebra
```

```output
zebra 1
```

**Test 2** — Two words with the same count

```input
4
b a b a
```

```output
a 2
```

**Test 3** — A word that is the prefix of another

```input
5
ab a abc ab a
```

```output
a 2
```

**Test 4** — Four words tie, in a mixed order

```input
8
pear lime fig apple fig apple lime pear
```

```output
apple 2
```

</details>

#### 03 · Joining ropes

Read `n` (`1 ≤ n ≤ 10^5`), then `n` rope lengths, each between `1` and `10^9`. Joining two ropes costs the sum of their lengths and gives one rope. Join all the ropes into one, and print the smallest possible total cost. For a single rope the cost is `0`.

**Sample input**

```input
4
4 1 7 2
```

**Sample output**

```output
24
```

<details class="spoiler">
<summary>Hint for 03</summary>

Always join the two shortest ropes, and put the new rope back. A `priority_queue<long long, vector<long long>, greater<>>` hands out the shortest. The total can reach about `10^15`, so use `long long` everywhere, also for the sums inside the loop.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One rope

```input
1
5
```

```output
0
```

**Test 2** — Two ropes of the largest length

```input
2
1000000000 1000000000
```

```output
2000000000
```

**Test 3** — Five equal ropes

```input
5
1 1 1 1 1
```

```output
12
```

**Test 4** — Six ropes of the largest length, with a total beyond `int`

```input
6
1000000000 1000000000 1000000000 1000000000 1000000000 1000000000
```

```output
16000000000
```

</details>

#### 04 · Window spread

Read `n` and `k` (`1 ≤ k ≤ n ≤ 10^5`), then `n` whole numbers between `−10^9` and `10^9`. For every window of `k` neighbouring numbers, from left to right, print the largest number in the window minus the smallest. Print the `n − k + 1` answers on one line, separated by spaces.

**Sample input**

```input
6 3
4 9 4 1 7 1
```

**Sample output**

```output
5 8 6 6
```

<details class="spoiler">
<summary>Hint for 04</summary>

Keep the numbers of the window in a `multiset`. When the window moves, insert the new number, and erase the number that leaves with `w.erase(w.find(x))`, which removes **one** copy. The answer for a window is `*w.rbegin() - *w.begin()`. Store the numbers as `long long`, and print with `%lld` or `cout`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single number

```input
1 1
5
```

```output
0
```

**Test 2** — Equal numbers everywhere

```input
5 2
3 3 3 3 3
```

```output
0 0 0 0
```

**Test 3** — Equal numbers that enter and leave the window

```input
5 3
1 1 9 1 1
```

```output
8 8 8
```

**Test 4** — The extremes of the range in one window

```input
4 4
-1000000000 1000000000 0 5
```

```output
2000000000
```

</details>
