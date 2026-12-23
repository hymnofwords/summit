---
id: CMB-01.06
title: Binomial identities and the binomial theorem
level: L3
hard: false
prereqs: [CMB-01.05]
cues: ["sum of C(n, k) over k", "binomial theorem (x + y)^n", "sum of k * C(n, k)", "n * 2^(n-1)", "team with a captain", "hockey stick identity", "Vandermonde identity", "sum of squares of binomial coefficients", "prove by counting two ways", "even and odd subsets"]
---
> [!story] Two answers that must agree
> A youth club has 5 members. In how many ways can it send a delegation of any size to a meeting and name one member of the delegation as its speaker?
>
> One way to count: a delegation of k members can be chosen in C(5, k) ways, and its speaker in k ways. Adding over all sizes: 1 · 5 + 2 · 10 + 3 · 10 + 4 · 5 + 5 · 1 = 80.
>
> Another way: choose the speaker first, 5 ways. Each of the other 4 members either joins the delegation or not, 2^4 = 16 ways. So 5 · 16 = 80.
>
> Both answers count the same thing, so they must agree, for every club size n. That proves a formula: the sum of k · C(n, k) over all k equals n · 2^(n−1). The second form is a single power. For n = 10^18, the first form is a sum with 10^18 terms, and the second takes about 60 rounds of fast exponentiation. This section collects the formulas of this kind that come up most often, and shows how to prove and use them.

### The picture: the special guest

> [!picture] A party list with one guest of honour
> You are writing the guest list for a party, and one of your friends is the guest of honour. Every possible list falls into exactly one of two piles: the lists **with** the guest of honour and the lists **without**. You can count each pile separately and add.
>
> Or you plan the party the other way round: first you decide who is the guest of honour, and then the rest of the list. Counting the plans "list first, then guest of honour" and "guest of honour first, then the rest of the list" gives the same total, because they are the same plans.
>
> | At the party | In counting |
> |---|---|
> | The guest list | A subset of the n people |
> | The guest of honour | One fixed element, or one marked element |
> | Lists with or without the guest of honour | Splitting into two cases (Pascal's rule) |
> | "List first, then the guest of honour" | Sum over sizes k of k · C(n, k) |
> | "Guest of honour first, then the list" | n · 2^(n−1) |
> | Both plans give the same total | A combinatorial proof of an identity |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

An **identity** is an equation that holds for every allowed value of its variables. State the domain before using an identity. Binomial identities can be proved by algebra, but the shortest proofs are usually by counting: describe one set and count it in two ways, as in [[CMB-01.05]]. The two counts are the two sides of the identity.

In programs, identities do two jobs. They replace a long sum by a short formula (a loop over 10^18 terms becomes one power). And they give you a quick check: if your table of binomial coefficients does not have row sums 1, 2, 4, 8, …, something is wrong.

### A tiny example by hand

Expand (x + y)³ = (x + y)(x + y)(x + y). Every term of the expansion comes from taking one letter from each of the three brackets. The program wrote all 8 choices as words and grouped them by the number of x's:

{{trace: CMB-01/ident-expand.trace.md}}

The coefficient of x²y is the number of words with two x's, which is the number of ways to choose **which** two brackets give an x: C(3, 2) = 3. That is the whole reason the numbers C(n, k) are called **binomial** coefficients: they are the coefficients of the expanded power of a binomial, a sum of two terms.

### The precise version

Let n be a non-negative integer and k an integer, with the convention C(n, k) = 0 outside 0..n. The hockey stick assumes 0 ≤ k ≤ n. Vandermonde assumes r, s and t are non-negative integers.

**1. Symmetry.**
$$\binom{n}{k} = \binom{n}{n-k}.$$

**2. Pascal's rule** (for n ≥ 1).
$$\binom{n}{k} = \binom{n-1}{k-1} + \binom{n-1}{k}.$$

**3. The binomial theorem.**
$$(x + y)^n = \sum_{k=0}^{n} \binom{n}{k} x^k y^{n-k}.$$
Here x⁰ = 1 for every x, also for x = 0, so that the k = 0 term is right.

**4. Row sum.** With x = y = 1:
$$\sum_{k=0}^{n} \binom{n}{k} = 2^n.$$

**5. Alternating row sum.** With x = −1 and y = 1, for n ≥ 1:
$$\sum_{k=0}^{n} (-1)^k \binom{n}{k} = 0.$$
So an n-set with n ≥ 1 has as many subsets of even size as of odd size: 2^(n−1) each. For n = 0 the sum is 1.

**6. Absorption.** For n ≥ 1 and k ≥ 1:
$$k \binom{n}{k} = n \binom{n-1}{k-1}.$$

**7. Team with a captain.**
$$\sum_{k=0}^{n} k \binom{n}{k} = n \cdot 2^{n-1}\quad (n \ge 1).$$

**8. Hockey stick** (summing down a column of Pascal's triangle).
$$\sum_{m=k}^{n} \binom{m}{k} = \binom{n+1}{k+1}.$$

**9. Vandermonde's identity.**
$$\sum_{j=0}^{t} \binom{r}{j}\binom{s}{t-j} = \binom{r+s}{t},$$
and as a special case (r = s = t = n, with symmetry) the sum of the squares of row n is C(2n, n).

The program checked identities 4, 5, 7 and the squares, plus one more (the sum of C(n, k) · 2^k is 3^n), for n = 0 to 10:

{{trace: CMB-01/ident-rows.trace.md}}

Each pair of columns agrees in every row. A table is not a proof, but it catches wrong formulas fast.

> [!booknote] Where to read more
> Graham, Knuth and Patashnik explain where the name "binomial coefficient" comes from, and they insist that 0⁰ = 1 so that the binomial theorem holds for x = 0 [[book:CM:175|(p. 162 printed)]]. Their table of sums of products is too long to learn by heart, they say, except for its first line, Vandermonde's identity, which everyone should remember [[book:CM:182|(p. 169 printed)]], [[book:CM:183|(p. 170 printed)]]. Lehman, Leighton and Meyer prove Pascal's rule by counting with a fixed element. They then check that proof slowly: write down exactly which set each count describes, and confirm that the two cases do not overlap and cover everything [[book:MCS:699|(p. 691 printed)]], [[book:MCS:700|(p. 692 printed)]]. Zeitz proves the team-with-a-leader identity and the hockey stick by counting [[book:ZTZ:215|(p. 199 printed)]], [[book:ZTZ:218|(p. 202 printed)]].

### Why it works

Each proof below names one set and counts it in two ways.

**Symmetry.** The set: k-subsets of an n-set. Map each one to its complement, the n − k elements left out. Taking the complement twice gives back the start, so this is a bijection between k-subsets and (n − k)-subsets.

**Pascal's rule.** The special guest x: a k-subset either contains x (choose the other k − 1 from n − 1) or not (choose all k from n − 1). This was shown in [[CMB-01.03]].

**The binomial theorem.** The set: words of length n where letter i is the letter (x or y) taken from bracket i. Each word with k x's contributes x^k y^(n−k) to the product. The number of such words is C(n, k), one for each choice of the k brackets that give x.

**Row sum.** The set: all subsets of an n-set. Counted directly: 2^n (each element in or out). Counted by size: the sum of C(n, k).

**Alternating sum.** Fix one element a. Pair each subset S with the subset made by adding a to S if it is missing, or removing it if it is there. Each pair has one even-size and one odd-size subset, and every subset is in exactly one pair. So the two kinds are equally many. The program showed the pairs for {a, b, c}:

{{trace: CMB-01/ident-toggle.trace.md}}

For n = 0 there is no element a to toggle, and the only subset, the empty set, has even size: the sum is 1.

**Absorption and the captain.** The set: pairs (team, captain), where the team is a k-subset and the captain is in it. Team first: C(n, k) · k. Captain first: n choices, then the other k − 1 members from n − 1 people: n · C(n − 1, k − 1). Adding over all k on both sides gives identity 7, because the sum of C(n − 1, k − 1) over k is the row sum 2^(n−1).

**Hockey stick.** The set: (k + 1)-subsets of {1, 2, …, n + 1}, counted by their **largest** element. If the largest element is m + 1, the other k elements come from {1, …, m}: C(m, k) ways. The largest element can be anything from k + 1 to n + 1. The program checked the case n = 6, k = 2:

{{trace: CMB-01/ident-hockey.trace.md}}

![The hockey stick in Pascal’s triangle, with column-two entries 1, 3, 6, 10, 15 highlighted and result 35 in row seven.](img/hockey-stick.svg)

**Vandermonde.** The set: t-member committees from r red and s blue players. Counted by the number j of red members: C(r, j) · C(s, t − j). The program checked r = 4, s = 3, t = 3:

{{trace: CMB-01/ident-vandermonde.trace.md}}

For the squares, use C(n, j) = C(n, n − j): the sum of C(n, j) · C(n, n − j) is Vandermonde with r = s = t = n.

### What it costs

An identity replaces a sum by a closed form, so the cost drops from O(n) terms to the cost of the closed form. With answers modulo a prime:
- 2^n mod p by fast exponentiation: O(log n), even for n = 10^18.
- C(n, k) mod p with the tables of [[CMB-01.04]]: O(1) after O(N + log p) preparation, for n ≤ N < p.
- A partial row sum, C(n, 0) + … + C(n, m), has no standard elementary closed form of the same kind as the whole-row sum. Graham, Knuth and Patashnik state that no closed form exists [[book:CM:178|(p. 165 printed)]]. A straightforward contest approach adds m + 1 terms, or uses the shorter complementary tail and symmetry when useful.

### Example problem E1: Teams with a captain

> **Problem.** There are n players. For c = 1, count the ways to choose a team (any group of at least one player) and a captain who is in the team. For c = 2, also choose a vice-captain, a different player who is also in the team. Answer t questions, each modulo 10^9 + 7.
>
> Limits: 1 ≤ n ≤ 10^18, c is 1 or 2, t ≤ 10^5.

**Plan.**
1. The direct sum over team sizes, the sum of k · C(n, k) (or k(k − 1) · C(n, k)), has n terms. With n up to 10^18, that is impossible.
2. Count the roles first instead. c = 1: the captain in n ways, then every other player is in or out: n · 2^(n−1). c = 2: captain and vice-captain in n(n − 1) ways, then the other n − 2 players: n(n − 1) · 2^(n−2).
3. If n < c, there are not enough players: the answer is 0. (For c = 2 and n = 1, the factor n − 1 = 0 already gives 0, but the check makes it clear.)
4. n can be up to 10^18, so reduce n and n − 1 modulo p before multiplying. The exponent stays as it is: fast exponentiation handles 10^18 in about 60 rounds.

**Small check by hand.** n = 3, c = 1: 3 · 2² = 12. Listing by size: 3 teams of one (1 captain each), 3 teams of two (2 each), 1 team of three (3): 3 + 6 + 3 = 12. The program prints 12, and also 12 for c = 2 (3 · 2 · 2¹).

{{code: CMB-01/captain.teach.cpp region=captain}}

**Contest version.**

{{code: CMB-01/captain.contest.cpp region=snippet}}

**How it was tested.** For n ≤ 16, against a program that lists every team as a bitmask and every captain (and vice-captain) in it, on 1,000 random tests and the edge cases n = 1, 2 and 16 with both values of c. For n up to 2 · 10^5, against a second program that adds k · C(n, k) or k(k − 1) · C(n, k) over all k with factorial tables, which is the direct sum of the plan's first step: 200 random tests. For n = 10^18, the answers are 627,168,251 (c = 1) and 52,037,919 (c = 2).

### Where the picture breaks

- **The guest of honour must be a real person on the list of candidates.** A "special element" argument needs n ≥ 1. For n = 0 there is nobody to single out, and identities such as the alternating sum change (it is 1, not 0).
- **The two plans must make the same set of objects.** "Guest of honour first, then any list of the others" makes pairs (list, guest of honour). It does not count lists. Mixing them up is the most common error in combinatorial proofs.
- **Some identities have no party story at all.** Identities with negative or fractional upper index, like C(−1, k) = (−1)^k, come from algebra, not from subsets. They appear with generating functions (CMB-04, CMB-05).
- **Not every sum has a closed form.** The picture suggests that every sum can be turned into a neat count, but partial row sums cannot.

### Mistakes and misconceptions

> [!watch] Forgetting n = 0 in the alternating sum
> The alternating row sum is 0 only for n ≥ 1. For n = 0 it is C(0, 0) = 1 (see the first line of the rows table). Code that uses "even subsets = odd subsets" must handle the empty set separately.

> [!watch] Off by one in the hockey stick
> The sum of C(m, k) for m from k to n is C(n + 1, k + 1), not C(n, k + 1). Smallest breaking case: n = k = 0: the sum is C(0, 0) = 1, but C(0, 1) = 0. Check it with the trace: C(2, 2) + … + C(6, 2) = 35 = C(7, 3).

> [!watch] Absorption with the wrong lower index
> k · C(n, k) = n · C(n − 1, k − 1). Writing n · C(n − 1, k) is wrong. Smallest breaking case: n = k = 1: 1 · C(1, 1) = 1, but 1 · C(0, 1) = 0. Remember the story: after the captain is chosen, the team still needs k − 1 members.

> [!watch] Reducing the exponent modulo p
> n can be reduced modulo p where it is a **factor**, but not where it is an **exponent**. The program computed n · 2^(n−1) mod p for n = 10^9 + 8, whose remainder is 1:
>
> {{trace: CMB-01/ident-exponent.trace.md}}
>
> Reducing the exponent modulo p gave 1, but the true answer is 2. For a base coprime to a prime p, Fermat’s theorem allows reduction of the exponent modulo p − 1. That shortcut is invalid for a base divisible by p without separately handling exponent zero. With fast exponentiation, pass the original exponent directly.

> [!watch] Counting pairs and calling them teams
> n · 2^(n−1) counts (team, captain) pairs, not teams. Smallest breaking case: n = 2: there are 3 non-empty teams ({1}, {2}, {1, 2}), but 2 · 2¹ = 4 pairs, because the team {1, 2} has two possible captains.

> [!watch] Looking for a formula for a partial row sum
> There is no closed form for C(n, 0) + C(n, 1) + … + C(n, m) in general. The program printed the partial sums of row 10:
>
> {{trace: CMB-01/ident-partial.trace.md}}
>
> One special case works by symmetry: for even n, the sum up to m = n/2 − 1 is (2^n − C(n, n/2)) / 2. For n = 10 that is (1024 − 252) / 2 = 386, the value at m = 4. For odd n, exactly half the row lies at or below floor(n/2), so that sum is 2^(n−1). For arbitrary endpoints, adding the shorter tail is often the simplest method; additional specialised algorithms exist.

> [!watch] Trusting a pattern from a few rows
> Checking an identity for n = 0, 1, 2 and 3 is a test, not a proof. The rows table goes up to 10 and is still not a proof. A proof by counting (or by algebra) is needed before you rely on a formula for n = 10^18. Use the table to find mistakes, not to prove things.

### Check yourself

**1. Predict the output.**
What is C(6, 0) + C(6, 1) + … + C(6, 6)? And C(6, 0) − C(6, 1) + C(6, 2) − … + C(6, 6)?

<details class="answer">
<summary>Answer</summary>

2^6 = 64 and 0. The rows table shows both for n = 6.

</details>

**2. Predict the output.**
What is C(3, 3) + C(4, 3) + C(5, 3) + C(6, 3)?

<details class="answer">
<summary>Answer</summary>

By the hockey stick with k = 3 and n = 6, it is C(7, 4) = 35. By hand: 1 + 4 + 10 + 20 = 35.

</details>

**3. True or false, with a reason.**
A set of 10 elements has exactly 512 subsets of even size.

<details class="answer">
<summary>Answer</summary>

True. Toggling one fixed element pairs every even-size subset with an odd-size one, so each kind is half of 2^10 = 1024.

</details>

**4. Find the bug.**
```text
long long teams(long long n) {      // n up to 10^18
    return n % MOD * modpow(2, (n - 1) % MOD) % MOD;
}
```

<details class="answer">
<summary>Answer</summary>

The exponent is reduced modulo p, which is wrong (see the last watches). For n = 10^9 + 8 it gives 1 instead of 2. Pass n − 1 to modpow unchanged.

</details>

**5. What changes if …**
… in E1 with c = 1, the team must have at least 2 players?

<details class="answer">
<summary>Answer</summary>

Subtract the teams of one player, each with its only possible captain: n of them. The answer is n · 2^(n−1) − n. For n = 3: 12 − 3 = 9. By hand: 3 teams of two with 2 captains each, and 1 team of three with 3 captains: 6 + 3 = 9.

</details>

**6. Explain to a friend.**
Why is the sum of C(n, k) · 2^k equal to 3^n?

<details class="answer">
<summary>Answer</summary>

Count the ways to give each of n people one of three labels: "stays home", "goes with a red shirt", "goes with a blue shirt". Directly: 3^n. By the number k of people who go: choose them in C(n, k) ways, then give each a shirt colour, 2^k ways. Both counts describe the same labelling, so the sums are equal. It is also the binomial theorem with x = 2, y = 1.

</details>

### Variants and next steps

- **Many more identities**, with negative upper indices, generating functions and the art of turning sums into closed forms: CMB-04 and CMB-05.
- **Multinomial coefficients**, the same story with more than two kinds of letters: (x + y + z)^n, CMB-02.
- **Inclusion–exclusion**, which is the alternating sum used as a tool: count objects with none of several forbidden properties (CMB-02).
- **Expected values by contribution**: "expected number of members with property X" is a sum of probabilities, a cousin of the captain argument (PRB-02).
- **A curiosity.** Graham, Knuth and Patashnik show that the six numbers around any entry of Pascal's triangle, taken alternately, have equal products [[book:CM:168|(p. 155 printed)]].
