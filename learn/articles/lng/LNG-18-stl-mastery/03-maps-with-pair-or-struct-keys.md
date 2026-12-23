---
id: LNG-18.03
title: "Maps with pair or struct keys"
level: L3
hard: false
prereqs: [LNG-18.02]
cues: ["map with pair key", "map with struct key", "operator< for a struct", "map<pair<int,int>, int>", "tuple as a key", "tie in operator<", "C++20 spaceship operator", "lower_bound on a map", "iterate a map in order", "operator[] adds a key", "find versus operator[]", "erase while iterating a map", "keys are const", "first key at least (a, b)", "count by two labels"]
---

> [!story] The parcel office
> A parcel office records every delivery as three numbers: the **street** code, the **house** number and the **weight** of the parcel. At the end of the day the manager wants a total weight for each address, and she wants the addresses in a sensible order: first by street, then by house.
>
> A first idea is a two-dimensional array indexed `[street][house]`. But streets go up to 10^9 and houses too, and only a few thousand addresses are used. The array would not fit in memory.
>
> The tool for this is a `map` whose **key is the pair** (street, house). The map keeps its keys in order, and the order of a pair is the one you already know from a dictionary: compare the first parts, and look at the second only when the first parts are equal. The manager can then print the totals in order, and she can ask "which is the first address at or after (street 7, house 12)?" with one call.

You already know that a `map` is an array whose index can be a word ([[LNG-17.05]]). This section extends the idea to **keys with several parts**. A key can be a pair, a tuple or a struct you define yourself. The only thing the map asks of a key is that two keys can be compared with `<`. When you understand that, the rest follows.

### The picture: a street directory

> [!picture] A street directory
> A printed directory of addresses is sorted by street name first and by house number second. All the numbers of Elm Street come together, in order, then all of Oak Street. To find "Oak Street, number 5, or the next one after it", you go to the Oak section, run your finger down the numbers and stop at the first number that is 5 or more. If the Oak section has nothing that large, you find yourself at the start of the next street (Pine), and that is still a correct answer to "the first address in directory order that is at least (Oak, 5)".
>
> | In the directory | In the map |
> |---|---|
> | an address | a key such as `pair<int,int>` or a struct |
> | the sorting rule: street, then number | the key's `operator<` |
> | the amount of rubbish at that address | the mapped value |
> | "the first address at least (Oak, 5)" | `m.lower_bound({Oak, 5})` |
> | the end of the last page | `m.end()` |
> | adding a new address in the right place | `m[key] += w` or `m.insert` |

![Five addresses in order: Elm 3, Elm 9, Oak 1, Oak 7, Pine 2. A query for Oak 5 points at Oak 7, the first key that is not smaller.](img/directory.svg)

### The idea in plain words

A `map<K, V>` keeps pairs of a key and a value, sorted by key. To do that it needs to ask only one question about two keys: "is a smaller than b?" Everything else (finding, inserting, erasing, `lower_bound`) is built from that one question.

So any type can be a key as long as you can answer it. Three common choices:

1. **A** `pair`. `pair<int,int>` already has `<`: it compares `first`, and compares `second` only when the firsts are equal. A `tuple` does the same with any number of parts.
2. **A struct with its own** `operator<`. You write the question yourself.
3. **A struct in C++20 with** `operator<=>`. You ask the compiler to write all the comparisons for you.

Inside a pair key you can mix types, such as `pair<string,int>`. The order is still "first, then second".

### A tiny example by hand

Four deliveries come in: (1, 2) weighing 5, (0, 7) weighing 3, (1, 2) weighing 4, and (0, 1) weighing 9. The map starts empty, and each delivery does `m[{street, house}] += weight`.

- After the first: `(1,2) -> 5`.
- After the second: `(0,7) -> 3` is placed **before** `(1,2)` because 0 < 1.
- After the third: the key `(1,2)` already exists, so its value becomes 5 + 4 = 9. There are still two keys.
- After the fourth: `(0,1) -> 9` goes between nothing and `(0,7)`, because (0,1) < (0,7). The final order is `(0,1)`, `(0,7)`, `(1,2)`.

Iterating prints them in that order without sorting. `lower_bound({0, 5})` returns `(0,7)`: the first key that is not smaller than (0, 5).

### The precise version

**Pairs.** The simplest case needs no extra code. Counting how often each cell is hit:

{{code: LNG-18/snippets.cpp region=pair-key}}

`++cnt[p]` does three things at once: it looks the key up, creates it with value 0 if it is missing, and adds 1. That is the reason `operator[]` is so convenient for counting, and also the reason for the trap below.

**Structs.** To use your own struct as a key, give it an `operator<`. Here is the same date type written three ways.

{{code: LNG-18/snippets.cpp region=struct-key}}

The first version writes the logic out: year decides, month breaks a year tie, day breaks a month tie. The second does the same with `tie`, which packs the fields into a tuple of references and uses the tuple's built-in comparison. The third, available in C++20, writes `auto operator<=>(const Date3&) const = default;` and the compiler produces the comparisons by comparing the fields **in the order they are declared**. For a plain struct this is the best choice: it is one line and cannot have a bug in the logic.

**What the comparison must satisfy.** A map's order is only meaningful if the question "is a smaller than b?" behaves like a real ordering:

- **Irreflexive.** `a < a` is false.
- **Asymmetric.** If `a < b` then `b < a` is false.
- **Transitive.** If `a < b` and `b < c` then `a < c`.
- **Equivalence is transitive.** If neither `a < b` nor `b < a` holds, call a and b "equivalent". Equivalence must also be transitive.

Lexicographic comparison of fields (what all three versions above do) satisfies all four. A comparison made by combining the fields with `||` usually does not. The classic mistake is `return a.x < b.x || a.y < b.y;`. With a = (1, 5) and b = (2, 3), both `a < b` and `b < a` come out true. [[LNG-18.05]] shows what the library does when the question is not an ordering.

**Looking up without adding.** `m[k]` creates a key when it is missing. To only look, use `find`, `count`, `at` (which throws if the key is missing), or in C++20 `contains`.

{{code: LNG-18/snippets.cpp region=map-index-trap}}

`lookupWrong` takes a non-`const` map and calls `m[k]`, which grows the map by one entry if `k` is missing. `lookupRight` takes a `const` map, so the compiler would reject `m[k]`, and it returns -1 for a missing key. A real run of the trap:

{{code: LNG-18/map-index.run.md}}

The program only asked "is it in stock?" for four names, and the map grew from 2 items to 4. Every key that was asked about is now stored with a count of 0.

**Walking the map in order, and erasing while walking.** A range loop visits keys from smallest to largest. If you erase during the walk, you must use the iterator that `erase` returns.

{{code: LNG-18/snippets.cpp region=map-erase-loop}}

**Prefix ranges with a partial key.** To visit all keys whose first part equals a, use `lower_bound({a, INT_MIN})` as the start and `upper_bound({a, INT_MAX})` as the end. The smallest and largest possible second parts make the two keys the extreme members of group a. (For `long long` second parts use `LLONG_MIN` and `LLONG_MAX`.)

### Why it works

A balanced search tree stores keys so that, for each node, every key on its left is smaller and every key on its right is larger. To search, you compare the wanted key with the node's key, and you go left or right. The tree never needs to know **what** a key is. It needs the answer to "is a smaller than b?" and, if that is false both ways, it takes the keys to be equal.

Lexicographic order on pairs is such an ordering. Take two pairs a = (a₁, a₂) and b = (b₁, b₂). If a₁ ≠ b₁, the order of the first parts decides, and that order is transitive because it comes from ints. If a₁ = b₁, the second parts decide, which is transitive for the same reason. A chain a < b < c either has the first parts strictly increasing somewhere (so a₁ < c₁ or equal and second parts rise) or ends with the second parts rising among equal first parts. In both cases a < c.

**Check on the tiny example.** The keys (0,1), (0,7), (1,2) satisfy (0,1) < (0,7) because the first parts tie and 1 < 7, and (0,7) < (1,2) because 0 < 1. By transitivity (0,1) < (1,2), which is also true by the first parts. The tree order, the printed order and the comparison all agree.

### What it costs

A map with a pair key behaves like a map with an int key, with two differences in constants.

| Item | Cost |
|---|---|
| lookup, insert, erase, `lower_bound` | O(log n) comparisons |
| one comparison of two `pair<int,int>` | 1 or 2 integer comparisons |
| one comparison of two strings of length L | up to L character comparisons |
| memory per node, `map<pair<int,int>,long long>` | about 56 bytes |

For `map<string, V>`, a comparison costs up to the length of the strings, so the real time is O(L log n), not O(log n). A map keyed by a 100-character string is much slower than one keyed by an int.

If the pair is two small numbers, you can sometimes pack them into one `long long`: `key = a * 1000003LL + b` when b is less than 1000003. A map on a single integer is faster. Pack only if you can be sure the pieces do not overlap, and keep a note of how to unpack.

### Example problem E1: the daily ledger

> **Problem.** There are n records, each with two labels a, b and a signed amount w. The total of a pair (a, b) is the sum of the amounts of all records with that pair. Then m queries arrive, each with a pair (a, b). For each query, print the smallest recorded pair (a', b') that is not smaller than (a, b), in the dictionary order, together with its total, or `none` if there is no such pair.
>
> Limits: n, m up to 2·10^5; a and b up to 10^9; w between −10^9 and 10^9.

**Plan.**
1. Keep a map from the pair to the running total, and add each record with `+=`.
2. For each query, call `lower_bound` on the map with the query pair. That is the smallest key not smaller than (a, b).
3. If the result is `end()`, print `none`. Otherwise print the key and its total.
4. Totals can reach 2·10^5 × 10^9 = 2·10^14, so the value type is `long long`.

{{code: LNG-18/ledger.teach.cpp region=solve}}

The struct `Cell` has the explicit `operator<` of the first style above, so you can see the comparison. `totals[{a, b}] += w;` creates the key with total 0 the first time and then adds. The query function takes the iterator returned by `lower_bound`, checks it against `end()`, and copies the key and the sum out.

The program was checked against a brute-force program that keeps all records in an array and, for each query, scans for the smallest pair that is large enough, on 1,000 random small ledgers and 5 hand-made inputs. The hand-made ones include a single record queried at its own key, a key above the largest (the answer is `none`), cancelling amounts that sum to 0 (the key stays with total 0), and the maximum amount twice (2·10^9, which needs 64 bits).

**Cost.** n inserts and m queries, each O(log n): about 4·10^5 × 18 = 7 million steps.

**Contest version.** The same with a `map<pair<int,int>, long long>`. A pair needs no comparison code, so it is two lines shorter.

{{code: LNG-18/ledger.contest.cpp region=snippet}}

### Where the picture breaks

- **A directory is sorted by the meaning of a street name.** A map is sorted by the comparison you wrote. If your `operator<` looks only at the year of a date, then two different dates in the same year are "equal" and the second one is silently merged into the first.
- **A printed directory is static.** A map re-balances when you insert or erase, so iterators keep working (they point at nodes) but their neighbours may change.
- **You can change an address in a directory with a pen.** A map's keys are `const`. To change a key, erase the entry and insert a new one.
- **A directory needs an order that people understand.** A map needs only a consistent order. You can sort descending with `map<K, V, greater<K>>`, or by a rule that no person would choose, as long as it is a proper ordering.

### Mistakes and misconceptions

> [!watch] Using operator[] to look something up
> `m[k]` adds the key if it is missing. The trap run above grew a 2-item map to 4 items while only asking questions. Use `find`, `count`, `at` or `contains` when you do not want to add anything.

> [!watch] An operator< that ignores a field
> A map treats two keys as equivalent if neither compares before the other. Comparing only the year merges all days of that year into one key. For daily totals, compare year and day. For yearly totals, grouping by year is intentional.

> [!watch] Combining fields with ||
> `a.x < b.x || a.y < b.y` is not an ordering. With (1, 5) and (2, 3), each is "smaller" than the other. Use the lexicographic form: the first field decides unless the fields tie.

> [!watch] Trying to change a key in place
> `it->first = 5;` does not compile, because keys are `const`. Erase and insert instead.

> [!watch] Erasing in a loop with ++it
> `m.erase(it); ++it;` uses an iterator that is already dead. Write `it = m.erase(it);` in the branch that erases, and `++it` in the other branch.

> [!watch] Expecting equal-first keys to be adjacent in the wrong order
> The pair (a, b) is ordered by a first. All keys with the same a are adjacent, and their b values are increasing. If you need them ordered by b first, swap the pair or use `greater` on one part.

> [!watch] Choosing int when the pair does not fit
> `pair<int,int>` is fine for labels up to 2·10^9. If a label can be 10^10, use `pair<long long,long long>`.

### Check yourself

**1. Predict the output.**
`map<pair<int,int>,int> m; m[{2,1}] = 5; m[{1,9}] = 7; m[{1,2}] = 3;` In what order does a range loop print the keys?

<details class="answer">
<summary>Show answer</summary>

(1,2), (1,9), (2,1). The first parts decide: both keys with first part 1 come before the key with first part 2. Among the two with first part 1, 2 < 9.

</details>

**2. Find the bug.**
A struct `Event` has fields `day` and `hour`, and a student writes `bool operator<(const Event& o) const { return day < o.day; }`. Events (day 3, hour 9) and (day 3, hour 17) are inserted into a `set<Event>`. How many events does it hold?

<details class="answer">
<summary>Show answer</summary>

One. Neither event is smaller than the other (the days are equal), so the set treats them as equivalent, and the second insert is dropped. Fix: compare `hour` when the days are equal, for example with `tie(day, hour) < tie(o.day, o.hour)`.

</details>

**3. Is it a valid order?**
Someone writes `return a.x < b.x || a.y < b.y;` for a struct with two int fields. Give two values a and b for which both `a < b` and `b < a` are true.

<details class="answer">
<summary>Show answer</summary>

a = (1, 5) and b = (2, 3). `a < b` is true because 1 < 2. `b < a` is true because 3 < 5. A comparison that says both is not a valid ordering, and a map built on it can misbehave.

</details>

**4. Choose the call.**
You want to read the stock of "plum", and not add "plum" to the map if it is missing. Which expression do you write?

<details class="answer">
<summary>Show answer</summary>

`auto it = m.find("plum"); int stock = it == m.end() ? 0 : it->second;`, or in C++20 `m.contains("plum") ? m.at("plum") : 0`. Not `m["plum"]`, which would add the key.

</details>

**5. Find the group.**
In a `map<pair<int,int>, long long>`, write the two calls that give the first and the end of all keys whose first part equals a.

<details class="answer">
<summary>Show answer</summary>

`auto first = m.lower_bound({a, INT_MIN}); auto last = m.upper_bound({a, INT_MAX});` Every key (a, b) with INT_MIN ≤ b ≤ INT_MAX lies in `[first, last)`.

</details>

**6. Complexity.**
You use `map<string, int>` with strings of length up to 100 and n = 10^5 insertions. About how many character comparisons might the inserts need?

<details class="answer">
<summary>Show answer</summary>

Each insert does about log₂(10^5) ≈ 17 comparisons of strings, and each comparison can look at up to 100 characters: up to 10^5 × 17 × 100 = 1.7·10^8 character steps in the worst case. In practice strings differ early and it is faster, but the worst case is 100 times the cost of an int key.

</details>

### Variants and extensions

- **A tuple key.** `map<tuple<int,int,int>, V>` works the same, with three parts compared in order.
- **A map of maps.** `map<int, map<int,int>>` also keys on two parts, with a small map inside each outer key. It lets you walk "all houses of street 7", but costs more memory.
- **A set of pairs for a priority list.** `set<pair<int,int>>` with (priority, id) keeps the best item first and can erase any item, which a priority queue cannot.
- **Custom order.** `map<K, V, Cmp>` with your own comparator type gives another order, the same way as in [[LNG-18.05]].

### What to practise next

- **Drill 1:** write a struct `Time{h, m}` with `operator<=>` and put six times in a `set`; check the printing order.
- **Drill 2:** use `map<pair<int,int>,int>` to count how many times each (x, y) point appears in a list of 10 points, and print the points in order with their counts.
- **Drill 3:** write the "all keys with first part equal to a" loop with `lower_bound` and `upper_bound`, and test it with a missing a.

### Quick recap

- A map needs only "is a smaller than b?" for its keys. A pair, a tuple and a struct with `operator<` all qualify.
- A pair compares `first`, then `second`. For a struct, compare the fields that identify a key. A defaulted C++20 `<=>` compares members in declaration order.
- A key never comes before itself. If `a` comes before `b`, the reverse must be false. Both ordering and ties must be transitive. Compare the next field only when earlier fields tie.
- `m[k]` adds the key when it is missing. To look without adding, use `find`, `count`, `at` or `contains`.
- Erase while walking with `it = m.erase(it)`.
- `lower_bound` on a map works on keys, and a partial key with `INT_MIN` or `INT_MAX` selects a group.
