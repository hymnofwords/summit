---
id: DS-01.04
title: "Grouping by a key"
level: L2
hard: false
prereqs: [DS-01.03]
cues: ["group by key", "map of vectors", "map<key, vector<int>>", "canonical form", "sorted word as key", "anagram groups", "normalised fraction", "reduce by gcd", "pair as key", "direction of a point", "per-group sum and maximum", "first occurrence", "group by sorting", "equivalence classes", "number of groups", "largest group", "choose a canonical representative"]
---

### Putting equal things together

A shop sells 200,000 products, each with a name written with letters. Two products are "the same kind" when their names are made of the same letters, in any order: `listen`, `silent` and `enlist` are one kind, `act`, `cat` and `tac` another. You must print the number of kinds, the size of the biggest kind, and for each kind the list of products. Comparing every two names is out of the question. What you need is a way to give every name a **label** so that two names get the same label exactly when they belong together. Then you drop each item into the bin of its label.

The label is the **key**, and the bins are **groups**. A map from key to list does the dropping: `groups[key].push_back(i)`. [[DS-01.03]] counted the pairs inside groups. This section is about building the groups themselves, and about the real skill behind it: choosing a key that is **canonical**, meaning that two items that belong together always produce the identical key, and two that do not never do.

Typical keys are the sorted letters of a word, a fraction in lowest terms, a point's direction from the origin, the remainder of a number, a pair of coordinates. Typical outputs are the number of groups, the biggest group, a sum or a maximum per group, or the first position where each group appears.

> [!picture]
> **Everyday picture: recycling skips opened on demand.** A depot receives items on a belt, each tagged with a material: glass, paper, tin. There is one skip for each material, but the depot only puts out a skip when the first item of that material arrives. Each skip keeps a list of the items that went into it, by position on the belt. At the end, the depot reads the skips: how many there are, which is the biggest, what each holds.
>
> | At the depot | In the program |
> |---|---|
> | the tag on an item | the key |
> | the skip for a tag | the entry `groups[key]` |
> | opening a skip on first arrival | the map creating the entry |
> | an item's position on the belt | the index `i` stored in the list |
> | the number of skips | `groups.size()` |
> | the biggest skip | the largest list |
> | two tags that must go to one skip | two items with the same canonical key |

![Seven items glass, paper, glass, tin, paper, glass, paper arrive on a belt and go into three skips. The glass skip holds items 0, 2 and 5, the paper skip holds items 1, 4 and 6, and the tin skip holds item 3. A note says a new skip opens the first time its key is seen.](img/skips.svg)

### The idea in plain words

**The pattern.** Compute a key for each item. Put the item (or its index) into the group of that key. Then answer questions by looking at the groups: how many, how large, what is in each.

**Choose a canonical key.** The whole method rests on this step. A key is canonical for a rule when:

- items that satisfy the rule give **equal** keys, and
- items that do not satisfy the rule give **different** keys.

The two directions matter. A key that is too fine splits groups that belong together. A key that is too coarse glues groups that do not.

- *Anagrams.* The key is the word with its letters sorted. Two words are anagrams exactly when their sorted words are equal. (Another key: the 26 letter counters.)
- *Equal fractions.* The fractions `p/q` and `kp/kq` are equal. Divide by `g = gcd(|p|, |q|)`, and make the denominator positive. Then `1/2`, `2/4`, `−3/−6` all become `1/2`, and `3/−6` becomes `−1/2`. The fraction `0/q` becomes `0/1` for every `q`, because `gcd(0, q) = q`.
- *Same ray from the origin.* For a point `(x, y)`, divide both coordinates by `gcd(|x|, |y|)`. Points at `(1,1)`, `(2,2)` and `(3,3)` share the direction `(1,1)`.
- *Same remainder.* The key is `x mod k`, corrected for negative `x`.

**Keys that are pairs.** A `map` accepts a `pair` as a key, because pairs compare lexicographically ([[LNG-14.02]]). You can build a key from several numbers by putting them in a pair or a tuple. `unordered_map` has no built-in hash for pairs, so use a `map`, or encode the pair into one `long long` when the ranges allow.

**Group by sorting.** A second way to group: build a vector of `(key, index)` pairs, sort it, and read runs of equal keys. It costs `O(n log n)` like a map, uses less memory, and is often faster. Use it when you need to process groups only once and in key order.

**Summaries instead of lists.** If you only need a count, a sum or a maximum per group, do not store the indices. Keep a small record per key and update it as items arrive. This saves memory: lists use space for every item, while records use space per group.

**First occurrence.** To know where each group first appeared, record the index when the record is new (its count is still 0).

### The precise version

The general grouping, for any key type:

{{code: DS-01/group.cpp region=group-by-key}}

The anagram key:

{{code: DS-01/group.cpp region=word-key}}

The fraction key, with the sign and the zero handled:

{{code: DS-01/group.cpp region=fraction-key}}

`std::gcd` takes non-negative arguments here, so the code uses `llabs(p)`; the denominator is made positive first, so `gcd(0, q) = q` turns `0/q` into `0/1`.

One record per group instead of a list:

{{code: DS-01/group.cpp region=per-group-summary}}

A pair as a key, with the direction from the origin:

{{code: DS-01/group.cpp region=pair-key}}

{{trace: DS-01/group.trace.md}}

The first table groups nine words by their sorted letters. The group `eilnst` holds `listen`, `silent`, `enlist`, the group `act` holds `cat`, `act`, `tac`, `eggloo` holds `google` and `gogole`, and `dgo` holds `dog` alone: four groups, the largest with three words. The fraction table lists eight fractions and their keys: `1/2`, `2/4` and `−3/−6` share `1/2`, while `3/−6` is `−1/2`, both `0/5` and `0/−9` become `0/1`, and `6/9` and `2/3` become `2/3`. That gives four groups. The team table shows items, sums, largest values and first positions. The direction table shows four groups of seven points, with four of the points on the ray `(1, 1)`. The last line says that grouping with a map and grouping by sorting agreed on 500 random lists of words.

### Example 1 · Anagram groups

The words are `listen`, `google`, `silent`, `gogole`, `enlist`, `cat`, `act`, `tac`, `dog`. Sort the letters of each: `eilnst`, `eggloo`, `eilnst`, `eggloo`, `eilnst`, `act`, `act`, `act`, `dgo`. Items with equal keys form a group: `eilnst` has three words, `eggloo` two, `act` three, `dgo` one. The answers are 4 groups, largest size 3.

Cost: sorting one word of length `L` takes `O(L log L)`, or `O(L + 26)` with counters. For `n` words with total length `S`, computing all keys costs `O(S log L)`, and the map costs `O(n log n)` comparisons of strings. If a word has up to 10 letters and `n = 2 · 10⁵`, this is well within a second.

Why sort the letters and not, say, add up the letter codes? A sum is not canonical: `ad` and `bc` have the same sum of positions (1 + 4 = 2 + 3) but are not anagrams. A key must **separate** what does not belong together, and sums of letters do not. Sorted letters, or the vector of 26 counts, do.

### Example 2 · Equal fractions

Given the fractions `1/2`, `2/4`, `−3/−6`, `3/−6`, `0/5`, `0/−9`, `6/9`, `2/3`, how many different values do they take, and how many fractions share the most common value?

Normalise each: `1/2`, `1/2`, `1/2`, `−1/2`, `0/1`, `0/1`, `2/3`, `2/3`. The groups are `1/2` (three fractions), `−1/2` (one), `0/1` (two), `2/3` (two). So 4 different values, and the biggest group has 3.

The alternative is to compare two fractions by cross-multiplying: `p₁ · q₂ = p₂ · q₁`. That is right for one pair, but grouping needs a key, and cross-multiplication gives no key. Normalising by the gcd does, and it keeps the numbers small. The program checks, on 3,000 random pairs of small fractions, that the keys are equal exactly when the cross-products are equal.

Two details decide correctness. First, the sign: `3/−6` and `−3/6` are the same fraction, so push the minus sign onto the numerator. Second, zero: `0/5` and `0/−9` are both zero, and only the rule `gcd(0, q) = q` makes them the same key `0/1`.

### Example 3 · Summaries per group

Six scores arrive with team names: `red 5`, `blue 3`, `red 9`, `green 2`, `blue 8`, `red 1`. For each team, print the number of scores, the sum, the highest score, and the position of the first score.

Use a record per team. The key `red` first arrives at position 0, so `first = 0`. Its count rises to 3, its sum to 15, and its best to 9. The key `blue` first arrives at position 1, and gets count 2, sum 11, best 8. The key `green` gets count 1, sum 2, best 2, first position 3.

Storing a list of indices per team would also work, and then you could compute everything afterwards, but it takes memory for every score. The record takes constant memory per team. Choose lists when you need the items themselves later, and records when you need only totals.

A last use is a **dominant** group. To find the key with the largest total or the largest count, scan the groups once and keep the best. For ties, decide the rule before writing: smallest key, or earliest first position. A map scans in key order, so a strict `>` keeps the smallest key.

> [!why]
> **Why a canonical key is enough.** Suppose the key function `f` satisfies "`f(x) = f(y)` if and only if `x` and `y` belong together". The map then holds one entry per equivalence class, since two items go to the same entry exactly when their keys are equal. Nothing else is needed: no comparison between items, no search through groups. All the difficulty of the problem moves into designing `f`, and `f` costs only a computation per item. This is why the method is so strong, and also why a wrong key gives wrong answers without any sign of failure: the map will happily group whatever keys it is given.

### What it costs

| Method | Time | Memory |
|---|---|---|
| `map<K, vector<int>>` | `O(n log n)` comparisons of keys | indices for all items |
| `unordered_map<K, vector<int>>` | `O(n)` expected | indices for all items |
| a record per key | same time | one record per group |
| sort `(key, index)` pairs and read runs | `O(n log n)` | one vector of pairs |
| comparing every two items | `O(n²)` | none |

The cost of **computing a key** adds to each: sorting a word of length `L` is `O(L log L)`; a gcd of numbers up to `10⁹` takes at most about 45 steps; the remainder takes one step. Add the cost of comparing keys inside the map: comparing two strings costs up to their length, and comparing two pairs costs two integer comparisons.

For a list of `n = 2 · 10⁵` items with numeric keys, the whole job takes `n log₂ n ≈ 3.5 · 10⁶` comparisons, much less than the `2 · 10¹⁰` pair checks.

### Where the picture breaks

- **Skips can hold only one material.** An item belongs to exactly one group by its key. A rule such as "items sharing any letter" gives overlapping groups, and a map cannot hold them.
- **The tag is on the item.** The key must be computed from the item alone. A rule that compares two items directly, without a key, needs another method.
- **A skip is opened for each tag.** A badly chosen key (a timestamp, a random value) makes every item its own group, and the memory grows with `n`.
- **A skip never splits.** If equality of keys is only approximately right (floating-point fractions, for example), equal items may land in neighbouring skips. Use exact integers for keys.
- **The belt keeps its order.** The map does not remember the order of arrival. If it matters, store the index, as the code does.

### Common mistakes

> [!watch]
> **A key that is not canonical.** Symptom: items that should be together are split, or unrelated items are joined. Cause: the key loses the wrong information (a sum of letters) or keeps too much (the original word). Fix: test the key on two tiny groups, one that belongs together and one that does not.

> [!watch]
> **Normalising a fraction without fixing the sign.** Symptom: `1/2` and `−1/−2` are different groups. Cause: the gcd step keeps both minus signs. Fix: make the denominator positive before dividing.

> [!watch]
> **Using floating point for a key.** Symptom: equal fractions in different groups. Cause: `1.0/3` and `2.0/6` can differ in the last bit. Fix: use a pair of integers.

> [!watch]
> **Using** `gcd(p, q)` **with negative values.** Symptom: wrong or negative divisors. Cause: the input has a sign. Fix: take the absolute value of the numerator, and make the denominator positive first.

> [!watch]
> **Using an** `unordered_map` **with a** `pair` **key.** Symptom: a compile error about a missing hash. Cause: the standard library has no hash for pairs. Fix: use `map`, or pack the pair into a single integer.

> [!watch]
> **Reading the answer from** `size()` **after a** `[]` **lookup.** Symptom: an extra group. Cause: a lookup by `[]` created an empty group ([[DS-01.02]]). Fix: look up with `find`.

> [!watch] **Joining two numbers to a key without a separator.** Symptom: the pairs (1, 23) and (12, 3) land in the same group. Cause: both texts read `123`. Fix: put a sign between them, `1,23` and `12,3`, or use a `pair` as the key.


### Check yourself

1. **Q1:** Group `tea`, `eat`, `ate`, `ten`, `net`. How many groups, and which is biggest?

<details class="answer">
<summary>Show answer</summary>

The keys are `aet`, `aet`, `aet`, `ent`, `ent`. So there are 2 groups: `tea, eat, ate` (3 words) and `ten, net` (2 words). The biggest group has 3 words.

</details>

2. **Q2:** Normalise `−4/−10`, `6/−15` and `0/−3`.

<details class="answer">
<summary>Show answer</summary>

`−4/−10` has a negative denominator, so it becomes `4/10`, and dividing by 2 gives `2/5`. `6/−15` becomes `−6/15`, and dividing by 3 gives `−2/5`. `0/−3` becomes `0/3`, and dividing by 3 gives `0/1`.

</details>

3. **Q3:** The points are `(2, 4)`, `(1, 2)`, `(−1, −2)`, `(3, 6)`. How many directions from the origin?

<details class="answer">
<summary>Show answer</summary>

The reduced directions are `(1, 2)`, `(1, 2)`, `(−1, −2)`, `(1, 2)`. There are 2 different directions: three points on the ray `(1, 2)` and one on the opposite ray `(−1, −2)`.

</details>

4. **Q4:** Why is "the sum of the letter positions" a bad key for anagram groups?

<details class="answer">
<summary>Show answer</summary>

It is not canonical: different words can have the same sum, such as `ad` (0 + 3) and `bc` (1 + 2). The key would glue together words that are not anagrams.

</details>

5. **Q5:** You need only the sum per team, for 10⁶ scores in 100 teams. Lists of indices or records?

<details class="answer">
<summary>Show answer</summary>

Use a running total per team. When a score arrives, add it to that team’s total and discard the individual score. This needs 100 totals for a million scores. Keeping all the indices would be useful only if another question required access to the individual records.

</details>

6. **Q6:** Words belong together if one can be turned into the other by a cyclic shift, such as `abca` and `caab`. Which key would you use?

<details class="answer">
<summary>Answer</summary>

The smallest of all rotations. For both words it is `aabc`. Equal keys mean that the words are rotations of each other, since every rotation has the same set of rotations.

</details>

### Variants and extensions

- **Group by two keys.** Use a pair or a tuple as the key, for example `(row, column)` or `(x mod k, y mod k)`.
- **Groups in order of first appearance.** Keep a vector of keys in the order met, plus the map from key to index in that vector.
- **Dynamic groups.** When items can be removed, decrement the count, and erase the group when it is empty.
- **Joining groups.** If groups can merge as new facts arrive ("A and B are the same kind"), a disjoint-set structure does it ([[DS-06]]).
- **Hash of a long key.** For very long keys, a hash of the content replaces the key, with a small risk of clashes.
- **Count only.** When only the number of groups matters, sort the keys and count the places where neighbours differ, with no map at all.

### What to practise next

- **Drill 1:** by hand, group `stop`, `pots`, `tops`, `spot`, `post`, `opts`, `sopt`. How many groups?
- **Drill 2:** write `fractionKey`, and test it against cross-multiplication on 3,000 random fractions with both signs and zeros ([[CON-03.07]]).
- **Drill 3:** group 20 random words by sorted letters twice, with a map and with sorting, and write a check that the group sizes agree.

### Quick recap

- Group by a key: `groups[key].push_back(i)`. The number of groups is `size()`.
- The key must be canonical: equal for items that belong together, different for the rest.
- Typical keys: sorted letters, a fraction in lowest terms with a positive denominator, a direction divided by the gcd, a remainder.
- A `pair` works as a `map` key. For `unordered_map`, pack it into one integer.
- Store a small record per key instead of a list when only totals are needed.
- Grouping by sorting `(key, index)` is an alternative with less memory.
- Use exact integers for keys, never floating point.
