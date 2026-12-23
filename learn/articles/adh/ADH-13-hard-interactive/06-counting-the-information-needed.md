---
id: ADH-13.06
title: "Counting the information needed"
level: L8
hard: true
prereqs: [ADH-13.05]
cues: ["counting the information needed", "information bound is not tight", "detecting fakes by weighing", "spring scale coins", "minimum and maximum comparisons", "adversary lower bound", "potential function lower bound", "fixed versus adaptive queries"]
---

> [!story] Four coins and a spring scale
> Each of four coins weighs 10 g or 11 g. A spring scale reports the total weight of any set you place on it. How few weighings name every heavy coin? There are 16 patterns. One weighing of four coins has 5 possible readings, and `5 × 5 = 25 ≥ 16`. So two weighings should be enough. Are they?

[[ADH-09.04]] gave the counting bound: with `k` possible replies, `q` questions separate at most `k^q` explanations. That bound is a floor. It does not promise a building. This lesson is about the gap between them, and the sharper arguments that close it.

### The picture: a filing cabinet with fixed drawers

> [!picture] Sorting letters into drawers
> A clerk splits a pile of letters using one question. Each answer is a drawer. The clerk would like the drawers equal. But the question must come from a short list of rubber stamps, and no stamp splits the pile evenly.
>
> | In the office | In the problem |
> |---|---|
> | the pile | the patterns still possible |
> | a stamp | a query you can actually ask |
> | a drawer | one reply |
> | the biggest drawer | the worst case |
> | equal drawers | the counting bound |

**Where the picture breaks.** The clerk may sort again with any stamp. The counting bound assumes the best stamp always exists.

### The idea in plain words

Count the replies, but look at how the patterns actually fall into them. A query that splits 16 patterns as 2, 6, 6 and 2 wastes room. The largest group decides how many more questions you need.

### A tiny example by hand

Place coins 1, 2 and 3 on the scale. The reading tells you how many of them are heavy: 0, 1, 2 or 3. Predict how many of the 16 patterns give each reading.

![Weighing coins 1, 2 and 3 splits 16 patterns into groups of 2, 6, 6 and 2.](img/06.svg)

The groups have 2, 6, 6 and 2 patterns. A group of 6 must be finished by one more weighing, which has at most 5 readings for these coins. So two weighings that start this way are not enough. Weighing one or two coins leaves a group of 8, and weighing all four leaves a group of 6. So no first weighing works. The computer checked the same fact by searching:

{{trace: ADH-13/info.trace.md}}

The counting bound says 2 for four coins. The true answer is 3, both for questions chosen as you go and for questions fixed in advance. For five coins the gap grows: the bound says 2 and the truth is 4.

> [!pause] With four coins, what does the reading 0 from all four tell you?
> <details class="answer">
> <summary>An extreme reading is precise but rare</summary>
>
> All four are genuine. Only 1 pattern of 16 gives it, so the other replies must carry the rest.
>
> </details>

### The precise version

For a game with candidate set `W`, a query `s` splits `W` into groups `W_r`. Define

`T(W) = 0` if `|W| ≤ 1`, else `min over s of 1 + max over r of T(W_r)`.

This is the true number of questions. The counting bound is only `⌈log_k |W|⌉`. Computing `T` exactly is a minimax search. It is feasible for tiny cases, and it is how the table was built.

A **fixed** strategy chooses all queries before any reply. It can never beat an adaptive one, but it can match it, as here up to five coins.

{{code: ADH-13/scale.teach.cpp region=solve}}

Three weighings named all sixteen patterns correctly in the test. The fixed sets are `{1,2}`, `{1,3}` and `{2,3,4}`. A tempting choice, `{1,2,3}`, `{1,3,4}` and `{1,2}`, fails: the patterns 1000 and 0101 both read 1, 1, 1. The second table of the trace shows that no two patterns give the same three readings.

### Why it works

> [!why] One sentence
> A lower bound must hold for every strategy, so you prove it by letting an adversary answer, or by counting something no question can change much.

**Counting.** Each pattern must end at its own leaf. A tree of depth `q` with at most `k` branches has at most `k^q` leaves.

**Adversary.** The judge keeps the largest group. If every query leaves at least a fraction `f` of the candidates, then `q ≥ log_{1/f} |W|`.

**Potential.** Choose a quantity that must reach a target, and show each question moves it by at most one. This is often far stronger than counting, as the next example shows.

### The second picture: two race tables

> [!picture] A tournament scoreboard
> Each runner holds two flags: "may be fastest" and "may be slowest". A race takes down at most one flag from each of the two runners. To name both champions you must take down all but one flag of each kind.
>
> | On the track | In the problem |
> |---|---|
> | a runner | a value |
> | the two flags | may be the maximum, may be the minimum |
> | a race | a comparison |
> | flags to remove | `2n - 2` |

**Where the picture breaks.** A real race shows times. A comparison shows only the order, and the adversary chooses it.

### Example problem E1: smallest and largest together

> **Problem.** `n` distinct hidden values. Find the smallest and largest with the fewest comparisons.

Two separate scans cost `2n - 3`. Instead compare in **pairs**. The smaller of a pair competes for the minimum and the larger for the maximum. That is three comparisons for two values, and `⌈3n/2⌉ - 2` in all.

{{code: ADH-13/minmax.hpp region=minmax}}

{{trace: ADH-13/minmax.trace.md}}

The exhaustive search confirms that this is optimal up to 6 values. The counting bound is much weaker: for `n = 6` it gives 5.

**Why ⌈3n/2⌉ - 2 is forced.** At the start all `n` values hold both flags, so there are `2n` flags and `2n - 2` must go. Call a value *fresh* while it holds both. A comparison of two fresh values removes two flags, whichever way it goes. There are at most `⌊n/2⌋` such comparisons, since each uses up two fresh values. For every other comparison, the adversary picks the reply that removes at most one flag: it lets a value that still holds "maximum" beat one that does not, and similarly for minimum. Such a reply is consistent with all earlier ones, because that value can be made larger or smaller still. So the count is at least `(2n - 2) - ⌊n/2⌋` comparisons, which equals `⌈3n/2⌉ - 2`.

> [!pause] How many comparisons does this give for n = 10?
> <details class="answer">
> <summary>18 flags, five fresh pairs</summary>
>
> `18 - 5 = 13`, against 17 for two scans.
>
> </details>

### What it costs

The algorithm is `O(n)` time and `O(1)` memory. The exhaustive search for `T` grows with the number of possible orders, so it is only a tool for tiny `n`.

### Example problem E2: reading a limit

A problem gives `n = 1000` coins with one heavy and asks for 7 weighings on a two-pan balance. A balance has 3 readings and there are 1000 cases: `3^7 = 2187 ≥ 1000`. So the limit is not excluded by counting. With 6 weighings `3^6 = 729 < 1000`, so no method exists. A limit of 7 leaves room, and here the plain three-way split reaches it.

### Example problem E3: the limit on the odd day

A spring-scale problem with `n = 4` and a limit of 2 is impossible, although counting allows it. Trust the search on small cases over the formula. When a statement gives a limit that seems too tight for your idea, find the true optimum on a tiny size first.

### Example problem E4: a question that must be asked everywhere

> **Problem.** A hidden graph on `n` vertices. `? u v` says whether that edge exists. Decide whether the graph is connected. How many questions can the judge force?

Counting says almost nothing: there are two answers, so one bit. The truth is every pair, `n(n-1)/2`.

**The adversary.** It answers "no" whenever the graph made of the yes pairs and the unasked pairs would stay connected without this pair. Otherwise it answers "yes". So that graph is always connected.

The yes edges never form a cycle. The last-asked edge of a cycle would not have been needed for connectivity, so it would have been answered "no". Now suppose a pair `ab` is still unasked, but the yes edges already connect everything. Then they hold a path from `a` to `b`. When the last-asked edge of that path was queried, the rest of the path and the pair `ab` still connected its two ends. So it would have been answered "no". This is a contradiction.

Therefore, while any pair is unasked, the yes edges are not connected, yet yes plus unasked is connected. Both answers remain possible. The program cannot stop early.

Compare this with [[ADH-13.02]]. There the replies were counts, and the hidden graph was sparse. Change the reply or the promise, and the price changes completely.

### Where the picture breaks

> [!picture] Limits of counting
> | The story suggests | What is true |
> |---|---|
> | the drawers can be even | your queries restrict the splits |
> | 25 slots hold 16 patterns | a good split must exist at every level |
> | a lower bound is reachable | often it is not |

For large `n` the detecting problem has a known answer: about `2n / log₂ n` weighings are needed and sufficient, a result of Erdős and Rényi for the lower direction and Lindström for a construction. Treat that as a pointer, not something to prove here.

### Mistakes and misconceptions

> [!watch] Taking a lower bound for a method
> Four coins have 16 patterns, and two weighings have 25 possible pairs of results. So two are not excluded. Yet no two weighings tell all 16 patterns apart. A bound says only what is impossible. Search small cases by program to see what is possible.

> [!watch] Using the wrong number of replies
> A set of 3 coins has 4 readings, not 2. Count the replies of the query you actually ask.

> [!watch] Judging a question by its average
> A question splits 16 cases into groups of 1, 1, 1 and 13. The other splits them 4, 4, 4, 4. The judge always leaves you in the largest group: 13 cases against 4. Compare the **largest** groups.

> [!watch] Forgetting "equal" on a balance
> A balance with two pans can answer left, right or equal. With 12 coins you may think that each weighing halves them. In fact it can divide the cases into three. With "two answers" your bound is too high, and you miss a better plan.

> [!watch] Counting the same question twice
> "Three questions with 3 answers each distinguish 27 cases" holds only if all three teach something new. If the third one repeats the first, a truthful judge says the same again, and only 9 cases can be told apart.

> [!watch] Fixing all questions in advance
> To find a number from 1 to 1,000 you may prepare 10 fixed questions about binary digits, or ask one after the other. Here both need 10. In other tasks the fixed plan needs more, since it cannot use the first answers. Compare both on small sizes.

> [!watch] Counting only values, not orders
> For minimum and maximum there are `n(n-1)` answers, but the adversary proves far more than `log₂` of that.

### Check yourself

**1.** How many replies has a weighing of `m` coins here?

<details class="answer">
<summary>Count the heavy ones</summary>

`m + 1`: from 0 to `m` heavy ones.

</details>

**2.** Give the counting bound for 6 coins.

<details class="answer">
<summary>Powers of 7</summary>

`7^2 = 49 < 64 ≤ 7^3`, so 3.

</details>

**3.** True or false: a lower bound of 2 proves 2 is achievable.

<details class="answer">
<summary>See four coins</summary>

False. It only says that 1 is not enough.

</details>

**4.** Comparisons to find min and max of 7 values?

<details class="answer">
<summary>Ceiling of 21/2 minus 2</summary>

`11 - 2 = 9`, from the bound `⌈3n/2⌉ - 2` with `n = 7`: compare in pairs first, then only winners for the maximum and only losers for the minimum.

</details>

**5.** In the flags argument, why is a fresh pair special?

<details class="answer">
<summary>Both lose something</summary>

Both are still candidates for minimum and maximum. The winner loses "may be the minimum", the loser "may be the maximum", whatever the reply. So two flags fall with one question; in every other comparison the judge can keep it at one.

</details>

**6.** Explain why a fixed strategy cannot beat an adaptive one.

<details class="answer">
<summary>Special case</summary>

An adaptive strategy may ignore the replies, so it includes all fixed ones.

</details>

**7.** A weighing of a single coin: how much can it shrink the patterns?

<details class="answer">
<summary>Half each</summary>

It splits them evenly into two, so `n` such weighings are enough and nothing cleverer is needed for tiny `n`.

</details>

### Variants and extensions

Change one thing: a coin may weigh 9, 10 or 11 g. The patterns grow to `3^n`, and each reading has more values. Recompute the bound and search again. If replies have unequal chances and you care about **average** questions, the right tree is a Huffman-like one, and entropy gives the floor.

### Quick recap

- Counting is a floor, not a plan.
- Look at the real group sizes a query makes.
- Adversary and flag arguments give sharper floors.
- Search tiny sizes exactly before trusting a formula.
