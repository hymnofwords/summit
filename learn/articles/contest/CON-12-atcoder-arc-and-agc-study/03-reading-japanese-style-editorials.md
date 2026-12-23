---
id: CON-12.03
title: "Reading Japanese-style editorials"
level: L8
hard: true
prereqs: [CON-12.02]
cues: ["reading editorials", "machine translated editorial", "invariant and reachability", "flip two adjacent signs", "claim and proof"]
---

> [!story] The recipe with gaps
> You have an old recipe: "Prepare the dough as usual. Fill. Bake until done." Each sentence is right. Whoever has baked it a hundred times needs no more. You stand in the kitchen and do not know how much flour to take.
>
> Many solutions of hard problems (**editorials**) are written like this, at AtCoder particularly tersely, and sometimes only in Japanese. They are not badly written. They are written for people who know the usual steps. Reading them is a craft that can be learnt: take the text apart into claims, and test each one yourself.

### The picture: from the recipe to the dish

> [!picture] Filling the gaps
> Each sentence of the source becomes a claim that one can test.
>
> | In the kitchen | With the editorial |
> |---|---|
> | the name of the dish | the final formula |
> | "as usual" | a step nobody explains |
> | tasting in between | testing a claim with a brute force |
> | writing the recipe down in your own words | your own proof |
> | cooking it alone tomorrow | solving the problem again without the text |

![A step you cannot test is a step you have not understood.](img/signs.svg)

### The idea in plain words

Nearly every solution to a problem with operations consists of three claims:

1. **What never changes?** (invariant) This limits what is possible.
2. **What can be reached?** (reachability) This shows that the limit is really attained.
3. **What is the best among the reachable things?** (optimisation)

Look for these three in the text. If one is missing, that is the gap you have to fill.

### A tiny example by hand

The operation: choose two neighbours and change both signs. The numbers −1, 5, 5:

{{trace: CON-12/signs.trace.md}}

The largest total is 9: the original. One minus sign always remains.

> [!pause] Predict first
> Which **sets of places** can have their sign changed in the end?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Exactly those with an even number of places. The proof follows below.
>
> </details>

### The precise version

The text of an editorial could read: "Parity of the number of negatives is invariant. Any even set can be flipped. The answer is `Σ|a_i|`, minus `2·min|a_i|` if the number is odd."

Three sentences, three claims:

| sentence | kind | test |
|---|---|---|
| the parity stays the same | invariant | try all operations for `n = 4` |
| every even set is reachable | reachability | print the set of all reachable patterns |
| the formula | optimisation | compare with a search |

{{code: CON-12/signs.teach.cpp region=solve}}

### Why it works

**Invariant.** Each operation changes the sign at two places. The number of negatives changes by −2, 0 or +2. So "even or odd" remains.

**Reachability.** To change only the places `i < j`: apply the operation to `(i, i+1)`, `(i+1, i+2)`, …, `(j−1, j)`. All places in between are changed twice, and so not at all. Every even set can be divided into pairs. So every even set is possible.

**Optimisation.** Without restrictions, one would make everything positive: `Σ|a_i|`. With an even number of negatives, that works. With an odd one, at least one negative remains. It costs twice its amount, so take the smallest amount. If a 0 is among the numbers, it costs nothing.

**In one breath.** The invariant gives the limit, reachability shows that it is attained.

**Check on the tiny example.** `1 + 5 + 5 − 2·1 = 9` ✓.

### What it costs

`O(n)`. In the editorial, that would not even be mentioned.

### Example problem E1: changing signs

> **Problem.** Print the largest total reachable by negating adjacent pairs.
>
> Limits: `n ≤ 9` in the tests.
>
> Example: `-1 5 5` gives 9.

**From first reading to a plan.** Sum of absolute values, subtract for odd parity.

**Testing.** Compared with a search over all reachable arrays.

{{code: CON-12/signs.contest.cpp region=snippet}}

### A second text, taken apart

The problem: "A permutation is given. Reversing **two** neighbours costs 1. Reversing **three** neighbours costs nothing. Sort with the least cost." The editorial could say:

> "The free operation does not change the parity of the position. So count the elements whose parity differs from the target; one paid operation repairs two. The answer is half the count."

Now sentence by sentence:

**Claim 1:** "does not change the parity of the position." Reversing `x y z` to `z y x` moves `x` and `z` by two places, `y` not at all. ✓. It is an invariant for the free operation.

**The gap:** can the free operation really sort everything within the even places? Reversing three = exchanging two neighbours **among the even places** (or the odd ones), without touching anything else. By exchanging neighbours one can sort anything (bubble sort). ✓. That sentence was missing in the text.

**Claim 2:** "one paid operation repairs two." It exchanges neighbours, so each of the two changes its parity. At best, both were wrong before. So at least `count/2` paid operations are needed. That is the lower limit.

**The next gap:** can one always find a pair in which both are wrong? There are as many wrong elements on even places as on odd ones. (Because the number of even places is the same before and after.) With free operations, one brings a wrong one from the even places next to a wrong one from the odd places. ✓.

**Example.** 2 4 3 1: 2 stands at the place 1 and belongs to 2: wrong. 4 at 2, belongs to 4: right. 3 at 3: right. 1 at 4, belongs to 1: wrong. Two wrong ones: the answer is 1. A brute force over all permutations of five elements confirms the formula.

Of four necessary arguments, the text had contained two. That is quite normal.

> [!pause] Quick check
> Which of the four arguments shows that it cannot be cheaper?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Claim 2: one paid operation repairs at most two.
>
> </details>

### Words that hide a gap

| In the text | Ask yourself |
|---|---|
| "it is easy to see" | Can I write the proof in two sentences? |
| "it suffices to consider …" | Why is nothing better among the rest? |
| "without loss of generality" | Which symmetry is being used? |
| "by induction" | What exactly is the claim for `n`? |
| "the rest is simple" | What is the complexity of the rest? |
| "it is well known" | What is the name of the theorem? Look it up. |

### Testing one claim with ten lines

The claim: "every even set of places can be flipped". Represent a set of places as a mask, and an operation as "xor with 11 at some position". Begin with 0 and collect everything that can be reached:

```pseudo
seen = {0}, queue = [0]
while the queue is not empty:
    m = take the first
    for i = 0 … n - 2:
        t = m xor (3 << i)
        if t is new: add it to seen and to the queue
print the size of seen, and every m in seen with an odd number of ones
```

For `n = 4`, the size is 8 = `2^3`, and no odd mask appears. For `n = 5`: 16. So in two minutes you know: the claim is right for these, and the number of reachable patterns is half of all.

Such a test does more than say yes or no. If the size had been 4 or 5, you would have looked at the reachable masks and seen what **else** stays the same. That is how one finds an invariant which the text has not mentioned.

### Japanese texts

A machine translation is usually good enough if you know the technical words, because it often translates just these oddly. Formulas, code and limits need no translation.

| Japanese | Meaning |
|---|---|
| 解説 | editorial, explanation |
| 問題文 | statement |
| 制約 | constraints, limits |
| 入力, 出力 | input, output |
| 数列, 順列 | sequence, permutation |
| 部分列, 連続部分列 | subsequence, connected subsequence |
| 操作 | operation |
| 偶奇 | parity (even or odd) |
| 必要十分条件 | necessary and sufficient condition |
| 高々 | at most |
| 互いに素 | coprime |
| 余り | remainder |
| 頂点, 辺, 木 | vertex, edge, tree |
| 累積和 | prefix sums |
| 二分探索 | binary search |
| 尺取り法 | two pointers |
| 動的計画法 | dynamic programming |
| 帰納法 | induction |
| 自明 | trivial, needs no proof |

Copy the table into your notebook and add to it. After twenty editorials, you recognise the most frequent ones. Then even the untranslated text tells you which method was meant. And sample solutions in C++ are written in a language you already know.

**A tip for the translation:** "subsequence" and "connected subsequence" are easily confused. If a claim seems to be wrong, first check this word in the original.

### How to work with an editorial

1. **Not too early.** First an honest attempt: at least 45 to 90 minutes for problems at your limit. Write down what you have tried.
2. **Read only as far as the first new thought.** Close the text, and try again with it. Often the rest follows by itself.
3. **Take it apart** into claims, as above.
4. **Test** each claim with a small program if you are not sure.
5. **Write the proof** in your own words, without looking.
6. **Code it alone.** If you have to look, note where.
7. **Name the thought in one sentence:** "The free operation works on even and odd places separately." This sentence is what you take with you.
8. **Again after one or two weeks,** without the text.

**How long may this take?** For a problem above your level, two hours for one page are normal. If after that a gap remains, write it down as an exact question: "Why can a wrong element from the even places always be brought next to a wrong one from the odd places?" Such a question can be asked in the comments, and it will be answered. "I do not understand the editorial" will not.

**Several editorials.** Often there is one by the author and others by users. If one does not help, read another. The same thought in different words often makes it click.

### Where the picture breaks

> [!picture] Where the kitchen differs
> A recipe leads to the dish even if you do not understand it. An editorial does not.
>
> | The picture suggests | What is true |
> |---|---|
> | follow the steps, and it works | copying the formula gets the points, but teaches nothing for the next problem |
> | the recipe tells how it was found | hardly ever: the text shows the finished way and hides the wrong ones |
> | one recipe per dish | usually there are several solutions; the official one need not be the easiest |
> | the cook makes no mistakes | misprints happen; your brute force decides |

### Mistakes and misconceptions

> [!watch] Nodding instead of explaining
> Every sentence sounds right, and you close the page. An hour later you cannot say why the third step holds. Close the text and explain it aloud, as to a friend. Where you get stuck, read on from there.

> [!watch] Going from the formula straight to the code
> The editorial says "the answer is the sum minus twice the largest odd one". You type it in, it is accepted, and a week later you do not recognise the same thought in another task. Before coding, write one sentence of your own: why is it right?

> [!watch] Taking the invariant for the whole solution
> The editorial shows: the parity never changes. So half of the targets are impossible. It does not follow that you can reach the other half. Look for the second part of the text, the construction. Without it the solution is not finished.

> [!watch] Zeros forgotten
> In the sign problem, a 0 can take the remaining minus sign. The formula covers this, since `min|a_i| = 0`. An own case distinction can go wrong here.

> [!watch] Blaming the text first
> Your small example contradicts the editorial. Usually it breaks a condition of the statement, such as "all values are different". Check in this order: the statement, your brute force, and only then the text.

> [!watch] Collecting only new tricks
> "Prefix sums, I know that already", and you turn the page. But the hard part was to see that the condition can be written as a difference of two prefixes. Note not only the tool, but also **what in the statement** pointed to it.

> [!watch] Reading ten editorials without solving a problem
> After reading, everything seems clear. In the contest there is no text that names the idea. Reading trains recognising, solving trains finding. After each editorial, solve one related problem without help.

### Check yourself

**1. Compute by hand.** The best sum for −3, −2, 4, −1?

<details class="answer">
<summary>Answer</summary>

Three negatives: odd. `3 + 2 + 4 + 1 = 10`, minus `2·1 = 8`.

</details>

**2. Compute by hand.** The cost of sorting 3 2 1 in the second problem?

<details class="answer">
<summary>Answer</summary>

3 at the place 1 belongs to 3: same parity. 2 is right, 1 as well. The answer is 0: one free operation.

</details>

**3. Predict.** For the operation "change the signs of **three** neighbours": is the parity of the number of negatives still invariant?

<details class="answer">
<summary>Answer</summary>

No. It changes by an odd number each time: 3, 1, −1 or −3.

</details>

**4. True or false.** If a brute force for all `n ≤ 7` confirms the formula, it is proved.

<details class="answer">
<summary>Answer</summary>

False. It is very probable, but a pattern can break off later. Points on a circle give 1, 2, 4, 8, 16 regions, and then 31.

</details>

**5. Find the bug.** "Every operation changes two signs, so every even set can be reached."

<details class="answer">
<summary>Answer</summary>

That is only one direction: only even sets **can** be reached. That all of them are needs the construction with the chain.

</details>

**6. What changes if.** the operation is allowed for any two places, not only neighbours?

<details class="answer">
<summary>Answer</summary>

Nothing in the answer. The reachable sets are the same; only the chain is no longer necessary.

</details>

**7. Explain it back.** Why does one need both an invariant and reachability?

<details class="answer">
<summary>Answer</summary>

The invariant gives an upper limit for what is possible. Reachability shows that this limit is not too generous. Only both together determine the answer exactly.

</details>

### Change one thing

The numbers stand in a **circle**, and the last one is also a neighbour of the first. Predict which claims have to be examined again.

Only reachability could change, since there are more operations. The invariant remains: still two signs at a time. All even sets were already reachable. So the answer is the same. Going through the claims one by one, you see this in half a minute.

### Quick recap

- Take the text apart: invariant, reachability, optimisation.
- Look for gaps; "easy to see" marks them.
- Test claims with a brute force, then prove them yourself.
- A small list of Japanese words goes a long way.
- Read only as far as the first new thought; solve it again after some weeks.
