---
id: ADH-13.01
title: "Binary search against adaptive judges"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["binary search against adaptive judges", "judge may lie once", "at most one wrong answer", "Ulam game", "search with errors", "Berlekamp weight", "noisy binary search", "one reply may be false"]
---

> [!story] The guard who is allowed one lie
> A guard has chosen a locker number from 1 to 1000. You ask yes-or-no questions of the form "is it at most m?". The guard must answer truthfully, except that **once**, whenever they like, they may lie. You have 15 questions. Plain binary search needs 10, so you have 5 to spare. How will you spend them?

The natural first attempt is to halve, believe every reply and hope. One false reply sends you into the wrong half, and no later truthful reply can bring you back. The smallest failure has two values: secret 1, first reply false, and the program announces 2.

The second attempt is to ask everything twice, and a third time when the two replies differ. It works. It costs `2⌈log₂ n⌉ + 1` questions, which is 21 for 1000 lockers. That is too many.

This lesson extends the hostile judge of [[ADH-09.03]]. There, the judge chose a secret late. Here it also chooses when to deceive you, and it does so after seeing your question.

### The picture: a detective's two lists

> [!picture] Suspects with strikes
> A detective has one witness who lies at most once. Every suspect starts on the clean list. A statement that rules a suspect out gives that suspect a strike. One strike is not proof, because that statement may have been the lie. Two strikes are proof, because the witness cannot lie twice.
>
> | In the office | In the program |
> |---|---|
> | a suspect | a possible secret `v` |
> | a statement from the witness | a reply |
> | a strike | the reply is false if the secret is `v` |
> | the clean list | values with 0 strikes |
> | the one-strike list | values with 1 strike |
> | crossed out | values with 2 strikes |
> | one name left | you may answer |

![The numbers 1 to 12 after two replies: 1 to 9 carry one strike and 10 to 12 are clean.](img/01.svg)

**Where the picture breaks.** A detective may ask anything. Your program may ask only threshold questions, and a threshold cannot pick an arbitrary handful of suspects.

### The idea in plain words

Never throw a value away on one reply. Count, for each value, how many replies disagree with it. Remove it at two. The new difficulty is choosing the question, because a clean value and a one-strike value are not equally hard to finish.

### A tiny example by hand

The secret is 9 among 1 to 12, and the judge lies on the second question. Predict the first row before you read it: which values gain a strike when the reply to "at most 6?" is no?

{{trace: ADH-13/liar.trace.md}}

The first table shows the whole game. After question 2, the secret sits on the one-strike list, because the lie struck it. It still survives. The false reply costs a few questions, not the game.

> [!pause] Why can 9 never be crossed out in this game?
> <details class="answer">
> <summary>It collects at most one strike</summary>
>
> A strike for 9 means a reply that is false when the secret is 9. There is exactly one such reply, the lie. Every other reply is truthful.
>
> </details>

### Why counting values is not enough

The tempting question splits the *number* of living values in half. A value with one strike needs one more contrary reply to die. A clean value needs two, so it can survive many more histories.

Suppose `q` replies are still to come. A clean value may be the secret while the judge lies at any one of those replies, or never. That is `q + 1` possible futures. A one-strike value may be the secret only if every later reply is true. That is 1 future.

So give a clean value the weight `q + 1` and a one-strike value the weight 1. Ask the threshold whose two sides have the most equal **weight**. This weighting is due to Berlekamp, and the game itself is often called Ulam's game.

### The second picture: a pair of scales

> [!picture] Parcels on a balance
> Heavy parcels and light parcels sit on a shelf in numbered order. You split the shelf at one point and put each side on a pan. You move the cut until the pans are as level as they can be.
>
> | At the scales | In the program |
> |---|---|
> | a heavy parcel | a clean value, weight `q + 1` |
> | a light parcel | a one-strike value, weight 1 |
> | the cut in the shelf | the threshold `m` |
> | the heavier pan | the side the judge will keep |
> | level pans | the best question |

**Where the picture breaks.** Parcels keep their weight. Here every clean parcel gets lighter after each question, because fewer replies remain in which to lie.

### The precise version

Keep `lies[v]` in `{0, 1, 2}` for each `v` in `1..n`. A value is **alive** while `lies[v] < 2`. Let `left` be the number of questions you still plan to use.

1. If only one value is alive, print it.
2. Set the weight of `v` to `left + 1` if clean, 1 if struck once, 0 if dead.
3. Choose `m` in `1..n-1` with the smallest difference between the weight of `1..m` and the weight of `m+1..n`.
4. Ask "is the secret at most `m`?".
5. Add a strike to every value the reply contradicts, and subtract 1 from `left`.

{{code: ADH-13/liar.hpp region=state}}

{{code: ADH-13/liar.hpp region=choose}}

{{code: ADH-13/liar.teach.cpp region=solve}}

The budget passed to the chooser is the counting bound plus one spare question.

### Why it works

> [!why] One sentence
> Only contradicted values gain strikes, the true secret is contradicted at most once, so it is alive at the end and it is the only one.

**Correctness.** The secret is contradicted only by the lie, so `lies[secret] ≤ 1` for the whole conversation. When a single value is alive, it must be the secret.

**Termination.** Take the smallest and largest living values, `a < b`. Any question with `a ≤ m < b` strikes exactly one of them, whatever the reply. Weights of living values are positive, so some such cut has a smaller difference than the empty cut. The chooser therefore always picks one. Each question adds at least one strike to a living value, and only `2n` strikes exist.

**The lower bound.** Count pairs of (secret, time of the lie). With `q` questions there are `n(q + 1)` such stories. Two different stories with different secrets must produce different reply strings, or you could not tell the secrets apart. Each string has `q` bits. So `n(q + 1) ≤ 2^q`. That is the **counting bound**, a stronger form of the `k^q ≥ N` rule of [[ADH-09.04]].

**The budget.** The bound does not prove that the rule reaches it. Threshold questions cannot always split the weight evenly. So the program does not guess. It was checked by exploring every reply path, and the last lines of the trace report the result.

The rule matched an exhaustive search for the best threshold strategy at every size where that search was run, up to 24. It needs at most one question more than the counting bound for every `n` up to 600. A separate run of the same check up to 1000 gave the same result.

> [!pause] For n = 1000 the counting bound is 14 and the rule uses 15. What does "ask twice" use?
> <details class="answer">
> <summary>21 questions</summary>
>
> Ten halvings, each asked twice, plus one tie-break. The weighted rule saves six questions.
>
> </details>

### What it costs

Each question scans all `n` values to choose `m` and to add strikes. That is `O(n log n)` work in total, and `O(n)` memory. For `n` up to about `10^6` this is fine. For `n = 10^18` keep the living values as a few intervals, each with a strike count. The weight of a prefix is then a sum over intervals, and the cut is found by division.

### Example problem E1: asking twice

> **Problem (interactive).** `1 ≤ n ≤ 10^9`. The judge may lie once. Find the secret with at most 61 questions.

The limit is generous, since `2 · 30 + 1 = 61`. Simplicity wins here. Ask "at most mid?" twice. If the replies agree, they are true, because two equal lies are impossible. If they differ, one was the lie, so a third reply is truthful.

{{code: ADH-13/twice.contest.cpp region=snippet}}

Read the limit before choosing. A limit near `2 log₂ n` allows this. A limit near `log₂ n + log₂ log₂ n` demands weights.

### Example problem E2: a judge with no lie but no secret

> **Problem.** The judge is adaptive and truthful. You must find a number in `1..n` with threshold questions.

This is the case with weight 1 for every value. The judge keeps the larger side, and halving the living set is optimal: `⌈log₂ n⌉` questions. Set every lie count to "one strike" and the chooser above does exactly this. The lie version is the same algorithm with a richer state.

### Example problem E3: the first reply

With `n = 12` and budget 8, every value is clean with weight 9. The total is 108, so each side should weigh 54, which is six values. The first question is "at most 6?". Ties in the state make the first question ordinary halving. The difference appears once the two lists have different sizes.

### Where the picture breaks

> [!picture] Limits of the detective
> | The story suggests | What is true |
> |---|---|
> | any group of suspects can be questioned | only prefixes can, in this program |
> | the witness lies for a reason | the judge lies at the worst moment for you |
> | two lists are enough | with `k` lies you need `k + 1` lists |
> | a strike is a mark on paper | for huge `n` strikes belong to intervals |

For `k` lies the weight of a value with `j` strikes and `q` questions left is the number of ways to place at most `k - j` more lies: `C(q,0) + ... + C(q,k-j)`.

### Mistakes and misconceptions

The trace compares two tempting rules with the weighted one.

{{trace: ADH-13/liarbug.trace.md}}

> [!watch] Believing every reply
> Input: `n = 2`, secret 1, first reply false. The program answers 2. Keep strikes instead of shrinking a range.

> [!watch] Splitting by the number of living values
> It works, but at `n = 64` it needs 13 questions where weights need 10. Balance weights.

> [!watch] Removing a value after one strike
> The judge may lie once. If the secret is 9 and the second answer is the lie, one strike removes the 9, and the search ends with a wrong number. A value is out only after its **second** strike.

> [!watch] Letting a strike count run past two
> Dead values do not matter, but a counter that keeps rising makes equal states look different. A memo search then never ends. Cap it at two.

> [!watch] Stopping when the clean list has one name
> In the trace, after question 3, value 10 is the only clean one, yet the secret is 9. Stop only when one value is alive on **both** lists.

> [!watch] Asking the same question twice without a plan
> Repeating works only if you also count the tie-break. The worst case is `2⌈log₂ n⌉ + 1`, not `2⌈log₂ n⌉`.

> [!watch] Testing only with a fixed secret and a fixed lie position
> A rule can pass random tests and fail one reply path. Explore both replies at every step on small sizes.

### Check yourself

**1.** True or false: two identical replies to the same question are always correct.

<details class="answer">
<summary>Think about how many lies that would need</summary>

True, when only one lie is allowed. Both replies being false needs two lies.

</details>

**2.** Compute the counting bound for `n = 8`.

<details class="answer">
<summary>Try q = 5 and q = 6</summary>

At `q = 5`, `8 · 6 = 48 > 32`. At `q = 6`, `8 · 7 = 56 ≤ 64`. The bound is 6. The table shows that thresholds need 7.

</details>

**3.** A value is clean and three questions remain. How many futures keep it as the secret?

<details class="answer">
<summary>Where can the lie go?</summary>

Four: the lie at the first, second or third remaining question, or no lie.

</details>

**4.** Find the bug: the chooser loops `m` from 1 to `n`.

<details class="answer">
<summary>What does m = n ask?</summary>

"Is the secret at most n?" is always true for any honest reply. It can waste a question, and if all cuts tie it might repeat for ever.

</details>

**5.** What changes if the judge never lies?

<details class="answer">
<summary>One list is enough</summary>

A value dies at its first strike. All living values weigh 1, and the rule is plain halving.

</details>

**6.** Explain why the judge cannot prevent progress.

<details class="answer">
<summary>Look at the two extreme living values</summary>

A cut between them contradicts one of them under either reply, so some strike is added every time.

</details>

**7.** Which plan fits "n ≤ 100, one lie, at most 30 questions"?

<details class="answer">
<summary>Compare 30 with 2 log n + 1</summary>

`2 · 7 + 1 = 15`. Asking twice is far inside the limit, so use it.

</details>

### Variants and extensions

Change one thing: let the judge lie **only on "yes" replies**. A no reply is then proof. Draw the strikes again and decide which questions deserve repeating. Another variant gives a probability of error instead of a count. Then no value ever dies, and you multiply scores until one dominates. That needs a probability argument, not this one.

### Quick recap

- A noisy reply strikes values; it does not delete them.
- Balance futures: clean weighs `left + 1`, one strike weighs 1.
- `n(q+1) ≤ 2^q` bounds any strategy from below.
- Check the rule by exploring every reply path.
