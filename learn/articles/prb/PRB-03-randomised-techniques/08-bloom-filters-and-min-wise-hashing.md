---
id: PRB-03.08
title: "Bloom filters and min-wise hashing"
level: L6
hard: true
prereqs: [PRB-03.07]
cues: ["Bloom filter", "false positive rate", "membership in little memory", "min-hash", "Jaccard similarity", "count distinct values in a stream"]
---

> [!story] A web crawler with a short memory
> A crawler has met a billion page addresses. Before fetching a new one, it must ask "have I seen this?" A set holding a billion strings needs many gigabytes.
>
> But a small mistake costs little here. Skipping one new page now and then is fine. Fetching a page twice wastes a moment. The one thing you cannot have is forgetting a page you truly saw, again and again.

Two tools trade exactness for space. A **Bloom filter** answers "have I seen it?". **Min-wise hashing** answers "how alike are these two collections?". Both are built from random hash functions.

### The picture: stamps on a card

> [!picture] A row of boxes, stamped by every guest
> A club has a card with a row of small boxes, all blank. Each member who joins gets three box numbers from their name and stamps those three. To check a name, you look at its three boxes. If one is blank, that person never joined. If all three are stamped, they probably did.
>
> | At the club | In the filter |
> |---|---|
> | the card | a bit array of length $m$ |
> | a member's name | a key |
> | the three numbers | $k$ hash positions |
> | stamping | setting a bit to 1 |
> | a blank box | a certain "no" |
> | all three stamped | "maybe" |

**Where the picture breaks.** A real stamp might be removed if someone leaves. A filter cannot clear a bit, because other keys may share it.

> [!picture] One shuffled list of films
> A second picture helps min-wise hashing. Two friends each have a list of films. Shuffle all film titles into one long random order. Each friend reports the title from their own list that comes first. How often do they report the same film?
>
> | With the films | With hashes |
> |---|---|
> | one random shuffle of titles | one hash function |
> | a friend's first title | the minimum hash of a set |
> | same answer for both | the minima agree |

**Where this picture breaks.** A shuffle of every title is perfectly fair. A hash function is only nearly fair, and the guarantee is only as good as its mixing.

### The idea in plain words

The filter stores only marks, never the keys. A key that was inserted finds all its marks. A stranger finds them only by accident. For similarity, each set is squeezed into a few numbers: the smallest hash under each of several random functions.

### A tiny example by hand

Sixteen bits, three positions per key. Insert 11, 22, 33 and 44.

> [!pause] Predict
> Twelve positions were stamped. Why are fewer than twelve bits set?
>
> <details class="answer">
> <summary>Positions repeat</summary>
>
> Some keys land on a bit that another key already set.
>
> </details>

{{trace: PRB-03/08.trace.md}}

Look at the sentence after the table. Key 101 was never inserted, yet all three of its bits are set. That is a **false positive**. Key 100 meets a zero and is correctly refused.

![Sixteen bits after four inserts: key 101 finds all its bits on.](img/08.svg)

### The precise version

**Filter.** Keep $m$ bits, all 0, and $k$ hash functions. To insert $x$, set bits $h_1(x), \ldots, h_k(x)$. To query $y$, answer "maybe" when all $k$ bits are 1, otherwise "no".

{{code: PRB-03/bloom.hpp region=bloom}}

The code uses two hashes and takes positions `first + i * step`. This **double hashing** gives as many positions as needed at the price of two.

### Why there are no false negatives

Inserting only turns bits on. So once $x$ has set its $k$ bits, they stay on. A later query for $x$ finds them all. This is a **proof**, not a probability.

### How often is a stranger accepted?

After $n$ insertions, one particular bit is still 0 if all $kn$ stamps missed it. With ideal random hashes that has chance $(1 - 1/m)^{kn}$, close to $e^{-kn/m}$. A stranger needs $k$ set bits. Treating them as independent gives the usual estimate

$$P(\text{false positive}) \approx \big(1 - e^{-kn/m}\big)^k.$$

In words: the fraction of bits that are on, raised to the number of checks. The independence step is an approximation, not a theorem. The function `false_positive_estimate` above is this formula.

The estimate has a sweet spot. More checks make a stranger pass less often, but also fill the array. The best number is $k = (m/n)\ln 2$, at which half the bits are on and the false rate is about $0.6185^{m/n}$.

**Measured.** With $m = 10{,}000$, $n = 1{,}000$ and 200,000 stranger queries:

| $k$ | Measured | Estimate | $(kn/m)^k$ |
|---:|---:|---:|---:|
| 1 | 0.0961 | 0.0952 | 0.1000 |
| 3 | 0.0178 | 0.0174 | 0.0270 |
| 7 | 0.0078 | 0.0082 | 0.0823 |
| 14 | 0.0180 | 0.0190 | 111 |

The best $k$ here is $10 \ln 2 \approx 7$, and the measured rate bottoms out there. The last column is the simpler bound in [[book:ADM:197|ADM §6.4 (p. 182)]]. It assumes no two stamps overlap, so it is a ceiling. At large $k$ it exceeds 1 and says nothing.

> [!pause] Recap
> A blank bit means certain absence. All bits set means maybe. What happens to the false rate if you keep inserting past the planned $n$?
>
> <details class="answer">
> <summary>It climbs toward 1</summary>
>
> More bits turn on, until nearly every query passes.
>
> </details>

### Example problem E1: how big should the filter be?

> You expect a million keys and can accept one false positive in a hundred.

At the best $k$ the false rate is $0.6185^{m/n}$. Solve $0.6185^{m/n} = 0.01$, which gives $m/n \approx 9.6$. Use about 9.6 million bits, 1.2 MB, with $k = 7$. A set of a million 40-byte strings takes over 40 MB. The price is one wrong "maybe" per hundred strangers.

**What you cannot do.** You cannot list the keys, or delete one. A variant with small counters instead of bits supports deletion, at several times the space.

### Min-wise hashing: how alike are two sets?

The **Jaccard similarity** of sets $A$ and $B$ is

$$J = \frac{|A \cap B|}{|A \cup B|}.$$

In words: the shared part as a fraction of everything either has. Hash every element with one random function and keep the minimum of each set.

**The key fact.** $P(\min h(A) = \min h(B)) = J$, when the hash orders the elements like a random shuffle.

**Why.** Consider the element of $A \cup B$ that comes first. Every element of the union is equally likely to be it. The two minima agree exactly when that element is in both sets. So the chance is $|A \cap B| / |A \cup B|$. A test program checked this over **every** ordering of small universes, and the fraction matched $J$ in each case.

One function gives a yes or no. Use $k$ functions and report the fraction that agree.

{{code: PRB-03/minhash.hpp region=signature}}

The fraction is the average of $k$ independent yes-or-no values with mean $J$, so its standard deviation is $\sqrt{J(1-J)/k}$. For $A = \{1..6\}$ and $B = \{3..8\}$, $J = 4/8 = 0.5$. The trace shows estimates for growing $k$: with 4 slots any answer is a multiple of 0.25, and by 4096 slots it is within 0.002. With $k = 64$, a typical error is about 0.06.

Why use it when you could count the intersection exactly? Because each set is stored as $k$ numbers, however large it is. To search millions of documents for near-copies, you compare short signatures.

### Example problem E2: how many different values went past?

> A stream of values flies by, with many repeats. You have memory for a few numbers. Estimate how many **distinct** values there were.

Hash each value to a number in $[0, 1)$. A repeat hashes to the same number, so only distinct values matter. With $d$ distinct values, the smallest hash is about $1/(d+1)$. So one over the minimum is a guess for $d$.

One minimum is very noisy. In a test with $d = 1{,}000$, the middle 80 % of 2,000 guesses ran from 444 to 9,824. Keeping the $k = 64$ smallest and guessing $(k-1)$ divided by the 64th smallest gave 855 to 1,165. The single-minimum idea is from [[book:ADM:202|ADM §6.6 (p. 187)]]; treat it as a rough signal, and keep several minima when the number matters.

### Combining summaries

Both structures can be merged without the original data, which is why large systems like them.

Two filters with the same $m$, $k$ and hash functions can be joined bit by bit with OR. The result is exactly the filter you would get by inserting both key sets into one. Its false rate is that of the larger combined set, so size for the total. AND is not the intersection: a bit can be set in both by two different keys. It only gives a filter that still answers "maybe" for every shared key.

Two min-hash signatures made with the same functions can be joined by taking the smaller value in each slot. That is exactly the signature of the union, because the minimum of a union is the smaller of the two minima. So many machines can each summarise their own part, and one machine combines the summaries afterwards.

### What it costs

| Structure | Memory | Time per item | Error |
|---|---|---|---|
| Bloom filter | $m$ bits | $k$ hashes | false "maybe" only |
| Min-hash signature | $k$ words per set | $k$ hashes | standard deviation $\sqrt{J(1-J)/k}$ |
| $k$ smallest hashes | $k$ words | $O(\log k)$ | about $1/\sqrt{k}$ relative |

### Worked example: counting frequent items

A filter only says "seen or not". Sometimes you want to know **how often** a value came by, and again without storing all of them. Take a table with $d$ rows and $w$ counters per row, and one hash function per row. Each arriving value raises one counter in every row. When asked, take the **smallest** of its $d$ counters.

This is a **count-min sketch**. The answer is never too small, since each counter contains all copies of the value. It can be too large if others landed on the same counter. Taking the minimum picks the row with the least disturbance.

With $N$ values in total, a counter receives on average $N/w$ foreign ones. By Markov's bound, more than $2N/w$ happens with chance at most one half per row. With ten rows that is below one in a thousand.

Small numbers: a million values, $w = 2{,}000$ and $d = 10$. That is 20,000 counters. The error is at most 1,000, except in one case of a thousand. For a value that occurred 50,000 times this is excellent. For one that came three times it says nothing.

### Where the picture breaks

Both rest on hashes that behave like random ones. A fixed public hash can be fooled: an opponent builds keys that fill the filter, or items whose minima coincide. Salt the hashes when input is untrusted, as in [[PRB-03.06]].

### Mistakes and misconceptions

> [!watch] Taking "maybe" for "yes"
> A key that was never inserted can find all its marks set by others. If you then say "the user exists", somebody gets a wrong answer. "No" is certain, "maybe" is not. Look it up in the real data if an error is expensive.

> [!watch] Clearing marks when deleting
> Keys 11 and 22 share the mark 5. You delete 11 and clear 5, and from now on the filter says "no" about 22, although it is there. The certain "no" was the whole value of the filter. For deletions use counters instead of single marks.

> [!watch] Too many functions
> With 20 marks per key, an array of 100 places is nearly full after ten keys, and every stranger finds all marks. The best number is about `0.69 · m / n`, here `0.69 · 10`, so 7. More makes it worse again.

> [!watch] Not planning for growth
> A filter with 10 places per key has about 1 % false hits. If ten times as many keys come, there is one place per key, and nearly every question is answered "maybe". Size it for the largest number of keys, or start a second filter.

> [!watch] Different functions for the two sets
> The smallest hash of A under function 1 and that of B under function 2 say nothing about each other. Even two equal sets then look different. Both sets must use the **same** list of functions, so agree on the salts first.

> [!watch] Reading one match as the similarity
> A single function says "equal" or "not equal", so 0 or 1. For sets with the similarity 0.4 that is wrong each time. Take 100 functions; the share of matches is then near 0.4, usually within 0.05.

> [!watch] Wanting to see frequencies
> A word that occurs a thousand times has the same hash each time, and the minimum does not change. Min-hash compares **sets**. For frequencies you need a table of counters.

### Check yourself

**1. True or false.** A Bloom filter can say "no" about an inserted key.

<details class="answer">
<summary>Bits only turn on</summary>

False. Its marks were set and are never cleared, so all of them are found.

</details>

**2. Compute.** $m = 100$, $k = 1$, $n = 10$. Roughly what fraction of bits is 0?

<details class="answer">
<summary>Exponential</summary>

About $e^{-0.1} \approx 0.90$.

</details>

**3. Compute.** $A = \{1,2,3\}$, $B = \{2,3,4,5\}$. Find $J$.

<details class="answer">
<summary>Intersect and unite</summary>

`2/5`: 2 and 3 are common, and there are five different elements in all.

</details>

**4. Explain.** Why does the minimum hash pick a uniform element of the union?

<details class="answer">
<summary>Symmetry</summary>

A random ordering favours no element, so each is first with equal chance.

</details>

**5. Predict.** What does the filter answer for any key when all bits are 1?

<details class="answer">
<summary>Always maybe</summary>

"Maybe", for every key. Then the filter tells you nothing any more.

</details>

**6. What changes if** you need exact answers?

<details class="answer">
<summary>Keep the keys</summary>

Use a hash set. A filter can stand in front of it, to skip most lookups for strangers.

</details>

**7. How much** does quadrupling $k$ reduce the min-hash error?

<details class="answer">
<summary>Square root</summary>

It halves the standard deviation, which falls like `1 / √k`.

</details>

### Change one thing

Use a filter as a gate in front of a slow disk set. Only "maybe" answers reach the disk. With a 1 % false rate and 99 % strangers, disk reads fall from every query to about 2 % of them. The filter never loses a true key, so correctness is untouched.
