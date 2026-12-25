---
id: ADH-09.04
title: "Counting how many queries are needed (information bound)"
level: L5
hard: false
prereqs: [ADH-09.03]
cues: ["counting how many queries are needed (information bound)", "information bound", "lower bound on queries", "is this query limit possible", "log base 3", "twelve coins", "odd coin heavier or lighter", "three weighings", "minimum number of questions", "compute the optimal strategy by minimax", "min and max in 3n over 2", "why the bound is not enough"]
---

> [!story] The office phone menu
> A company phone menu has three choices at every level: press 1, 2 or 3. You want to put each of 24 departments on its own path through the menu. With one level you reach 3 departments, with two you reach 9, with three you reach 27. So three levels may be enough, and two are never enough, whatever clever labels you choose. The count of paths is a ceiling on what any menu can do. It does not build the menu. A count tells you what is impossible, and it is one of the fastest tools for reading a query limit.

[[ADH-05.03]] introduced the rule: with `k` replies per question, `q` questions make at most `k^q` different conversations. This lesson uses that rule as a working tool. You will count more carefully, find where the count is not achievable, and compute the true best strategy when you need it.

### The picture: endings of a menu

> [!picture] One ending per answer
> | In the menu | In the problem |
> |---|---|
> | a level of the menu | one question |
> | the three buttons | the three possible replies |
> | a full path | a whole conversation |
> | a department | one possible answer (with its explanation) |
> | two departments on one path | the program cannot tell them apart |
> | a menu with empty endings | a strategy with slack |

![A tree with three branches at every level. One start box leads to left, even and right. Each of those leads to three boxes. Below, three weighings give 27 endings for 24 explanations. Thirteen coins give 26 explanations, but no plan finishes them.](img/04.svg)

The picture shows three weighings. Each has three results: left heavier, even, right heavier. So there are 27 endings. Twelve coins, one of them heavier or lighter, give 24 explanations. There is room.

### The idea in plain words

**Count the explanations.** Every question the program may ask leads to a tree of conversations. Each explanation of the hidden data must end at its own leaf, or the program cannot separate them.

**Count the leaves.** With `k` replies per question, `q` questions give at most `k^q` leaves. So `k^q ≥ N`, where `N` is the number of explanations. Then `q ≥ log_k N`.

**The count is a floor, not a promise.** A real question cannot split candidates however you like. It splits them according to what the question can see. If the splits are uneven, you need more questions than the count says.

### A tiny example by hand

Compare the bound with the true best in a few situations. The numbers come from a program that tries every first question.

{{trace: ADH-09/optimal.trace.md}}

In the "is it x?" game every reply `no` leaves all the other candidates. So the bound of 5 for 20 candidates is far from the truth of 19. With two phones and 1000 floors the bound is 10 and the truth is 45. The bound ignores the rules about which replies are allowed.

> [!pause] In the "is it x?" game, why can no strategy beat `n - 1` questions?
> <details class="answer">
> <summary>Answer</summary>
>
> A hostile judge says `no` as long as two candidates remain. Each question removes only one candidate, the one asked about. After `n - 2` questions two candidates remain.
>
> </details>

### The precise version

**Bound.** Let `N` be the number of distinct answers your program may need to print, or distinct explanations it must separate. Let each question have at most `k` replies. Then the worst number of questions is at least the smallest `q` with `k^q ≥ N`.

**Compute it with integers.** Multiply `k` until the product reaches `N`. Floating logs can round the wrong way near exact powers.

**Count replies, not labels.** A reply that the problem can never produce does not count. A count of broken items in a range of length 4 with at most 3 broken has four values, 0 to 3.

**Count explanations, not items.** In the odd coin problem the answer is a coin *and* a direction: 2n explanations. When the direction need not be named, the bound is smaller.

**Exact minimum.** To find the true optimum, search: the minimum for a state is one plus the best question's worst reply.

`best(S) = 0` if all members of `S` have one answer.
`best(S) = 1 + min over questions of max over replies of best(S_r)`.

This is a small minimax. It runs fast when states can be described by a few counts instead of a set.

For the tower with `k` phones, a state is only the number of open floors and the phones left. Here is that search. `best[k][n]` is the worst case for `n` open floors. A drop at floor `x` leaves `x - 1` floors with one phone fewer, or `n - x` floors with the same phones.

{{code: ADH-09/optimal.trace.cpp region=minimax}}

It agrees with the reach table of [[ADH-09.01]], which was derived by reasoning and not by search. Two independent routes to the same numbers is a good check for any strategy you invent.

### Why it works

**In one breath.** Different conversations are the only thing that lets the program answer differently.

**The argument.** Fix a deterministic strategy. Its next question depends only on the replies so far. So a sequence of replies fixes the whole conversation. With `k` replies per question there are at most `k^q` sequences of length `q`. A shorter conversation can be padded, so the same bound holds. Two explanations with the same sequence get the same final answer. So a correct strategy needs at least as many sequences as explanations with different answers.

**The adversary view.** The same proof is the hostile judge of [[ADH-09.03]]. It keeps the largest group, which holds at least `|S|/k` candidates, rounded up. After `q` questions at least `|S|/k^q` remain.

**Stronger bounds from structure.** Sometimes the adversary can do better than the count. Finding the largest of `n` values has `n` answers, so the count gives only `log₂ n`. Yet `n - 1` comparisons are needed, because every other element must lose once ([[ADH-09.03]]). Three results worth knowing:

- The largest and the smallest together need `⌈3n/2⌉ - 2` comparisons in the worst case. Pair the items, compare within each pair, then take the maximum of the winners and the minimum of the losers.
- The largest and the second largest need `n + ⌈log₂ n⌉ - 2`, met by the knockout of [[ADH-09.01]].
- Sorting `n` items needs at least `log₂ (n!)` comparisons, since there are `n!` orders.

The first two bounds are classical results that we state without proof here. CLRS gives the pairing method in its chapter on selection.

### What it costs

Computing the bound costs a few multiplications. The exact minimax costs much more: the number of states times the number of questions. The next example keeps it small by grouping coins by kind.

### Example problem E1: the odd coin

> **Problem (interactive).** `n` coins, `3 ≤ n ≤ 39`. Exactly one is heavier or lighter than the rest. You may ask `? m a1 ... am b1 ... bm`, putting coins on the two pans, and the reply is `left`, `right` (that pan is heavier) or `even`. Name the odd coin and whether it is heavy (`H`) or light (`L`), with at most `w` weighings, where `w` is the smallest number with `(3^w - 3)/2 ≥ n`.

**Count first.** There are `2n` explanations. With `w` weighings there are `3^w` endings. So `3^w ≥ 2n`. For `n = 12` that allows 3 weighings. For `n = 13` it also seems to, since 26 is below 27. The true limit is a little smaller: the program below shows the largest `n` that `w` weighings handle.

**State by counts.** A coin is one of four kinds. **Unknown** coins could be heavy or light. **Heavy-only** coins were on the heavier pan. **Light-only** coins were on the lighter pan. **Good** coins are settled. Only the counts of the kinds matter, since the coins of one kind are interchangeable. The explanations number `2u + h + l`.

**What one weighing does.** Put some coins of each kind on each pan, equal in number. If the left pan is heavier, the left pan's unknown and heavy-only coins may be heavy, and the right pan's unknown and light-only coins may be light. Every other coin is good. Even means every weighed coin is good.

**The search** tries every pan choice and keeps the first one whose three results can all be finished with one weighing less. It prunes any state with more explanations than `3^w`.

{{trace: ADH-09/oddcoin.trace.md}}

The planner matches `(3^w - 3)/2`: 3, 12 and 39 coins. Thirteen coins give 26 explanations, below 27, yet the first weighing cannot split them into three groups of at most 9. The pans must hold equal numbers, so an outcome carries `2a` explanations when `a` unknown coins are on each side, and `2(13 - 2a)` when even. The planner finds no `a` that keeps all three at most 9.

**The interactive solution** keeps the actual coin numbers in each kind and asks the planner for the next pans.

{{code: ADH-09/oddcoin.teach.cpp region=solve}}

The stress test ran it on a thousand random coins with `n` up to 39, most of them small, and on hand-picked cases, with a judge that limits the weighings to `w`.

**Why counts are enough.** Two coins of the same kind are identical as far as the replies so far can tell. Swapping them turns any strategy for one case into a strategy for the other. That is what lets the search handle thousands of coin sets as one state.

### Example problem E2: how few questions for the lamps?

> **Problem.** 16 lamps, exactly 3 of them broken. Each question counts the broken lamps in a range. What does the count allow?

**Count.** There are `C(16, 3) = 560` possible sets. A reply is 0, 1, 2 or 3, four values. So at least `q` questions with `4^q ≥ 560`, which is 5.

**The reality.** The method of [[ADH-09.02]] used 9 on one row and at most 13. Range questions cannot split the sets evenly: a range holds 0 lamps far more often than 3. So the bound of 5 is out of reach for this kind of question. The count still helps: a limit of 4 would be impossible, and you would know to re-read the statement.

**When the bound is exact.** If you may ask about *any* set of lamps, not just a range, better splits become possible. Problems that give an almost tight limit usually rely on exactly this freedom.

### Reading a limit

Use this table as a first guess, and then confirm it with the count.

| The limit looks like | Think of |
|---|---|
| `⌈log₂ N⌉` | halving, each question splits evenly |
| `⌈log₃ N⌉` | three replies, split into thirds |
| `2 log₂ n` | two probes per halving, or two phases |
| `1.44 log₂ n` | Fibonacci or golden section |
| `√(2n)` | a reach recurrence with few costly replies |
| `n + log n` | a tournament with records |
| `3n` | eliminate, then verify |

The bound works in both directions. If your idea needs fewer questions than the bound, the idea is wrong. If it needs far more than the limit, look for a question that reveals more.

### Where the picture breaks

> [!picture] Where the menu story stops
> | The menu says | What is true |
> |---|---|
> | you can label buttons any way you like | a question can only split by what it can observe |
> | each level costs the same | some replies may be limited or expensive |
> | every ending is usable | endings that no hidden data can reach are wasted |
> | three levels always suffice for 27 | 13 coins show that room is not enough |

Where the picture breaks is that a menu is designed freely, but a question is not. The count limits you from one side only.

### Mistakes and misconceptions

> [!watch] Treating the bound as a plan
> Thirteen coins give 26 explanations and 27 endings, yet no three weighings work. Check that a splitting question really exists.

> [!watch] Counting items instead of explanations
> The odd coin has `2n` explanations, not `n`. Using `n` claims that 3 weighings handle 27 coins.

> [!watch] Forgetting the "none" answer
> Eight jars can have a first spoiled one in 9 ways. The bound is `⌈log₂ 9⌉ = 4`, not 3.

> [!watch] Counting reply values that never occur
> A reply may be any count, but if only one broken item exists, it is 0 or 1. The bound then uses 2.

> [!watch] Using floating logarithms
> Each question has five possible replies, and there are 125 candidates. Three questions are the bound, because `5^3 = 125`. But `ceil(log(125.0) / log(5.0))` gives 4, since the quotient is a tiny bit above 3. Multiply integers instead: start with 1, and multiply by 5 until 125 is reached.

> [!watch] Forgetting limited replies
> With two phones, a `break` reply is rationed. The bound of 10 for 1000 floors ignores that; the truth is 45.

> [!watch] Reading the bound as an average
> "At least 7 questions" is about the **worst** case. A lucky conversation may end after one. If you test your program on three numbers and it needs 4 questions, that does not contradict the bound. Test all candidates, and look at the largest count.

### Check yourself

**1. A problem gives 100 candidates and replies** `<`**,** `=`**,** `>`**. What does the count give?**

<details class="answer">
<summary>Answer</summary>

`3^5 = 243 ≥ 100` and `3^4 = 81 < 100`, so 5. The real game needs 7, because the `=` reply leaves only one candidate and is not a balanced third.

</details>

**2. How many explanations does the odd coin problem with 12 coins have?**

<details class="answer">
<summary>Answer</summary>

24. Each of the 12 coins may be the odd one, and it may be too heavy or too light.

</details>

**3. Why can 8 candidates of the "is it x?" game need 7 questions?**

<details class="answer">
<summary>Answer</summary>

Each `no` removes only the candidate asked about. A hostile judge keeps saying `no` until two remain.

</details>

**4. A limit of 3 weighings is given for 14 coins with a heavier-or-lighter odd one. What do you conclude?**

<details class="answer">
<summary>Answer</summary>

It is impossible: 28 explanations exceed 27 endings. Re-read the statement: the direction may be known, or need not be reported.

</details>

**5. What is the fewest comparisons for the largest and smallest of 8 values?**

<details class="answer">
<summary>Answer</summary>

10: `⌈3 · 8 / 2⌉ - 2`. Four comparisons form pairs, and three more are needed on each side.

</details>

**6. Why can we treat coins of one kind as one state in the search?**

<details class="answer">
<summary>Answer</summary>

The replies so far cannot tell them apart, so relabelling them changes nothing.

</details>

**7. A range query on 16 lamps returns a count up to 3. Can 4 questions separate 560 sets?**

<details class="answer">
<summary>Answer</summary>

No. Four questions with four possible replies separate at most `4^4 = 256` cases.

</details>

### Variants and extensions

- **Weighted candidates.** If some answers are likelier, the average number of questions is bounded below by the entropy, a sum of `-p log_k p`. Contests usually ask for the worst case.
- **Unknown answer need not be fully identified.** Count only the distinct outputs.
- **Exact search as a design tool.** Run the minimax on tiny sizes to see the pattern, then prove it.

### What to practise next

- Run the two-phone recurrence by hand up to 5 drops and compare with the table above.
- For a permutation of 4 items compared in pairs, what does the count give? Can you reach it?

### Quick recap

- At least `q` questions with `k^q ≥ N`, computed with integers.
- Count explanations and real reply values.
- A bound is not a strategy; check that balanced questions exist.
- Adversaries can prove stronger bounds.
- A small minimax search finds the true optimum.
