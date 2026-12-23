---
id: LNG-17.05
title: "map/unordered_map"
level: L1
hard: false
prereqs: [LNG-17.04]
cues: ["map", "unordered_map", "operator[]", "find", "count", "at", "erase", "frequency count", "group by key", "hash", "bucket", "anti-hash", "custom hash", "ordered dictionary", "default value"]
---

### An array whose index can be a word

You have a list of words, and you want to know how often each word appears. If the words were numbers from `0` to `999`, you would take an array of size 1000, and add one at the place of each number. For words, there is no such place. There are far too many possible words, and a word is not a number.

A **map** is an array that does not care about its indices. You may use a string, a number as large as `10^18`, a pair of numbers, anything that can be compared. You write `count["apple"]++` the way you would write `count[3]++`, and the container makes the place for the key when needed. This is the most convenient structure in the library, and it has a high price in speed and in memory. This section shows how to use it, which of the two kinds to pick, and which traps it sets.

> [!picture]
> **Everyday picture: two ways to look up a name.** A **phone book** keeps names in alphabetical order. To find a name, you open the book near the middle, see if the name is before or after, and halve the search: a few steps for a thousand names. You can also ask for "the first name after *Miller*" or read the book in order. A **coat check** works differently. The attendant takes your name, does a quick calculation on it, and goes straight to the numbered hook for the result. No searching, but there is no order on the hooks. Two names can lead to the same hook, and then the attendant has to look through the coats on that hook.
>
> | In the picture | In C++ |
> |---|---|
> | The phone book, sorted | `map<K, V>`: a balanced tree, keys in order |
> | Opening near the middle, halving the search | `O(log n)` per operation |
> | "The first name after Miller" | `m.lower_bound(key)` |
> | The coat check | `unordered_map<K, V>`: a hash table |
> | The calculation that turns a name into a hook | the **hash function** |
> | A hook | a **bucket** |
> | Two names on the same hook | a **collision** |
> | An attendant who checks the coats on a hook one by one | the chain in a bucket, which costs time when it is long |

![A map as a sorted tree; an unordered_map as numbered buckets with chains](img/lookup.svg)

### The idea in plain words

A `map<K, V>` stores **key–value pairs**. Each key appears once. The value is any type you like. The map offers:

- `m[key]`: the value for the key. If there is none, the map **creates it**, with the default value (`0` for numbers, the empty string, the empty vector), and returns it.
- `m.find(key)`: an iterator to the entry, or `m.end()` if there is none. It never creates anything.
- `m.count(key)`: `1` if the key is there, `0` if not. It never creates anything.
- `m.at(key)`: the value, or an exception if the key is missing.
- `m.erase(key)`: removes the entry.
- `m.size()`: the number of entries.

The ordered `map` keeps its keys sorted, so a walk gives them in order, and it has `lower_bound` and `upper_bound` like a set. The `unordered_map` has the same operations and no order, and it works in `O(1)` on average.

### The precise version

{{code: LNG-17/snippets.cpp region=map-ops}}

The first loop reads the words `b a b c b`. For each word, `++m[w]` does three things: finds the key (creating it with `0` if it is new), and adds one. After the loop, `m["b"]` is `3`, `m["a"]` is `1` and `m["c"]` is `1`, so `m.size()` is `3`.

The next lines show the difference between `[]` and `count`. Asking `m.count("zzz")` returns `0` and leaves the size at `3`. Reading `m["zzz"]` would have **added** an entry with value `0`, and the size would be `4`. This is why a lookup should use `count` or `find`:

```text
if (m.count(key)) { /* the key is there */ }
auto it = m.find(key);
if (it != m.end()) { cout << it->second; }
```

`m.begin()->first` is the smallest key and `m.rbegin()->first` the largest, because the map is sorted. `m.erase("a")` removes an entry.

The entries are pairs ([[LNG-17.03]]): `it->first` is the key, `it->second` the value. A loop `for (auto& [key, value] : m)` walks in key order.

The costs:

| Operation | `map` | `unordered_map` |
|---|---|---|
| `m[key]`, `find`, `count`, `erase` | `O(log n)` | `O(1)` on average, `O(n)` at worst |
| `lower_bound`, `upper_bound`, `prev`, `begin()->first` | `O(log n)` | not available |
| walk through all entries | `O(n)`, in key order | `O(n)`, in no fixed order |
| memory per entry | about 40 bytes for `int`/`int` | about 43 bytes, bucket array included |

### Example 1: the most common word

You read `n` words and must print the word that occurs most often. If two words tie, print the smaller. Count with a map, then scan the entries for the best:

```text
map<string, int> count;
for (int i = 0; i < n; ++i) { string w; cin >> w; ++count[w]; }
string best; int most = 0;
for (auto& [word, c] : count) if (c > most) { most = c; best = word; }
```

Because the map walks in alphabetical order, the first word that reaches a new maximum is the smallest among all words with that count. The test `c > most` with a strict `>` keeps the earlier word when there is a tie, and gives the required answer without any extra rule.

With `unordered_map` the same scan runs in no fixed order. A tie would then be settled by chance. For this problem the tie-break must be written out: `c > most || (c == most && word < best)`. Forgetting this is a classic bug.

### Example 2: grouping by a key

Sometimes a count is not enough. You want, for each key, the list of items that belong to it. The value is then a vector:

```text
map<string, vector<int>> g;
g[key].push_back(i);        // creates an empty vector for a new key, then adds i
```

[[LNG-17.02]] used this to group anagrams: the sorted word is the key, and the positions of the words are the list. It works because `g[key]` creates a default (empty) vector for a new key. The grouping is one of the most common uses of a map.

### Example 3: the ordered dictionary

A shop keeps a price list as `map<int, string>`: the price as key, the name of the item as value. The questions "what is the cheapest item?" is `m.begin()`. "What is the cheapest item that costs at least 50?" is `m.lower_bound(50)`. "What is the most expensive item under 50?" is `prev(m.lower_bound(50))`, after the check that the result is not `begin()`. The map gives a dictionary and an ordered set at the same time. If two items can have the same price, use `multimap`, or let the value be a vector.

This is the use for which `unordered_map` has no replacement. When you only need `m[key]`, `count` and `erase`, the unordered kind is faster.

### Hash tables and their trap

An `unordered_map` turns the key into a number with a **hash function**, and takes that number modulo the number of buckets to find the bucket. Two keys in the same bucket sit in a list, and a lookup has to walk along it. With a good spread of keys, each list has one or two entries, and a lookup is `O(1)`.

For integers, the library's hash is the identity: the hash of `x` is `x`. The bucket is then `x` modulo the number of buckets, and the number of buckets is a prime. This is fast, and it is a weakness. A test maker, who knows the prime, can choose keys that are all multiples of it, and then all keys land in one bucket. The program below does this with `50,000` keys:

{{code: LNG-17/hash-collide.run.md}}

With the library hash, the longest chain holds **all** `50,000` keys, so each insert walks the whole list: `O(n²)` in total. With a hash that mixes the bits, the longest chain has `7` entries. On online judges where contestants can hack each other's solutions, this attack is real, and Codeforces rounds have had them.

The remedy is a hash function that the attacker cannot predict:

{{code: LNG-17/snippets.cpp region=custom-hash}}

`SplitMix` runs the number through a few rounds of shifts and multiplications, so that the bits are mixed. You give it as the third template argument: `unordered_map<long long, int, SplitMix> m;`. A common refinement adds a random number from the clock to the key. Call `m.reserve(1 << 20)` once before the first insert, if you know the size, to avoid the rehashing of the table as it grows.

If the keys are small numbers, none of this is needed: a plain vector indexed by the key is faster and safer than any map ([[LNG-17.09]]). If the keys are pairs, note that `unordered_map<pair<int,int>, …>` does not compile, because the library has no hash for pairs. Use a `map`, or encode the pair into one `long long`: `x * 1000003LL + y` works when `0 ≤ y < 1000003`.

> [!why]
> **Why a hash table is fast on average, and slow in the worst case.** Think of `b` buckets and `n` keys. If the hash spreads the keys evenly, each bucket holds about `n / b` keys. The library keeps `n / b` below a limit (the *load factor*, about one) by growing the table and re-sorting all keys into more buckets when it gets too full. So an average lookup walks a chain of length about one. But the chain length depends on how the keys are spread, not on `n` alone. If the keys are chosen against the hash, one bucket gets all of them, and the chain has length `n`. The tree in a `map` has no such weakness: its height is at most about `2 log₂ n` for any keys. This is the trade: average speed against a guaranteed bound.

### What it costs

For `10^6` operations, the ordered `map` takes about half a second, and an `unordered_map` with a good hash about a tenth of a second. A plain array takes a few milliseconds ([[LNG-17.09]] measures all three). The memory for a `map<int, int>` is about 40 bytes per entry, ten times the memory of an array slot. A map of `10^7` entries does not fit in 256 MB.

The ordered map has a guaranteed bound for every input. The unordered map has no guaranteed bound unless the hash is good.

### Where the picture breaks

A coat check has hooks in a fixed order, which you can see. The hooks of an `unordered_map` have no meaningful order: the walk through its entries depends on the library, the size, and the history of inserts. It can change after a rehash. A program that prints an `unordered_map` in iteration order may print differently on another judge, or in another run of an updated compiler. Do not depend on it.

The phone book also hides one more difference: in a book, looking up a name does not change the book. In a `map`, `m[key]` for a missing key **adds** an entry. Reading with `[]` is a write.

### Common mistakes

> [!watch]
> **Testing with** `m[key]`. Symptom: the map grows, the size is wrong, and later loops see entries that nobody inserted. Cause: `if (m[key] == 0)` creates the key. Fix: use `m.count(key)` or `m.find(key)`.

> [!watch]
> **Relying on the order of** `unordered_map`. Symptom: the output differs between machines, or the answer to a tie is random. Cause: the iteration order is unspecified. Fix: use `map`, or sort the entries before output.

> [!watch]
> `unordered_map` **with an integer key and no protection.** Symptom: the solution runs fast on your tests and times out on a hacked or adversarial test. Cause: the identity hash, and keys that collide. Fix: a mixing hash such as `SplitMix`, or an ordered `map`.

> [!watch]
> **A pair as the key of an** `unordered_map`. Symptom: a long compile error about `hash`. Cause: the library has no hash for `pair`. Fix: use `map<pair<int,int>, V>`, encode the pair into one number, or write a hash.

> [!watch]
> **Changing a map while walking it.** Symptom: a crash or skipped entries. Cause: `erase` kills the iterator of the erased entry, and `insert` into an `unordered_map` may rehash. Fix: `it = m.erase(it);` and no inserts inside the loop.

> [!watch]
> **A map where an array would do.** Symptom: correct, but ten to a hundred times slower than needed. Cause: keys are small numbers (say below `10^6`). Fix: a `vector<int> count(M)`.

> [!watch] `insert` **does not overwrite.** Symptom: an old value stays in the map, without any error. Cause: `m.insert({"a", 2})` does nothing if `"a"` is already a key. Fix: `m["a"] = 2` or `m.insert_or_assign("a", 2)`. The behaviour is useful when you want to keep the **first** value, such as the first position of a word.


### Check yourself

1. **Q1:** An empty `map<string, int> m`. What is `m.size()` after `int x = m["a"];`?

<details class="answer">
<summary>Show answer</summary>

The size becomes 1. Since `"a"` was absent, `m["a"]` inserted it with an `int` value of zero. The assignment then copied zero into `x`. Use `find` to check a key without inserting it.

</details>

2. **Q2:** Which function tells you whether a key is in the map without changing the map?

<details class="answer">
<summary>Show answer</summary>

`count(key)` (returns `0` or `1`) or `find(key)` (compare the result with `end()`). `m[key]` does change the map.

</details>

3. **Q3:** In which order does `for (auto& [k, v] : m)` visit a `map<string, int>`?

<details class="answer">
<summary>Show answer</summary>

The default comparator visits keys in increasing lexicographic order. For example, `"item10"` precedes `"item2"` because the first differing characters are `1` and `2`. The insertion order and mapped integers do not affect the traversal.

</details>

4. **Q4:** Why can an attacker make an `unordered_map<int, int>` slow?

<details class="answer">
<summary>Show answer</summary>

The hash of an integer is the integer itself, and the bucket is its remainder modulo a known prime. Keys that are multiples of the prime all fall in the same bucket, and every operation walks that long chain.

</details>

5. **Q5:** How do you get the largest key of a non-empty `map` `m`?

<details class="answer">
<summary>Show answer</summary>

`m.rbegin()->first`, or `prev(m.end())->first`. Both give the last entry in key order.

</details>

6. **Q6:** A map stores for each word the position where it was first seen. Which of `m[w] = i` and `m.insert({w, i})` is right, and why?

<details class="answer">
<summary>Answer</summary>

`m.insert({w, i})`. It does nothing when the word is already there, so the first position stays. `m[w] = i` would overwrite it each time and leave the last position.

</details>

### Variants and extensions

- `multimap` allows several entries with the same key. Walking over `equal_range(key)` gives all of them.
- `unordered_map::reserve`. Calling it before the inserts avoids rehashing. It also lowers the constant factor.
- `try_emplace` **and** `insert_or_assign`. C++17 functions that add an entry only if it is missing, or replace the value. They avoid the double lookup of `if (!m.count(k)) m[k] = v;`.
- `operator[]` **on** `unordered_map` **with** `+=`. `u[key] += 5` is the usual way to accumulate. It needs no check.
- **A map from the reverse side.** To find a key by its value, build a second map, or sort a vector of pairs.
- **Deeper traps.** Randomised hashes, hash for pairs and strings, and speed measurements are the subject of [[LNG-18]].

### What to practise next

- **Drill 1:** read `n` numbers and print each number and how often it occurs, in increasing order of the numbers. Do it once with a `map`, and once with a sorted vector.
- **Drill 2:** build `groupByKey` for words, and print each group on one line. In which order do the groups come out?
- **Drill 3:** change the `hash-collide` program to insert `50,000` multiples of `1000`. What is the longest chain now, and why does it differ?

### Quick recap

- A `map` keeps keys in comparison order. `m[key]` inserts a missing key with a default value. For an integer count that value is zero.
- Use `count` or `find` to look without changing the map.
- `map` is sorted, `O(log n)`, and has `lower_bound`. `unordered_map` is `O(1)` on average and has no order.
- The integer hash of the library can be attacked. Use a mixing hash or an ordered map when hacks are possible.
- Pairs are not hashable by default. Encode them into one number, or use `map`.
- If the keys are small numbers, an array beats both.
