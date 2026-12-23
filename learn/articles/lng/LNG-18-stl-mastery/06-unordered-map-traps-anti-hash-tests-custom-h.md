---
id: LNG-18.06
title: "Unordered_map traps (anti-hash tests, custom hash such as splitmix64)"
level: L3
hard: false
prereqs: [LNG-18.05]
cues: ["unordered_map is slow", "anti-hash test", "hacked solution", "custom hash splitmix64", "chrono seed in a hash", "unordered_map with pair key does not compile", "reserve on unordered_map", "max_load_factor", "bucket count", "rehash", "count equal keys", "when to use sort instead of a hash table", "hash collisions", "iteration order of unordered_map", "TLE with unordered_map"]
---

> [!story] The twelve buses
> A school runs twelve buses, one for each month of the year. A pupil boards the bus that matches the month of their birthday. When a teacher needs to find a pupil, she goes to the right bus and looks along the seats. In a mixed class, each bus carries two or three pupils, so the search is quick.
>
> Now a class trip: a class of 200 pupils, **all born in March**. Everybody boards the March bus. To find one pupil, the teacher walks along 200 seats. The other eleven buses are empty. The rule for choosing the bus was fine for a mixed class, and a disaster for this one.
>
> A hash table is a row of buses. The **hash function** chooses the bus. Contest setters can see how your library chooses, and some of them build a class that is all born in March.

An `unordered_map` or `unordered_set` is fast on average and has no guaranteed bound. [[LNG-17.05]] showed one attack on it and one cure. This section goes deeper: how the table is built, why the attack works and what it costs, three ways to defend, and the honest advice that often the best defence is to **not use a hash table at all**.

### The picture: buses by birth month

> [!picture] Buses by birth month
> A row of buses, each with its seats. The **rule** says which bus a pupil takes, and the rule uses only the pupil's birth month. In a mixed class, the pupils spread over the buses. In a class whose pupils were all born in the same month, one bus is full and the others are empty. Finding a pupil means walking the seats of one bus, so the cost depends on how many pupils share that bus. If the school adds more buses when they fill up, the pupils are moved to new buses by the new rule, and the move takes time.
>
> | On the school run | In the hash table |
> |---|---|
> | a bus | a bucket |
> | the rule "bus = birth month" | the hash function, reduced to the bucket count |
> | the seats of one bus | the chain in a bucket |
> | a mixed class | keys that spread evenly: O(1) per lookup |
> | a class all born in March | keys that all land in one bucket: O(n) per lookup |
> | adding buses when they fill up | a **rehash**: all keys move to new buckets |
> | the school secretly changing the rule every year | a hash with a random start value |

![Twelve buses in two rows. In the first row, the passengers of a mixed class spread over the buses. In the second row, a class all born in March fills one bus.](img/buses.svg)

### The idea in plain words

An `unordered_map` stores each key in a **bucket**. To choose the bucket, it computes `hash(key)` and takes the remainder when it divides by the number of buckets. Keys in the same bucket form a short list, and a lookup walks that list, comparing keys one by one.

The library picks a **prime** number of buckets and grows it when the table gets full: the load factor (keys per bucket) stays at or below 1. For integers, libstdc++ uses the number **itself** as the hash. That is fast, and it makes the remainder easy to predict.

Three facts follow, and they are the whole section.

1. **The bucket count is a known number.** It depends only on how many keys you have inserted, not on a secret. Anyone can run the same insertions and read it.
2. **Keys that are multiples of the bucket count all have remainder 0.** They all go to the same bucket.
3. **A custom hash with a random start moves the target**, so a test written before your program runs cannot aim at it.

### A tiny example by hand

Imagine 7 buckets and the identity hash. The keys 3, 10 and 17 all give remainder 3 when divided by 7: one bucket, a chain of three. The keys 7, 14 and 21 give remainder 0: one bucket again. A key such as 5 goes to bucket 5 and shares with no one. If an attacker knows 7 is the number of buckets, he sends 7, 14, 21, 28 and so on, and every key goes to the same chain.

Now the real table. The program below asks the library how many buckets it has after each stage of growth. The counts are primes, and they are the same on every run of the same compiler.

{{code: LNG-18/hash-sizes.run.md}}

After 20,000 insertions the library has 20,753 buckets. An attacker who knows the compiler (and the judges say which one it is) knows this list.

### The precise version

**What the attack costs.** The program below inserts and then looks up 20,000 keys, and counts how many times two keys were compared. The first run uses the keys 1 to 20,000. The second uses multiples of the final bucket count, 20,753. The third uses the same hostile keys with a mixing hash.

{{code: LNG-18/hash-attack.run.md}}

Read the three numbers. The friendly keys need 20,010 comparisons: about one per key, as the theory says. The hostile keys need **347,227,609**, about 17,000 per key, which is the quadratic cost of walking one huge chain. The mixing hash brings the hostile keys down to 44,131, about 2 per key. With 2·10^5 hostile keys instead of 2·10^4 the plain hash would need about 3.5·10^10 comparisons, and the program would run for minutes.

**Defence 1: a hash with a random start.** A mixing function scrambles the bits so that neighbouring numbers go to unrelated buckets. The SplitMix64 mixer does this with three multiplications and shifts. By itself it is public and an attacker can invert it, so the code also adds a **start value** taken from the clock when the program begins. The start value differs on every run.

{{code: LNG-18/snippets.cpp region=splitmix}}

Use it as the third template argument: `unordered_map<long long, int, SplitMix64> m;`. The `static const` start value is computed once, so all calls in one run share it. This is the version used in the stress-tested solution below.

**Defence 2: a hash for a pair.** The library has no hash for `pair<int,int>`, so `unordered_map<pair<int,int>, V>` fails to compile. Pack the two halves into one 64-bit number, then mix.

{{code: LNG-18/snippets.cpp region=hash-pair}}

The cast to `unsigned` matters: without it, a negative first part would fill the upper bits with ones when it is widened, and the two halves could overlap. This version uses the bare mixer. On a judge with hacks, call `SplitMix64()(packed)` instead, which also adds the clock start.

**Defence 3: set up the table before you use it.** Two calls make the table faster and its chains shorter.

{{code: LNG-18/snippets.cpp region=hash-setup}}

`reserve(n)` allocates enough buckets for n keys at once, so no rehash happens while you insert. `max_load_factor(0.5)` asks for twice as many buckets, so chains average about half a key. The memory doubles for the bucket array, and lookups become somewhat faster. Call both **before** the first insert. A rehash moves every key to a new bucket, and during it all iterators become invalid (references to elements remain valid).

**Defence 4: do not use a hash at all.** If the problem asks for counts of equal keys, you can often **sort the keys** and read runs of equal values, as in the contest version below. Sorting has a guaranteed bound, no attack and little code. A hash table is only needed when the data arrives **online** and you must answer between insertions.

**What does the order of an unordered_map mean?** Nothing. Two runs, two compilers, or two sizes of the same table can give different orders. Never print by walking an `unordered_map` unless you sort the output first.

### Why it works

The bucket for a key is `hash(key) % buckets`. For the identity hash on integers, that is `key % buckets`. The attacker needs many keys with the same remainder. Keys `k·B` for k = 1, 2, 3, … all have remainder 0 when divided by B. So he chooses B = 20,753 and sends 20,753, 41,506, 62,259, …. All of them go to bucket 0.

The mixing hash changes the situation because the bucket is now `mix(key + start) % B`. A mixing function is built so that a one-bit change in the input flips about half of the output bits. The keys k·B no longer share a remainder: their mixed values look like random numbers, and about n/B of them land in each bucket. The start value, drawn from the clock at run time, means no test written beforehand can contain keys that are bad **for this run**.

Is it still possible that mixed keys collide a lot? Yes, but it needs bad luck for random data, not skill, and the chance is tiny. With n keys in B ≥ n buckets, the expected longest chain is about log n / log log n, which is under 10 for n = 10^6.

**Check on the tiny example.** The 7-bucket table and keys 7, 14, 21: with the identity hash they share bucket 0. Under a mixing hash, the three mixed numbers would be unrelated, and each would fall in a bucket by chance. The table above had the same effect on 20,000 keys: 347 million comparisons dropped to 44 thousand.

### What it costs

| Operation on an `unordered_map` of n keys | Average | Worst case |
|---|---|---|
| `find`, `count`, `insert`, `erase`, `[]` | O(1) | O(n) |
| one insert that triggers a rehash | O(n) | O(n) |
| `reserve(n)` | O(n) once | O(n) |
| walk through all keys | O(n + buckets) | O(n + buckets) |

Laaksonen's experiment found that `unordered_map` was about three times faster than `map` for counting a random vector, and that a plain array was almost a hundred times faster [[book:GCP:81|(p. 67)]]. "Constant time" hides a big constant: hashing, a division, a pointer jump, a comparison, and a cache miss. If the keys are small non-negative numbers, use an **array**.

Memory is roughly 40 bytes per element plus 8 bytes per bucket, and `reserve(10^6)` with `max_load_factor(0.5)` allocates about 2·10^6 buckets (16 MB) before any key arrives.

### Example problem E1: pairs with the same difference

> **Problem.** You are given n numbers a₁ … aₙ. Count the pairs of positions i < j with aᵢ − i = aⱼ − j. (Positions start at 1.)
>
> Limits: n up to 2·10^5, values between −10^9 and 10^9. The answer can reach about 2·10^10.

**Plan.**
1. Define the key kᵢ = aᵢ − i. Two positions form a pair exactly when their keys are equal.
2. Walk through the positions from left to right. When you reach position j, the number of earlier positions with the same key is the number of new pairs that end at j. Add that to the answer.
3. Then record position j under its key. A map from key to count does both steps with one `seen[key]`.
4. The keys range over about 10^9 + 2·10^5, so a plain array will not do. A hash table is a fit, so use the SplitMix hash from above.
5. The answer can be about n(n−1)/2 = 2·10^10, so it needs `long long`.

{{code: LNG-18/samekey.teach.cpp region=solve}}

`seen[key]` returns the count so far (0 for a new key), adds it to `pairs`, and then `++seen[key]` increases it. Two things protect the run time: the table has a hash that a test cannot aim at, and `reserve(a.size() * 2)` makes room up front, so there is no rehash in the loop.

The program was checked against a brute-force program with two nested loops, on 1,000 random small inputs and 8 hand-made inputs. The random inputs used three modes: values equal to the position plus a small number (so many keys are equal), small values around zero, and huge values near plus and minus 10^9. The hand-made inputs cover a single number, an increasing run (all keys equal: the maximum number of pairs), a decreasing run (no pairs), values at both extremes, and six equal numbers.

**Cost.** One lookup and one update per number: O(n) on average, and a few hundred thousand steps for 2·10^5 numbers.

**Contest version.** No hash table at all. Compute the keys, sort them, and count each run of equal keys: a run of length r gives r(r−1)/2 pairs.

{{code: LNG-18/samekey.contest.cpp region=snippet}}

This version is O(n log n), has no attack surface, and is nearly as short. It passed the same tests. For an offline problem like this one, **prefer it**.

### Where the picture breaks

- **Buses have a fixed rule.** A hash table you build yourself can change the rule between runs. That is exactly what the random start does, and what the school never does.
- **A pupil does not need to be found by name.** A table that is asked for a key it does not hold has to walk the whole chain, so a **missing** key is as costly as a present one.
- **Adding buses is free in the picture.** In the program a rehash moves every key, costs O(n), and invalidates iterators. Calling `reserve` first removes the surprise.
- **A class is small and fixed.** A table has to survive any set of keys the test setter chooses, and the setter reads the same library source as you.

### Mistakes and misconceptions

> [!watch] Trusting the library hash on a judge with hacks
> The identity hash on integers is public and the bucket counts are known. If other people can see and attack your program (Codeforces rounds), use a hash with a random start.

> [!watch] A mixing hash without a random start
> A fixed SplitMix, with no start value from the clock, is a public function. A determined attacker can compute keys that collide for it. Add the clock value, as the code above does.

> [!watch] Using a pair as a key without a hash
> `unordered_map<pair<int,int>, int>` does not compile. Write a `PairHash`, or use a `map`, or pack the pair into a `long long`.

> [!watch] Printing in the order of the hash map
> At home the output is `1 2 3`, on the judge `3 1 2`. Both are allowed, because the order depends on the hash values and the size of the table. Copy the keys into a vector, and sort it before printing.

> [!watch] Letting the table rehash in the middle of a loop
> A rehash costs O(n) and invalidates iterators. Call `reserve(n)` before the loop, and do not keep iterators across inserts.

> [!watch] Using a hash table when a sorted vector is enough
> If the question is "how many equal values", sort and count runs. It is faster to write, has a guaranteed bound, and cannot be attacked.

> [!watch] Using a map for small keys
> If the keys are numbers up to 10^6, a plain array is almost a hundred times faster than a map [[book:GCP:81|(p. 67)]].

### Check yourself

**1. Predict the result.**
A table with the identity hash has 11 buckets. The keys 11, 22, 33 and 44 are inserted. How many buckets hold keys, and how long is the longest chain?

<details class="answer">
<summary>Show answer</summary>

One bucket (number 0, since each key leaves remainder 0 when divided by 11) holds all four keys, so the longest chain has length 4.

</details>

**2. Find the bug.**
A program counts pairs with `unordered_map<long long, int> cnt;` and it passes all the examples but fails on the judge with "time limit exceeded" at n = 2·10^5. The inputs contain many multiples of one large number. What went wrong, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

The judge's tests were built against the library's integer hash, using the known bucket count. All the keys fall into the same bucket, so each operation walks a long chain and the total is quadratic. Fix: use a hash with a random start (`unordered_map<long long, int, SplitMix64>`) or sort the keys and count runs.

</details>

**3. Choose the tool.**
You must answer "how many numbers in this fixed list equal 17?" for 10^5 different questions. Which is best: `unordered_map`, `map`, or a sorted vector with two binary searches?

<details class="answer">
<summary>Show answer</summary>

A sorted vector with `lower_bound` and `upper_bound` (or `equal_range`): the list is fixed, the cost is O(log n) per question with a guaranteed bound, and there is nothing to attack. A map would also work. An unordered_map adds the attack risk for no gain.

</details>

**4. Complexity.**
What does `reserve(10^6)` cost, and what does it save?

<details class="answer">
<summary>Show answer</summary>

It costs O(buckets) once, about a million steps and a few megabytes. It saves the 15 or so rehashes that would happen as the table grows from 1 to 10^6 elements, each of which moves every key already in the table.

</details>

**5. Why the cast?**
In `PairHash`, why are both halves cast to `unsigned` before they are combined?

<details class="answer">
<summary>Show answer</summary>

A negative `int` converted to a 64-bit number fills the upper 32 bits with ones, which would overwrite the first half. Casting to `unsigned` first gives a 32-bit pattern that is widened with zeros, so the two halves sit in separate halves of the 64-bit number.

</details>

**6. Design.**
Why is it not enough to add a fixed constant to the key before mixing, instead of the clock value?

<details class="answer">
<summary>Show answer</summary>

A fixed constant is in the source code. An attacker who reads your program (on a judge with open hacking) can compute keys that collide after the mix, and the test is written once and works every run. A clock value changes each run, so no fixed test can aim at it.

</details>

### Variants and extensions

- `unordered_set`. The same table with no values. The same traps and the same fixes apply.
- **A custom equality.** The fourth template argument is the equality test. Almost never needed: the hash is where the work is.
- `gp_hash_table`. A faster hash table from the GNU extensions, with the same attack problem and the same cure. It is outside the standard.
- **Counting with a map.** An ordered `map` uses at most `O(log n)` key comparisons per lookup or single-key insertion. Hash collisions cannot slow it down because it uses no hash table. For long string keys, include the cost of comparing common prefixes.

### What to practise next

- **Drill 1:** run `hash-sizes` on your machine and compare with the list above.
- **Drill 2:** write the `samekey` program with `map<long long,int>` and time it against the hash version on a 2·10^5 input.
- **Drill 3:** write `PairHash` from memory and use it for `unordered_set<pair<int,int>>`.

### Quick recap

- A hash table sends each key to a bucket by `hash % buckets`. Chains in one bucket cost a walk.
- libstdc++ hashes an integer to itself and uses prime bucket counts, so a test setter can make every key land in one bucket.
- The attack run measured 347 million comparisons for 20,000 hostile keys, against 20,010 for friendly ones.
- Defend with SplitMix64 plus a clock start, and call `reserve` and `max_load_factor` before inserting.
- There is no hash for `pair`: write one that packs the halves with unsigned casts.
- For offline counting, sorting the keys is simpler and cannot be attacked. An unordered_map has no useful order, so sort before you print.
