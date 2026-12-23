---
id: PRB-02.05
title: "Inversions and cycles of random permutations"
level: L5
hard: false
prereqs: [PRB-02.04]
cues: ["random permutation", "expected number of inversions", "expected number of cycles", "minimum swaps to sort", "gift exchange circles", "shuffle then sort"]
---

> [!story] The secret gift circle
> A club of 10 people draws names from a hat. Each person gives a present to the name drawn, and anyone may draw themselves. Following who gives to whom, the members split into closed circles. How many circles should you expect? How likely is one very long circle?
>
> There are 3,628,800 possible draws. With 100 members the number of draws has 158 digits.

Listing the permutations is hopeless past about n = 11. Every answer in this lesson comes from a single question about one person, one pair or one circle.

### Two measures of a shuffle

A **permutation** of `n` items is an ordering of the numbers 1 to `n`. Two quantities come up again and again.

- An **inversion** is a pair of positions whose values are in the wrong order. It measures how far the list is from sorted, in neighbouring swaps.
- A **cycle** is a closed circle found by repeatedly jumping from position `i` to position `p[i]`. It measures how far the list is from sorted, in **any** swaps.

For `p = [3, 4, 5, 2, 1, 6]`, start at 1: it holds 3, position 3 holds 5, and position 5 holds 1. That is one circle of length 3. Positions 2 and 4 form a circle of length 2, and 6 stays alone.

![The permutation 3 4 5 2 1 6 drawn as three circles of arrows with lengths 3, 2 and 1.](img/05.svg)

### The picture: circles of dancers

> [!picture] Hands around the floor
> Every dancer points with one hand at another dancer, and exactly one hand points at each dancer. Follow the hands and you must come back to where you began. The floor splits into rings.
>
> | On the dance floor | In the permutation |
> |---|---|
> | a dancer | a position `i` |
> | the pointing hand | the value `p[i]` |
> | a ring | a cycle |
> | a ring of one, pointing at itself | a fixed point |
> | asking two dancers to swap targets | a swap, which splits or merges rings |

**Where the picture breaks.** Rings say nothing about inversions. Two permutations with the same rings can have very different inversion counts, because inversions compare positions by their order in the row.

### The idea in plain words

For inversions, ask one question per pair: are these two in the wrong order? For cycles, ask one question per person: how long is my ring? Both answers are easy probabilities. Linearity adds them.

### A tiny example by hand

All 24 permutations of 4 items. Count the cycles of each length.

> [!pause] Predict
> Which length do you expect to see most often per permutation?
>
> <details class="answer">
> <summary>Length 1</summary>
>
> Short rings are common. On average there is one fixed point, half a 2-cycle, a third of a 3-cycle and so on.
>
> </details>

{{trace: PRB-02/05.trace.md}}

The third column is the average number of cycles of each length: 1, 1/2, 1/3 and 1/4. The last column shows something cleaner still. For every length `k`, on average exactly **one** person sits in a ring of that length.

### The precise version

**Inversions.** For any pair of positions, swapping the two values is a one-to-one matching between permutations with the pair in order and out of order. So the chance is 1/2, and

$$E[\text{inversions}] = \binom{n}{2} \cdot \frac{1}{2} = \frac{n(n-1)}{4}.$$

In words: on average half of all pairs are wrong.

**The ring of one person.** For every `k` from 1 to `n`,

$$P(\text{person 1 is in a ring of length } k) = \frac{1}{n}.$$

**Cycles of length k.** `n` people each sit in such a ring with chance 1/n, so on average 1 person does. A ring holds `k` people, so the expected number of rings is $1/k$. Adding over `k` gives the harmonic number

$$E[\text{cycles}] = H_n = 1 + \tfrac{1}{2} + \cdots + \tfrac{1}{n}.$$

{{code: PRB-02/cycles.hpp region=solve}}

**Swaps to sort.** A ring of length `L` needs `L − 1` swaps. So the fewest swaps to sort is `n` minus the number of rings, and its expected value is $n - H_n$. For n = 3 that is 7/6.

**A very long ring.** At most one ring can be longer than `n/2`. So for $k > n/2$, "there is a ring of length k" has chance exactly $1/k$, the expected number of such rings. Summing gives $H_n - H_{\lfloor n/2 \rfloor}$. For 10 people it is 1627/2520, about 0.646. As `n` grows it tends to the natural log of 2.

### Why it works

> [!why] Build the ring one hand at a time
> Follow hands from person 1. At each step, every still unpointed target is equally likely.

**What is being proved.** Person 1 is in a ring of length `k` with chance 1/n.

**Steps.** For a ring of length `k`, the first `k − 1` hands must each reach someone new, not person 1. The first does so with chance $(n-1)/n$. The second has `n − 1` targets left and must again avoid person 1: $(n-2)/(n-1)$. And so on. Then hand number `k` must point back at person 1, with chance $1/(n-k+1)$. The product is

$$\frac{n-1}{n} \cdot \frac{n-2}{n-1} \cdots \frac{n-k+1}{n-k+2} \cdot \frac{1}{n-k+1} = \frac{1}{n}.$$

In words: the factors cancel in a chain, and only 1/n is left.

**Why the expected inversions formula is safe.** The matching "swap the two values" changes only that pair's order relative to each other. It pairs every permutation with exactly one other, so both halves are equally large.

**Why** `L − 1` **swaps.** Each swap changes the number of rings by exactly one, up or down. Sorted order has `n` rings. Starting with `c` rings needs at least `n − c` swaps. Swapping the targets of two people in the same ring splits it, so `n − c` swaps are enough.

### What it costs

The formulas are O(n) for harmonic sums, or O(1) for inversions. Listing permutations is O(n! · n). At n = 20 that is about 5·10^19 operations. For very large `n`, $H_n$ is close to $\ln n + 0.5772$, so 10^9 items need only a short formula.

### Example problem E1 · Erased numbers

> A permutation of 1..n was written down, then some entries were erased and shown as 0. The erased values are put back in a random order, all orders equally likely. Print the expected number of inversions. `n ≤ 2000`.

**Split the pairs by what you know.** Every pair of positions is one of three kinds.

| Kind | Chance of being inverted | How to sum |
|---|---|---|
| known, known | 0 or 1 | compare them |
| erased, erased | 1/2 | `h(h−1)/4` for `h` holes |
| known, erased | depends on the value | count missing values |

For a known value `v` with a hole **before** it, the hole's value is a random missing value. The pair is inverted if that value exceeds `v`: chance (missing values above `v`)/`h`. For a hole **after** it, the chance is (missing values below `v`)/`h`.

Scan from left to right, counting holes seen so far. Each known value needs one binary search in the sorted missing list.

{{code: PRB-02/holes.hpp region=solve}}

**Sample.** For `4 0 0 1` the missing values are 2 and 3. The value 4 is above both, and 1 below both. Every known–hole pair is inverted: 4 pairs. The known–known pair adds 1 and the two holes add 1/2. The total is 5.5. Listing both fillings gives the same.

The known–known loop is O(n²). For larger `n`, a Fenwick tree from the range-query article (DS-07) counts those pairs in O(n log n).

### Two famous uses of the long ring

**The hundred lockers.** A room has 100 lockers, each holding one of 100 name tags in random order. Each of 100 people may open 50 lockers to find their own tag, without talking afterwards. All must succeed. Opening at random, one person succeeds half the time, and all of them with chance $2^{-100}$.

A better plan: open the locker with your own number, then the locker named by the tag inside, and so on. You are walking your ring. You succeed exactly when your ring has length at most 50. So **everyone** succeeds when no ring is longer than 50, with chance $1 - (H_{100} - H_{50})$, about 0.31. One formula from this lesson turns a hopeless game into a fair chance.

**Making a random permutation.** Contest tests often need one. Walk `i` from 0 to `n − 1` and swap position `i` with a random position from `i` to `n − 1`. There are $n \cdot (n-1) \cdots 1$ equally likely runs, and each gives a different order. So every order has chance $1/n!$. `std::shuffle` does this for you.

**Two people in one ring.** Start at person 1 and follow hands. The ring of person 1 has length `k` with chance `1/n` for each `k`. Person 2 is one of the other `n − 1` people, so it lies in that ring with chance $(k-1)/(n-1)$. Averaging over `k` gives $\frac{1}{n} \sum_{k=1}^{n} \frac{k-1}{n-1} = \frac{1}{2}$. No listing is needed.

### Where the picture breaks

The rings cover average and existence questions well. They do not tell you the chance that two particular people share a ring, without a fresh count. That chance is exactly 1/2 for any two different people once there are at least two, which the pictures do not suggest. A ring can also be cut by adding one more person, which needs the sequential build, not the picture.

Permutations that are not uniform break every formula here. A shuffle that only swaps neighbours a few times is nowhere near uniform.

### Mistakes and misconceptions

> [!watch] Using n²/4 for inversions
> Pairs are `n(n−1)/2`, not `n²/2`. For n = 3 the answer is 1.5.

> [!watch] Counting cycle length as cycles
> A ring of length 5 is one cycle but five people. Divide by `k` when you move from people to rings.

> [!watch] Forgetting the pairs of a known and an unknown place
> In `4 0 0 1` the zeros stand for 2 and 3. The pair 4 and 1 counts 1, the two unknown ones 0.5. But 4 stands before both unknown places and is larger, and 1 stands after them and is smaller: 4 more. The total is 5.5, not 1.5.

> [!watch] Using h(h−1)/2 for hole pairs
> Holes are random, so only half of those pairs are inverted. For three holes that is 1.5, not 3.

> [!watch] Assuming rings are independent
> "Ring of length 6" and "ring of length 7" cannot both happen among 10 people. Adding chances is fine; multiplying them is not.

> [!watch] A shuffle that is not fair
> Each place is exchanged with **any** place. For 3 cards this gives `3³ = 27` equally likely runs for 6 orders, and 27 is not divisible by 6. So some orders are more frequent. Exchange place `i` only with a place from `i` to the end.

> [!watch] Counting cycles by their chance only once
> The chance that a given person stands in a cycle of length 3 is `1/n`. The expected number of **persons** in such cycles is therefore 1. The number of **cycles** is a third of that, since each has three members. If you leave out the division, you count every ring three times.

### Check yourself

**1. Compute.** Expected inversions of a random permutation of 5.

<details class="answer">
<summary>Half the pairs</summary>

$10 \cdot \frac{1}{2} = 5$.

</details>

**2. Compute.** Expected fewest swaps to sort 3 items.

<details class="answer">
<summary>n minus H</summary>

$3 - (1 + \frac{1}{2} + \frac{1}{3}) = \frac{7}{6}$.

</details>

**3. Predict.** What is the expected ring length of person 1 among 3?

<details class="answer">
<summary>Uniform over 1, 2, 3</summary>

Each length has chance 1/3, so it is 2. In general it is $(n+1)/2$.

</details>

**4. Find the bug.** A solution answers "expected cycles of length 3 among 2 people" as 1/3.

<details class="answer">
<summary>Range</summary>

No ring can be longer than `n`. The expected count is 0. The code limits `k` by `n`.

</details>

**5. True or false.** "A permutation with no inversions has `n` cycles."

<details class="answer">
<summary>Only one such</summary>

True. Only the sorted order has none, and every item then points at itself.

</details>

**6. Explain it back.** Why are cycles of length k expected 1/k and not k/n?

<details class="answer">
<summary>Rings versus people</summary>

On average one person sits in a length-`k` ring. Each such ring holds `k` people, so there are 1/k rings.

</details>

**Change one thing.** Forbid anyone from drawing their own name. The draws are then **derangements**, a smaller set. Predict whether the expected number of cycles rises or falls. It falls, since fixed points disappear. But every formula above must be recounted for that new set, because "uniform over all permutations" was used in every proof.

### Book shelf for this lesson

[[book:CM:400|Concrete Mathematics §8.2 (p. 387 printed)]] defines variance, then studies fixed points of a random permutation. [[book:MCS:890|MCS §19.5]] counts the hats returned correctly. The fixed-point count returns in [[PRB-02.06]], this time asking how much it varies.
