---
id: ADH-05.03
title: "Query limits"
level: L3
hard: false
prereqs: [ADH-05.02]
cues: ["query limits", "at most q queries", "number of questions allowed", "information bound", "k to the power q at least n", "ceil log3 n weighings", "light coin weighing", "twenty questions", "wasted question", "count queries in your own tests", "ceil of log base k", "exact integer budget instead of floating log", "more questions than allowed", "wrong answer from too many queries", "two letter secret string match count", "baseline query then change one position", "last position follows from the count"]
---

> [!story] Twenty questions
> At a party someone thinks of an animal and the others may ask twenty yes-or-no questions. A weak player asks "Is it a dog? Is it a cat? Is it a horse?" and runs out of questions long before she runs out of animals. A strong player asks "Does it live on land?" and, whatever the answer, half of the animals are gone. The rule of the game is not "ask good questions". It is a *budget*: twenty questions, and the guesser must be sure by then. A player who knows the budget plans each question to use it all.

An interactive problem nearly always has a **query limit**: "at most `n` questions", "at most 30", "at most `⌈log₂ n⌉ + 1`". Going over it gives a wrong answer even if every reply you read was used correctly. This section is about the budget itself. How many questions are *needed*? How do you plan a strategy that fits? And how do you make sure, with a test on your own machine, that it really does?

The first half is counting. A question has only so many different replies, so a given number of questions can tell apart only so many different secrets. The second half is design: choose questions whose replies cut the candidates down as evenly as the number of replies allows.

### The picture: twenty questions with a price

> [!picture] A quiz with a question budget
> The party game has the structure of every query-limit problem.
>
> | At the party | In the problem |
> |---|---|
> | the animal in someone's head | the hidden data (the light coin, the secret word) |
> | the list of all possible animals | the set of **candidates** |
> | one question | one query |
> | the possible answers "yes" or "no" | the possible replies (`<`, `>`, `=`, or a count) |
> | the limit of twenty | the query limit `q` |
> | a question that every animal answers "no" to | a **wasted** query: it removes nothing |
> | knowing the animal before the twentieth question | stopping early: the program may end with unused queries |
> | counting animals: 2^20 is over a million | the **information bound**: `k^q` secrets at most |

![Nine coins in a row in three groups of three. The first weighing sets coins one to three against four to six and the pans balance, so only seven, eight and nine are left. The second weighing sets coin seven against coin eight and the left pan is lighter, so coin seven is the light one. Below, a line says that with q weighings the limit is three to the power q coins.](img/thirds.svg)

The picture shows nine coins, one of them lighter than the rest, and a balance scale. Each weighing has *three* outcomes: left lighter, right lighter, equal. So one weighing can cut nine candidates to three, and a second weighing can cut three to one. Two weighings find the coin among nine. Three weighings would find it among 27, and `q` weighings among `3^q`.

The trace shows the whole conversation for those nine coins when coin 7 is the light one. Watch how the candidates fall: nine, three, one.

{{trace: ADH-05/balance.trace.md}}

### The idea in plain words

**Count the outcomes.** Suppose each question has at most `k` possible replies. After `q` questions there are at most `k^q` different *conversations*, because each of the `q` replies picks one of `k` values. If two different secrets lead to the same conversation, the program cannot tell them apart. So a strategy that always finds the secret among `n` candidates needs `k^q ≥ n`. This is the **information bound**: `q ≥ log_k n`, rounded up.

**It is a bound for all strategies, not only yours.** If the statement allows `q` questions and `k^q < n`, no strategy exists, and the statement is wrong or you have misread it. When the limit is exactly the bound, the problem has been designed so that a perfectly balanced strategy is needed.

**Balance is the whole design problem.** A question is useful when its replies split the current candidates into parts that are as equal as possible. If the largest part after a question has size `s`, then the worst case after `q` more questions is about `s / k^(q-1)`. A question that splits nine candidates into 3 + 3 + 3 is perfect. One that splits them into 7 + 1 + 1 is almost as bad as no question.

**Plan in advance, and count in the test.** A strategy has a worst-case number of questions. Compute it before coding (as the bound `⌈log_k n⌉`, or by thinking about the biggest part after each question), and let the test check it: the pretend judge counts every line and fails the run when the count passes the limit.

**Use integer arithmetic for the bound.** `ceil(log(n) / log(3))` in floating point gives the wrong answer for exact powers, for example `n = 243`, where the floating result may be 5.0000000000000009. A loop that multiplies by `k` until the product reaches `n` is exact.

**Questions can also carry more than "yes or no".** In the second example, the reply is a *count* between 0 and `n`. A count has many values, so one question can carry a lot of information, but the information is only useful if the question is designed so that the count reveals what you want.

**Not every problem is a halving.** The first example splits in thirds because the balance has three outcomes. The second reads one letter per query. The next section covers the most common case, a search that halves.

### A tiny example by hand

**Nine coins, two weighings.** One coin is lighter. Put coins 1–3 on the left and 4–6 on the right.

1. If the left pan is lighter, the coin is among 1–3. If the right is lighter, among 4–6. If they balance, among 7–9.
2. Take the three remaining candidates. Weigh one against another. Lighter side: that coin. Balance: the one that stayed off.

Two weighings, since `3 × 3 = 9`. With ten coins the bound is `⌈log₃ 10⌉ = 3`, and the groups are 4 + 4 + 2: the larger groups of four then need two more weighings, because `3^2 = 9 ≥ 4`.

**The secret word.** The judge has a secret word of `n` letters, each `a` or `b`. You may ask `? w` for any word `w` of `n` letters `a` and `b`. The reply is the number of places where `w` and the secret have the same letter. You have at most `n` questions. With the secret `abba` and `n = 4`:

1. Ask `aaaa`. The reply is 2: the secret has two `a`s.
2. Ask `baaa` (change place 1). The reply is 1. The baseline matched at place 1 only if the secret has `a` there. The new word loses that match if so (count goes down to `2 - 1 = 1`), and gains one if the secret has `b` (count goes up to 3). The reply 1 equals `2 - 1`, so the secret has `a` at place 1.
3. Ask `abaa` (change place 2). The reply is 3, which is `2 + 1`, so the secret has `b` at place 2.
4. Ask `aaba` (change place 3). The reply is 3, so `b` at place 3.
5. Place 4 needs no question. The secret has two `a`s, and the program has found one (place 1). So the other `a` must be at place 4.

That gave `abba` after four questions: one baseline and three changes.

{{trace: ADH-05/mastermind.trace.md}}

### The precise version

**The budget.** Let `n` be the number of candidates and `k` the number of replies to one question. The smallest number of questions that can ever be enough is the smallest `q` with `k^q ≥ n`:

{{code: ADH-05/snippets.cpp region=queries-needed}}

The product is kept in 128 bits, so that `n` near `10^18` and `k` up to 10 cannot overflow. For `n = 1` the answer is 0: nothing needs to be asked.

**The light coin.** The program keeps an interval `lo..hi` of coins that might be the light one. Each round it puts the first `m` of them on the left pan and the next `m` on the right pan, where `m` is a third of the candidates rounded up. The verdict tells which of the three parts holds the coin. Because `m` is rounded up, the largest part has `m` coins, and the part that stays off has `size - 2m ≤ m` coins. So the next interval has at most `m` coins.

{{code: ADH-05/balance.teach.cpp region=solve}}

**Keep the interval.** The state of the search is two numbers, `lo` and `hi`. No list of coins is needed, because the candidates are always consecutive.

**A helper that counts.** A short wrapper that counts every question, and stops the program at once when the limit is passed, turns a wrong-answer verdict on the real judge into a clear message on your machine:

{{code: ADH-05/snippets.cpp region=counted-ask}}

The run below measures, for many sizes `n`, the worst number of questions three strategies need over *every* possible secret, next to the information bound.

{{code: ADH-05/worst.run.md}}

Rules to remember:

1. **Find the limit first,** and compute the bound `⌈log_k n⌉` for the number of replies `k` your question allows.
2. **Plan the split.** Each question should cut the candidates into `k` parts of nearly equal size.
3. **Round the part size up,** so that the largest part is as small as it can be.
4. **Use exact integer arithmetic** for logarithms.
5. **Count questions in your test,** and let the test fail when the limit is passed.
6. **Do not waste a question** on something you can work out. The last letter of the secret word is found from the count, with no question.

### Why it works

**In one breath.** Each weighing keeps at most a third of the candidates, so after `q` weighings at most `n / 3^q` rounded up remain, and one candidate is left as soon as `3^q ≥ n`; the information bound says that no strategy can do better.

**The full argument for the light coin.** Let `s` be the number of candidates before a round and `m = ⌈s / 3⌉`. The two weighed groups have `m` coins each, which is allowed because `2m ≤ s` whenever `s ≥ 2` (for `s = 2`, `m = 1`; for `s = 3`, `m = 1`). The off-scale group has `s - 2m` coins, which is at most `m`. In every case the next interval has at most `m = ⌈s / 3⌉` coins. By induction, after `t` rounds at most `⌈n / 3^t⌉` candidates remain. (The ceiling of a ceiling divided by three is the ceiling of the whole division, so the formula repeats cleanly.) When `3^t ≥ n`, this is 1. The loop stops with one candidate, after at most `⌈log₃ n⌉` weighings, which is the limit.

For the **lower bound**, the weighing has three replies, so `q` weighings give at most `3^q` conversations. Each light coin must produce its own conversation, or two coins would be mixed up. So `3^q ≥ n`.

**The full argument for the secret word.** Let the secret be `s_1 ... s_n` and let `A` be the number of `a`s in it. The baseline word `aa...a` matches exactly the places where the secret has `a`, so its reply is `A`. For a place `i`, the word that differs from the baseline only at place `i` (a `b` there) loses the match at `i` if `s_i = a`, and gains one if `s_i = b`. So its reply is `A - 1` when `s_i = a` and `A + 1` when `s_i = b`. The two cases give different numbers, and the reply says which. The program asks for places `1` to `n - 1`. After that it knows `s_1..s_{n-1}`, so it knows how many `a`s are among them; the place `n` holds an `a` exactly when `A` is larger than that number. The total number of questions is `1 + (n - 1) = n`, the limit.

**Check on the tiny examples.** In the nine-coin trace, the first weighing returns `=`, so the interval goes from `1..9` to `7..9`; the second weighing returns `<` and the interval is `7..7`. In the secret-word trace, the baseline reply is 2, the three change questions give 1, 3 and 3, and the secret is `abba`. The stress test runs each program a thousand times on random coins and random words, checks the answer against a plain program, and fails if the number of weighings passes the smallest `q` with `3^q ≥ n` (or if the number of questions passes `n`).

### What it costs

Light coin: `⌈log₃ n⌉` questions and `O(log n)` time. Secret word: `n` questions, `O(n)` time per question to build the word, so `O(n²)` in all; with `n ≤ 1000` that is a million steps and no problem.

The more important cost is hidden in the first run: the worst-case number of questions equals the bound exactly for the coin search, which means there is no slack. A single wasted question breaks the limit. The second run shows how quickly an *unbalanced* split loses the advantage.

{{code: ADH-05/splits.run.md}}

### Example problem E1: the light coin

> **Problem (interactive).** `n` coins look the same. One of them is lighter than the others. First the judge prints `n`. You may ask `? a b m` for coins `a..a+m-1` on the left pan and coins `b..b+m-1` on the right pan (the two ranges must not overlap, and every number must be between 1 and `n`). The judge replies `<` if the left pan is lighter, `>` if the right pan is lighter and `=` if they balance. You may ask at most `q` questions, where `q` is the smallest number with `3^q ≥ n`. Finish with `! k`, where `k` is the light coin.
>
> Limits: `1 ≤ n ≤ 10^5`.
>
> Example conversation for `n = 9` and the light coin 7: the judge prints `9`; you print `? 1 4 3`, read `=`; print `? 7 8 1`, read `<`; print `! 7`.

**Plan.**
1. **Interval** `lo..hi` of candidates, starting with all coins.
2. **Weigh** the first `m` against the next `m`, where `m = ⌈size / 3⌉`.
3. **Narrow** the interval by the verdict: `<` keeps the first group, `>` the second, `=` the rest.
4. **Print the single coin** when one candidate is left.

{{code: ADH-05/balance.teach.cpp region=solve}}

When `size = 2`, the value `m` is 1: the two coins go on the pans, the verdict decides. When the verdict is `=`, the interval would become `lo + 2..hi`, which is empty; that cannot happen when the light coin exists, because with two candidates the pans never balance.

The program was compared with a plain one that reads `n` and the light coin and prints the coin. The pretend judge builds each pan weight (1 for the light coin, 2 for any other) and fails the test when more than `q` weighings are asked, or when a reply is never read. The random inputs have `n` from 1 to 40 and every possible light coin. The hand-made inputs include `1 1`, `2 1`, `2 2`, `3 1`, `3 3`, `4 4`, `9 7`, `10 10`, `27 27`, `28 1`, `81 40` and `82 82`, which cover each size around a power of three.

**Cost.** `⌈log₃ n⌉` questions.

**Contest version.**

{{code: ADH-05/balance.contest.cpp region=snippet}}

### Example problem E2: the secret word

> **Problem (interactive).** The judge has a secret word of `n` letters, each `a` or `b`. First the judge prints `n` (the code below takes `n` as a parameter, as if it had been read already). You may ask `? w` for any word `w` of `n` letters `a` and `b`. The judge replies with the number of places where `w` and the secret have the same letter. You may ask at most `n` questions. Finish with `! s`, where `s` is the secret word.
>
> Limits: `1 ≤ n ≤ 1000`.
>
> Example conversation for the secret `abba`: you print `? aaaa`, read `2`; `? baaa`, read `1`; `? abaa`, read `3`; `? aaba`, read `3`; and print `! abba`.

**Plan.**
1. **Ask the baseline** `aa...a`. Its reply is the number of `a`s in the secret.
2. **For each place except the last,** ask the baseline with a `b` at that place. A reply one less than the baseline means the secret has `a` there; one more means `b`.
3. **Find the last place** from the count: the secret has an `a` there exactly when there are more `a`s in total than the program has found.
4. **Print the secret.**

{{code: ADH-05/mastermind.teach.cpp region=solve}}

The program uses exactly `n` questions: one baseline and `n - 1` changes. It could not use fewer by this method, since each change question reveals one letter. (A cleverer method that changes several places at once needs about `n / log₂ n` questions, which is the information bound for `2^n` secrets and replies between 0 and `n`. The limit `n` allows the simple method.)

The program was compared with a plain one that reads the secret and prints it. The pretend judge computes every reply from the secret and fails the test when more than `n` questions are used. The random secrets have 1 to 12 letters, in three mixes: equal numbers of each letter, mostly `a`, mostly `b`. The hand-made inputs include `a`, `b`, `ab`, `ba`, `aa`, `bb`, `aab`, `abb`, `bbba`, `aaaa`, `abababab` and twelve `b`s.

**Cost.** `n` questions, `O(n²)` time to build them.

**Contest version.**

{{code: ADH-05/mastermind.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where twenty questions stops helping
> The party game gives the counting rule. It leaves out some things.
>
> | The game says | What to remember |
> |---|---|
> | every question has two answers | a reply may have three values (a balance), many values (a count), or one value only (a question that carries no information). `k` in `k^q` is the *actual* number of different replies |
> | the animal is fixed in the guesser's head | an adaptive judge may change its choice, so the worst case is what counts, not an average over secrets |
> | all questions are equally good | a question that splits the candidates unevenly wastes part of its `k` replies. The bound holds only if each question is balanced |
> | the limit is the only goal | the time limit still applies: building a question can cost `O(n)`, and `n` of them cost `O(n²)` |
> | the bound shows that a strategy exists | it only shows that one is *not ruled out*. The strategy itself must be designed, as in the next section |

### Mistakes and misconceptions

> [!watch] Using floating-point logarithms for the budget
> `ceil(log(n) / log(3))` can be off by one at exact powers because of rounding. Compute the budget with a loop that multiplies, in 64 or 128 bits.

> [!watch] Rounding the part size down
> With ten coins, groups of three, three and four leave a group of four that needs two more weighings, and the total is 3 only by luck. Rounding the part size *up* makes the largest part as small as it can be and keeps the bound.

> [!watch] Spending a question to confirm what you already know
> A final "is it really coin 7?" costs a question and tells you nothing. When one candidate is left, print the answer.

> [!watch] Forgetting that equal replies also carry information
> In the balance, `=` is a reply like the others, and it means "the coin is among those not weighed". A program that handles only `<` and `>` fails whenever the verdict is `=`.

> [!watch] Counting queries only in the happy case
> The limit is on the worst case. Test every possible secret for small `n`, as the stress tests do, and not only a few typical ones.

> [!watch] Believing that more replies always mean fewer questions
> A reply of many values helps only when the question is built to *use* them. A question whose reply is nearly always the same number carries almost no information, whatever its range.

> [!watch] Reading a total limit as a limit for each test
> "At most 1000 questions" with 100 test cases can mean 10 for each. A program that needs 12 passes the sample with two tests and fails later. Look for the words "in total" or "for each test case", and divide if necessary.

### Check yourself

**1. The bound.** What is the smallest number of weighings that can find one light coin among 100 coins?

<details class="answer">
<summary>Show answer</summary>

Five. `3^4 = 81 < 100` and `3^5 = 243 ≥ 100`.

</details>

**2. The ten coins.** How should ten coins be split for the first weighing, and how many weighings does the search need?

<details class="answer">
<summary>Show answer</summary>

Weigh four against four and leave two off. The largest group has four coins, and `3^2 = 9 ≥ 4`, so two more weighings are enough. Three in all, which equals `⌈log₃ 10⌉ = 3`.

</details>

**3. Hand run.** In the secret-word problem with `n = 3` and the secret `bab`, what does the program ask and what does it get?

<details class="answer">
<summary>Show answer</summary>

`? aaa` reads 1 (one `a` in the secret). `? baa` reads 2, which is 1 + 1, so the first letter is `b`. `? aba` reads 0, which is 1 − 1, so the second letter is `a`. For the last letter: the secret has one `a` in all, and one has been found, so the last letter is `b`. The secret is `bab`.

</details>

**4. Lower bound.** Why can 1000 numbers never be told apart by 9 yes-or-no questions?

<details class="answer">
<summary>Show answer</summary>

Nine questions with two replies each give at most `2^9 = 512` different conversations. Fewer than 1000, so two numbers must share a conversation.

</details>

**5. Floating point.** Why is `ceil(log(243) / log(3))` risky?

<details class="answer">
<summary>Show answer</summary>

The exact value is 5, but the two logarithms are rounded, so the quotient can come out a little above 5 and `ceil` gives 6. A loop that multiplies by 3 until the product reaches 243 gives 5 exactly.

</details>

**6. Spot the bug.** A student splits the candidates into groups of `size / 3` (rounded down) and keeps the leftover coins off the scale. What goes wrong for `size = 8`?

<details class="answer">
<summary>Show answer</summary>

Take `size = 8`. The groups are 2, 2 and 4. When the verdict is `=`, the coin is in the group of four that stayed off, and four coins need two more weighings. That makes three weighings in all, but `⌈log₃ 8⌉ = 2`, so the limit is passed. Rounding up (`m = ⌈size / 3⌉`) fixes it.

</details>

### Variants and extensions

- **Unknown whether the coin is lighter or heavier.** There are `2n` candidates (each coin, light or heavy), so the bound is `3^q ≥ 2n`, and the strategy must keep a set of known-good coins to use as references.
- **A weighing that returns a number.** If the reply is the total weight, one weighing carries much more information; with the right choice of coins a single question can find the odd coin among many.
- **Several secrets at once.** `k` independent secrets need `k` times as many outcomes: the budget multiplies unless the questions can be combined.
- **Probing a count.** Replies that count matches (as in the secret word) can find all letters with about `n / log₂ n` questions, by asking about many places at once. That design is in [[ADH-09]].
- **Adaptive judges.** If the judge may change the secret, only the *number of candidates still consistent* matters; the structure `Candidates` below keeps that count and shows when a judge has contradicted itself.

{{code: ADH-05/snippets.cpp region=candidates-left}}

### What to practise next

- Go on to [[ADH-05.04]] for the search that halves.
- Work out the bound for a problem you know: 100 numbers, replies "less / equal / greater". How many questions are needed in the worst case?
- Implement the weighing of 12 coins where the odd one may be light or heavy; the bound is `3^3 = 27 ≥ 24`.

### Quick recap

- The budget is part of the problem. Over it means wrong answer.
- A question with `k` replies and `q` questions can tell apart at most `k^q` secrets: `k^q ≥ n`.
- Split the candidates into parts as equal as possible, and round the largest part up.
- Compute the budget with integer arithmetic, not logarithms.
- Do not spend a question on something you can work out.
- Count questions in your test and check the worst case over all secrets.
