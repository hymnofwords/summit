---
id: DS-01.02
title: "map for big values"
level: L2
hard: false
prereqs: [DS-01.01]
cues: ["map", "unordered_map", "count with a map", "values up to 10^9", "values up to 10^18", "string keys", "word frequency", "operator[] inserts", "find vs operator[]", "count() on a map", "sorted keys", "map iteration order", "coordinate compression", "reserve", "hash table", "reading without inserting", "memory per entry"]
---

### When there are too many possible values

A service logs 200,000 requests. Each request carries an account number between 1 and 10¹⁸. You must answer queries of the form "how many requests came from account `v`?". The frequency array of [[DS-01.01]] would need 10¹⁸ slots, which no computer has. Yet the log holds only 200,000 numbers, so at most 200,000 slots would ever be used.

A **map** keeps exactly those slots. It stores **key–value pairs**, and a pair exists only for keys that you have actually met. For counting, the key is the value from the input, and the value is how many times you have seen it. You use the map as if it were an array whose index can be any number, or any string.

C++ has two maps. `map` keeps its keys sorted and costs `O(log n)` per operation. `unordered_map` uses hashing, costs `O(1)` on average, and keeps no order. The book of Laaksonen describes them as a generalised array, and that is the right way to think of them: the same `cnt[x]++` as before, with no limit on `x`.

This section teaches how to count with a map, how to **read** from one without changing it (a classic trap), how to use the sorted order, and when to replace the map by **coordinate compression**, which turns big values into small ranks so that an array works again.

> [!picture]
> **Everyday picture: a visitor logbook that grows only when someone signs.** A lodge has two ways to record visitors. The first way is a huge wall of numbered pigeonholes, one for every possible visitor number, almost all of them empty. The second is a logbook: a line is added the first time a visitor arrives, and after that only the count on that line goes up. Index tabs keep the lines in order of visitor number. The logbook is the map.
>
> | In the lodge | In the program |
> |---|---|
> | the visitor number | the key |
> | the tally on that visitor's line | the value, `cnt[key]` |
> | the wall of pigeonholes | an array of size 10¹⁸ |
> | a new line for a first-time visitor | the entry `operator[]` creates |
> | looking someone up without signing them in | `find` or `count` |
> | the tabs in sorted order | the ordered walk of a `map` |
> | lines in the book | `size()`, one per visitor met |

![Left: an array with one slot for every possible id up to 10 to the 18, almost all empty. Right: a logbook sorted by id with four lines for the ids 5, 17, 4000000000000 and 999999999999999999 with counts 1, 2, 3 and 1. A note says that reading a missing id with square brackets adds a blank line, while find only looks.](img/logbook.svg)

### The idea in plain words

**Count with a map.** Declare `map<long long, int> cnt;` and write `++cnt[x]` for each element. If `x` is new, the map first creates the entry `x → 0`, and then the increment makes it 1. After the loop, `cnt.size()` is the number of different keys, and each entry holds a count.

**Reading.** To ask how often a key appears without changing the map, use `cnt.find(x)`, which returns an iterator, or `cnt.count(x)`, which returns 0 or 1 for a map. The expression `cnt[x]` also gives the number, but if `x` is absent, it **inserts** `x → 0`. A query loop that uses `cnt[x]` makes the map grow, and a later walk over the map shows entries that never came from the input.

**Order.** In a `map`, keys come out in increasing order when you walk from `begin()` to `end()`. The smallest key is `begin()->first`, and the largest is `rbegin()->first`. A `lower_bound(x)` on a `map` jumps to the first key not less than `x` in `O(log n)`. An `unordered_map` gives none of this: its order is unspecified and can change after insertions.

**Hash or tree?** For a table of counts, `unordered_map` offers average constant-time lookup and insertion with fixed-size integer keys. A single operation can take linear time if many keys collide ([[LNG-18.06]]). A `map` provides logarithmic key comparisons and ordered iteration. Choose it when you need sorted output or a predictable bound.

**Compression.** When you need only the relative order or the counts of the keys, you can replace each value by its **rank**: sort the distinct values, and give each value its position in that list. Then a plain array of size "number of distinct values" counts everything, in `O(1)` per step after the `O(n log n)` sort. This is often faster than a map, and it gives the sorted order for free.

**String keys.** `map<string, int>` counts words in the same way. A comparison of two strings costs up to their length, so an operation costs `O(L log n)` for words of length `L`.

### The precise version

A map-based counter, written once for any key type:

{{code: DS-01/bigmap.cpp region=count-with-map}}

Reading without inserting, and the version that inserts by accident:

{{code: DS-01/bigmap.cpp region=lookup-without-insert}}

Both return the right number. The second also adds the missing key to the map, which changes `cnt.size()` and every later walk.

The sorted order:

{{code: DS-01/bigmap.cpp region=ordered-walk}}

`sortedEntries` copies the entries in key order. `elementsAtMost` walks from the smallest key and stops after `x`; it costs one step per key it passes, so it suits a few queries only. For many queries, prepare running totals over the sorted keys and answer each by a binary search.

Compression, the alternative to a map:

{{code: DS-01/bigmap.cpp region=compress}}

The vector `values` holds each different value once, in increasing order, and `rank[i]` is the position of `a[i]` in it. The counters then live in an array of `values.size()` slots.

And the hashed counter:

{{code: DS-01/bigmap.cpp region=hash-count}}

`reserve` prepares enough buckets for all keys, so the table does not rehash while it grows.

{{trace: DS-01/bigmap.trace.md}}

The first table counts the words `pear`, `fig`, `apple`, `fig`, `kiwi`, `pear`, `fig`, and prints them in alphabetical order. The second table has ids from 5 to about 10¹⁸ in order. The line after it shows the trap: four queries with `find` leave the map at 4 entries, while the same four queries with `operator[]` leave it at 7. The rank table maps the seven ids to the ranks 0 to 3. The last two lines show that the map, the hash map and the compressed array agree on 300 random lists, and that the map holds 4 entries where an array would need 10¹⁸ slots.

### Example 1 · Counting words

A text has the words `pear fig apple fig kiwi pear fig`. How often does each word appear, in alphabetical order?

With `map<string, int>`, the loop `++cnt[word]` gives `apple 1`, `fig 3`, `kiwi 1`, `pear 2`. Because the map is sorted, a plain walk prints them in alphabetical order, and no separate sort is needed. If only the total count of different words is asked, it is `cnt.size()`, which is 4.

A hash map gives the same counts but a random order. To print in order, you would copy the pairs into a vector and sort it, which costs `O(k log k)` for `k` different words. For a text with a few thousand different words, the choice makes no difference. For a few million, the hash map is usually faster on the counting and then pays for the sort.

For words, the keys are compared character by character. If the words are very long (say 10⁵ characters) and there are many of them, a single comparison is expensive. Such problems are about hashing or tries, which come later. In ordinary contest sizes, the product of the word length and the number of words is bounded by the input size, and the map handles it.

### Example 2 · Queries on large ids

The ids are `4000000000000, 17, 4000000000000, 999999999999999999, 17, 4000000000000, 5`. Queries ask how many times 17, 4·10¹², 18 and 5 occur.

Build the map: `5 → 1`, `17 → 2`, `4·10¹² → 3`, `999999999999999999 → 1`. Four entries in total. For each query, `find` gives 2, 3, 0 and 1. The answer for 18 is 0, with no entry made.

Suppose instead that the loop used `cnt[q]`. The queries for 1, 2 and 3 in the trace would add three zero entries, and the map would grow from 4 to 7 entries. That harms two ways. The memory grows by one entry per distinct missing query, up to the number of queries. And any later code that walks the map, or that uses `cnt.size()` as "number of different ids", now sees ids that never arrived. The rule is simple: **use** `[]` **when you mean to change, and** `find` **or** `count` **when you only want to know**.

An alternative uses a sorted vector. Sort the ids once, and answer each query with `equal_range`, whose width is the count. The cost is `O(n log n + q log n)`, with the same running time as the map but a smaller memory footprint, because a vector has no per-entry overhead. The solutions in the stress suite use both ways and agree with a plain scan on every test.

### Example 3 · Compress, then count with an array

The same ids can be compressed. Sorting the distinct values gives `5, 17, 4·10¹², 999999999999999999`, so their ranks are 0, 1, 2 and 3. The id `4·10¹²` becomes 2 wherever it appears. Now a four-slot array counts: `cnt[0] = 1`, `cnt[1] = 2`, `cnt[2] = 3`, `cnt[3] = 1`. A query for an id finds its rank with `lower_bound` (and checks that the value found equals the id), and reads the array.

Why bother? Once the values have ranks, everything from [[DS-01.01]] applies again: running totals of the counters, counts of counts, scans for the mode. With ranks you can ask "how many ids are at most `x`" as one `lower_bound` plus one array read, if you keep running totals. The test in the program checks that the array counters and the map counts agree for every id on 300 random lists.

Compression has one price: it needs all the values **before** you start counting, so it is an **offline** method. If the values arrive online and later values depend on earlier answers, use a map.

> [!why]
> **Why a map handles any key.** A `map` is built on a search tree, which needs only one thing from a key: a way to say which of two keys is smaller. Numbers, strings, pairs and tuples all have that. An `unordered_map` needs a different thing: a hash function that turns a key into a bucket number, and an equality test. Both structures store only the keys that were inserted, so their memory depends on the number of different keys met, not on how big the key range is.

### What it costs

| Operation | `map` | `unordered_map` | sorted vector |
|---|---|---|---|
| add or increment one key | `O(log n)` | `O(1)` average | not suited to changes |
| look up one key | `O(log n)` | `O(1)` average | `O(log n)` by binary search |
| walk all keys in order | `O(n)` | not ordered | `O(n)` |
| smallest and largest key | `O(1)` | `O(n)` | `O(1)` |
| first key not below `x` | `O(log n)` | not available | `O(log n)` |
| memory per entry | about 40 to 50 bytes | about 30 to 50 bytes | 8 bytes for a `long long` |
| worst case | `O(log n)` | `O(n)` per operation | `O(log n)` |

For `n = 2 · 10⁵`, the number `n log₂ n` is about 3.5 million steps, so a `map` handles the whole log in a fraction of a second. A `map` of 2 · 10⁵ entries takes roughly 10 MB. These per-entry sizes are typical for a 64-bit system, and they vary a little between libraries.

Compare the three ways to count 10⁶ values below 10¹⁸: a `map` takes about `10⁶ · 20` steps and 50 MB, a hash map `10⁶` steps and 40 MB on a good day, and a compressed array about `10⁶ · 20` steps for the sort and only 8 MB for the sorted vector plus 4 MB for the counters.

### Where the picture breaks

- **A logbook has one reader.** In a program, a read through `[]` is also a write. Nothing like that happens with a paper book.
- **Lines never disappear.** A map entry stays after its count falls to zero, unless you `erase` it. A count of zero is not the same as an absent key, and `size()` still counts it.
- **Tabs keep the book sorted.** That is true for `map` only. A hash map has no tabs, and its order can differ between runs and compilers.
- **Writing a line is free.** In a program, each insertion allocates memory, and a million small allocations are slower than a million array writes.
- **A visitor number is a plain number.** Keys such as `pair<int,int>` or `string` need comparison or hashing. A pair works in `map` without extra code, but not in `unordered_map`.

### Common mistakes

> [!watch]
> **Reading with** `[]` **in a query loop.** Symptom: memory grows, `size()` is wrong, or a walk shows ghost keys. Cause: `operator[]` inserts a missing key. Fix: use `find` or `count`, or take the map by `const` reference, which does not compile with `[]`.

> [!watch]
> **Using an array for values up to 10⁹.** Symptom: a memory limit error or a crash at the start. Cause: 4 GB of counters. Fix: map the values, or compress them.

> [!watch]
> **Trusting the order of an** `unordered_map`. Symptom: output that differs from the sample, or between machines. Cause: the order is unspecified. Fix: use `map`, or copy the pairs into a vector and sort.

> [!watch]
> **Changing a map while walking it.** Symptom: a crash or skipped entries after `erase`. Cause: an erased iterator is invalid. Fix: use `it = cnt.erase(it)` and advance only when you did not erase.

> [!watch]
> **Using** `map<int,int>` **for keys up to 10¹⁸.** Symptom: wrong counts, because big values were cut to 32 bits. Cause: the key type is too small. Fix: `map<long long, int>`.

> [!watch]
> **Using a hash map without** `reserve` **on a hot loop.** Symptom: slow runs that vary a lot. Cause: repeated rehashing as the table grows. Fix: `cnt.reserve(2 * n)` before the loop, or switch to a sorted vector.

> [!watch] **Losing the way back from rank to value.** Symptom: the output contains 0, 1, 2 instead of the ids. Cause: after compression, the counters know only ranks. Fix: keep the sorted list of different values: the id of rank `r` is `values[r]`. Translate back when printing.


### Check yourself

1. **Q1:** A map holds three keys. Neither 5 nor 6 is present. After evaluating `if (cnt[5] > 0 && cnt[6] > 0)`, what is `cnt.size()`? What if you evaluate both lookups in separate statements?

<details class="answer">
<summary>Show answer</summary>

The condition leaves four keys. Reading `cnt[5]` inserts a zero. The first comparison is false, so `&&` skips the second lookup. With separate statements, both lookups run and the map grows to five keys. Use `find` when testing should leave the table unchanged.

</details>

2. **Q2:** Values go up to 5 · 10⁶ and `n = 10⁵`. Array, map or compression?

<details class="answer">
<summary>Show answer</summary>

An array of 5 · 10⁶ `int` counters takes 20 MB and one pass to build, so the array is fine and fastest. A map would also work, at `O(n log n)`.

</details>

3. **Q3:** The ids `40, 10, 40, 30, 10, 40` are compressed. What are the ranks, in order, and the counter array?

<details class="answer">
<summary>Show answer</summary>

The sorted distinct values are 10, 30 and 40, so the ranks are 2, 0, 2, 1, 0, 2. The counters for ranks 0, 1 and 2 are 2, 1 and 3.

</details>

4. **Q4:** You want the id that appears most often among 10⁶ ids up to 10¹⁸, smallest id on a tie. Outline a method.

<details class="answer">
<summary>Show answer</summary>

Count with a `map<long long,int>`, then walk the map from the smallest key and keep an answer that changes only on a strictly larger count. Or sort the ids and scan runs of equal values in the same way. Either way the time is `O(n log n)`.

</details>

5. **Q5:** Why can an `unordered_map` be slow on some tests even though its average cost is `O(1)`?

<details class="answer">
<summary>Show answer</summary>

If many keys fall into the same bucket, each operation scans a long chain, up to `O(n)`. Test data can be built to produce such collisions for the default hash. A `map`, or a custom hash, avoids it.

</details>

6. **Q6:** You look up `x` in the sorted list of different values with `lower_bound`. How do you notice that `x` does not occur at all?

<details class="answer">
<summary>Answer</summary>

The iterator is `end()`, or it points to another value. So test `it != end && *it == x`. Without the test you would use the rank of the next larger value.

</details>

### Variants and extensions

- `multimap` **and** `multiset`. They keep several entries for one key. For counting, a `map` with counters is simpler and smaller.
- **A map of vectors.** `map<K, vector<int>>` groups positions by key, which is the topic of [[DS-01.04]].
- **A map from pairs.** `map<pair<int,int>, int>` counts points on a grid with huge coordinates ([[LNG-18.03]]).
- **Erasing at zero.** For a dynamic multiset of values, decrement the count, and erase the key when it reaches 0, so `size()` stays honest.
- **A sorted vector of pairs.** Sort and group, then answer by binary search. It has the smallest memory and the best cache behaviour.
- `lower_bound` **on a map.** `cnt.lower_bound(x)` finds the first key not below `x`, which answers "next larger id".

### What to practise next

- **Drill 1:** by hand, count the words of a short sentence in a `map`, and list the contents in the order the map would print them.
- **Drill 2:** write the query loop twice, once with `[]` and once with `find`. Print `size()` after the queries and explain the difference.
- **Drill 3:** write a `compress` function, and test it against a map-based counter on 500 random lists with values up to 10¹⁸ ([[CON-03.07]]).

### Quick recap

- A map stores a pair only for keys that appeared, so it suits keys too big for an array.
- `++cnt[x]` creates `x` with 0 if needed. `cnt[x]` on a missing key **inserts** it; `find` and `count` only look.
- `map` keeps keys sorted and costs `O(log n)`; `unordered_map` costs `O(1)` on average and has no order, with a worst case of `O(n)`.
- Compression replaces big values by ranks so an array can count them again. It is offline.
- The key type must be big enough: use `long long` for values up to 10¹⁸.
- Prefer a `map` or a sorted vector when anti-hash tests are possible.
