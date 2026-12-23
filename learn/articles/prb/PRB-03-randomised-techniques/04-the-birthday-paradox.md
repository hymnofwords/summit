---
id: PRB-03.04
title: "The birthday paradox"
level: L6
hard: true
prereqs: [PRB-03.03]
cues: ["birthday paradox", "collision among random values", "square root of the range", "how wide must a hash be", "find two subsets with the same sum", "fingerprints collide"]
---

> [!story] The modulus that looked huge
> You hash 200,000 strings modulo $10^9 + 7$. There are a billion possible values and only two hundred thousand strings. The chance of two equal hashes feels tiny.
>
> It is close to certain. The program fails on test after test, and nothing in the code looks wrong.

Your intuition counts **strings** against **values**. Collisions are decided by **pairs** of strings. Two hundred thousand strings make twenty billion pairs.

### The picture: a party

> [!picture] Count handshakes, not guests
> At a party of $k$ guests, every pair could share a birthday. Think of each pair as one lottery ticket with a $1/365$ chance to win. The number of tickets grows like $k^2/2$, much faster than the number of guests.
>
> | At the party | In the program |
> |---|---|
> | a guest | a hashed item |
> | a birthday | its hash value |
> | the 365 days | the number of possible values $d$ |
> | two guests with one birthday | a collision |
> | a handshake | a pair that might collide |

**Where the picture breaks.** Pairs are not independent: if Ana matches Ben and Ana matches Cy, then Ben matches Cy. So you cannot plainly multiply chances pair by pair. The exact calculation goes guest by guest instead.

> [!picture] A shared coat rack
> The second picture is a shared coat rack with $d$ numbered hooks. Each arriving coat picks a hook at random. The question is when two coats first end up on one hook.
>
> | At the rack | In the program |
> |---|---|
> | hooks | hash values |
> | coats hanging | items inserted so far |
> | a doubled hook | first collision |

**Where this picture breaks.** A person would look and choose an empty hook. Random values do not look, which is exactly the point.

### The idea in plain words

Guest number one can have any birthday. Guest two must miss one day, guest three must miss two, and so on. Multiply the chances of missing. The product drops quickly, because it loses a little more at every step, and the steps add up.

### A tiny example by hand

With 3 guests and 365 days, the chance that all differ is $\frac{365}{365} \cdot \frac{364}{365} \cdot \frac{363}{365}$. That is about 0.9918, so a shared birthday has chance 0.8 %.

> [!pause] Predict
> How many guests make a shared birthday more likely than not? Guess before reading on.
>
> <details class="answer">
> <summary>Twenty-three</summary>
>
> Most people guess near 180. The answer is 23, because 23 guests make 253 pairs.
>
> </details>

{{trace: PRB-03/04.trace.md}}

At 23 the chance that all differ drops below one half. At 70 it is below one in a thousand. Look at the second table. The threshold follows $1.18\sqrt{d}$, and for $d = 10^9 + 7$ it is only about 37,000 items.

![Five guests make ten pairs; twenty-three guests make 253.](img/04.svg)

### The precise version

With $k$ items drawn independently and uniformly from $d$ values,

$$P(\text{all different}) = \prod_{i=0}^{k-1}\Big(1 - \frac{i}{d}\Big).$$

In words: item $i + 1$ must avoid the $i$ values already used. For $k > d$ the product contains a zero, which is the pigeonhole principle.

{{code: PRB-03/birthday.hpp region=odds}}

Two estimates are worth knowing.

- **Expected colliding pairs:** $\binom{k}{2} / d$, by linearity of expectation, as in [[PRB-02.01]]. It reaches 1 near $k = \sqrt{2d}$.
- **Half-way point:** $k \approx 1.1774\sqrt{d}$.

### Why it works

> [!why] Turn a product into a sum
> Each factor $1 - x$ is at most $e^{-x}$. So the product is at most $e$ raised to a sum, and the sum is the number of pairs over $d$.

**Upper bound.**

$$\prod_{i=0}^{k-1}\Big(1 - \frac{i}{d}\Big) \le \exp\Big(-\sum_{i=0}^{k-1} \frac{i}{d}\Big) = \exp\Big(-\frac{k(k-1)}{2d}\Big).$$

This uses $1 + x \le e^x$ for every real $x$, which holds because the curve $e^x$ lies above its tangent line $1 + x$ at zero. So the chance of **no** collision falls below $1/2$ once $k(k-1) \ge 2d\ln 2$, which gives $k \approx \sqrt{2 d \ln 2} = 1.1774\sqrt d$.

**The other direction.** A collision is the union of the events "items $i$ and $j$ agree", each of chance $1/d$. By the union bound,

$$P(\text{some collision}) \le \binom{k}{2}\frac{1}{d}.$$

In words: the chance is at most the expected number of colliding pairs. This is the safe formula to use when you want to **avoid** collisions, because it never underestimates the risk.

**Check on the example.** For $k = 23$, $d = 365$: the exact chance of no collision is 0.4927. The exponential bound is $e^{-253/365} = 0.5000$, a ceiling, as promised.

The same $\sqrt d$ rule appears in [[book:MCS:798|MCS §17.4 (p. 790)]] and in [[book:CLRS:202|CLRS §5.4.1]], which also shows the indicator estimate.

### Choosing a hash width

To keep the chance of **any** collision below $\delta$ among $n$ items, you want $\binom{n}{2} / d \le \delta$, so $d \ge n^2/(2\delta)$. The number of bits is about $2 \log_2 n + \log_2(1/\delta)$.

The third table applies it to 200,000 items. A width near $10^9$ gives a bound of 20, which says nothing: in truth a collision is all but certain. A width of $2^{61}$ gives $8.7 \cdot 10^{-9}$.

The nuance matters. If your program compares only pairs that it chooses, say $q$ equality tests, the risk is about $q/d$. If it puts **all** items into one set and asks whether any two agree, the risk is about $n^2/(2d)$. A 32-bit mask is fine for a handful of comparisons and hopeless for a set of 200,000. In a test with random 32-bit values, the first repeat arrived at draw 100,365.

> [!pause] Recap
> Single comparisons risk $1/d$. All-pairs risk $n^2/(2d)$. Which applies if you insert $10^5$ fingerprints into a `set` and count distinct ones?
>
> <details class="answer">
> <summary>All pairs</summary>
>
> Every pair of items can merge wrongly, so the risk is about $10^{10}/(2d)$.
>
> </details>

### Example problem E1: the birthday attack

> You are given $n \le 62$ whole numbers below $m \le 10^{12}$. Find two **different** subsets whose sums agree modulo $m$.

**First attempt.** List all $2^n$ subsets and look for two with one sum. For $n = 62$ that is $4.6 \cdot 10^{18}$, too many.

**Observation.** There are $2^n$ subsets and only $m$ sum values. If $2^n > m$, two must agree. More than that: random subsets collide after about $\sqrt{m}$ draws, about a million for $m = 10^{12}$. Keep each sum seen, with the mask that gave it.

{{code: PRB-03/birthday.hpp region=attack}}

The check `it->second != mask` matters: drawing the same subset twice is not a new subset. The pair is verified before it is reported. Note the cost: memory grows with the number of distinct sums, about $\sqrt m$ entries.

This is why a hash function that an attacker can query is at risk. To break a $b$-bit fingerprint, the attacker needs about $2^{b/2}$ tries, not $2^b$. The strings of [[STR-02.01]] with modulus near $10^9$ fall after some tens of thousands of random strings.

### Example problem E2: when does the search collide?

> A search walks states of a puzzle and stores 8-byte fingerprints, expecting $10^7$ states. Is one 64-bit fingerprint enough?

The bound is $\binom{10^7}{2} / 2^{64} \approx 5 \cdot 10^{13} / 1.8 \cdot 10^{19} \approx 2.7 \cdot 10^{-6}$. Yes. With 32-bit fingerprints the same formula gives $10^4$, so collisions are certain, and the search would silently skip new states.

### Example problem E3: how large is the hidden pool?

> A service hands out random ticket numbers from a pool of unknown size $d$. You may ask for tickets. Estimate $d$ without seeing the whole pool.

**First attempt.** Ask until you have seen everything. That takes more than $d$ requests.

**Observation.** The first repeat already carries information about $d$. It arrives after about $\sqrt{\pi d / 2}$ draws on average, about 25 for a year of birthdays. If your first repeat comes at draw $k$, then $d$ is of the order of $k^2/2$.

One run is a very rough guess, because the draw of the first repeat varies widely. Repeat the experiment many times and average $k^2$. That average is close to $2d$, so half of it estimates $d$. A hundred runs cost about $2{,}500$ requests for a pool of 365, and about $125{,}000$ for a pool of a million.

The same square root drives cycle-finding methods in number theory: a sequence that looks random inside a hidden set of size $d$ repeats after about $\sqrt d$ steps.

### Three of a kind

To see **three** items share one value you need more. The expected number of colliding triples is $\binom{k}{3} / d^2$, which reaches 1 near $k = (6d^2)^{1/3}$, so of the order of $d^{2/3}$. For $d = 365$ that is about 93 by this estimate. The same pattern holds for any fixed number of equal items: rarer events need more items, but still far fewer than $d$.

### Worked example: neighbours count as well

When does some pair have birthdays on the same day **or on two days in a row**? Now each pair has about three chances in 365. The number of pairs needed falls to a third, and so the number of people falls by the factor $\sqrt 3$: $23 / 1.73 \approx 13.3$. The exact calculation says that 13 people have chance 0.483 and 14 people 0.537. So 14.

This way of thinking is worth more than any exact formula: **count the pairs, multiply by the chance of one pair, and look where the result comes near 0.7.** With $k = 23$ there are 253 pairs, and $253/365 = 0.69$.

### Unequal days make it worse

If some days are more frequent than others, collisions come **earlier**. The chance that two people match is the sum of the squares of the day chances. With two equally likely days that is $0.25 + 0.25 = 0.5$. With 0.9 and 0.1 it is $0.81 + 0.01 = 0.82$.

For hashing this means: a function that prefers some values loses more than its table size suggests. The effective size is one divided by the sum of squares. Here $1/0.82 = 1.22$ days in place of 2.

### Where the picture breaks

The model assumes each value is equally likely. Real birthdays cluster in some months, and poor hash functions favour some outputs. Clustering only **raises** the collision chance, so the square-root rule is the optimistic case.

### Mistakes and misconceptions

> [!watch] Comparing items with values
> "200,000 is far below $10^9$" ignores the 20 billion pairs. Compare $n^2/2$ with $d$.

> [!watch] Using the pair estimate as an exact chance
> When $\binom{n}{2} / d$ exceeds 1 it is not a probability. It only says collisions are very likely.

> [!watch] Trusting a 32-bit mask for a set
> Random 32-bit values repeat with even odds after about 77,000 draws. Use 64 bits.

> [!watch] Using the formula for values that are not random
> Running numbers 1, 2, 3 never collide, no matter how many there are. Birthdays of twins collide at once. The estimate holds only if each value is drawn independently and with the same chance.

> [!watch] Taking an item for its own twin
> In the search for two subsets with equal sums, the same subset may be drawn twice. The sums agree, and you print the same set two times. Compare the masks before you announce a hit.

> [!watch] Multiplying the chances of all pairs
> For 3 guests and 2 possible days, somebody must share a day: the chance of "all different" is 0. By pairs you get `(1/2)³ = 1/8`. The pairs influence each other. Go guest by guest: `1 · 1/2 · 0 = 0`.

> [!watch] Believing that further comparisons cost nothing
> A comparison of two hashes errs with a chance of 10^-9. For 10^5 words compared with each other that makes 5 · 10^9 pairs, and about five errors are to be expected. Count the comparisons first, then choose the size of the hash.

### Check yourself

**1. Compute.** How many pairs do 10 guests make?

<details class="answer">
<summary>Ten times nine over two</summary>

45: `10 · 9 / 2`.

</details>

**2. Estimate.** For $d = 10^{12}$, at what $k$ is a collision even odds?

<details class="answer">
<summary>Multiply 1.1774 by the root</summary>

At about `1.18 · √d = 1.18 · 10^6`.

</details>

**3. True or false.** With $d$ values, $d/2$ random items are needed to expect one collision.

<details class="answer">
<summary>Count pairs</summary>

False. About $\sqrt{2d}$ items suffice.

</details>

**4. Explain.** Why is the chance of no collision exactly zero for $k > d$?

<details class="answer">
<summary>Pigeonhole</summary>

One factor of the product is $1 - d/d = 0$, because there are more items than values.

</details>

**5. Predict.** You double $d$. How does the half-way $k$ change?

<details class="answer">
<summary>Square root</summary>

It grows by $\sqrt2$, about 41 %.

</details>

**6. What changes if** you only want a collision with **one particular** birthday?

<details class="answer">
<summary>Not all pairs</summary>

Only $k$ pairs matter, so you need about $d \ln 2$ items, 253 for 365 days.

</details>

**7. Find the bug.** A subset search returns whenever the sum was seen.

<details class="answer">
<summary>Check the mask</summary>

The same mask may be drawn again. Require the masks to differ.

</details>

### Change one thing

Fix the first list and draw a second list of $k$ values: when does some value appear in **both**? Now there are $k^2$ cross pairs rather than $\binom{2k}{2}$, and a collision is likely near $k = \sqrt{d \ln 2}$. This is the meet-in-the-middle version used to halve the exponent of a search.
