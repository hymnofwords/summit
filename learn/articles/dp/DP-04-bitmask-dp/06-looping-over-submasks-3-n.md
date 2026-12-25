---
id: DP-04.06
title: "Looping over submasks (3^n)"
level: L5
hard: false
prereqs: [DP-04.01]
cues: ["enumerate submasks", "partition a set into groups", "split into teams", "3^n", "(sub - 1) & mask", "best grouping of up to 16 items", "cover a set with disjoint subsets"]
---

> [!story] The study groups
> A tutor has a small class. Every two students either help or distract each other, by a known score. The tutor may split them into any number of groups, and scores only count inside a group. Which split is best?
>
> Ten students already give 115,975 possible splits. Sixteen give over ten billion. Yet a short double loop finds the best one for sixteen in a fraction of a second.

The loop goes over all sets of students, and for each set over all the ways to choose the **next group** from it. A group is a subset of the set: a **submask**. This section gives the one-line loop that visits every submask, and shows why the total work is `3^n` and not `4^n`.

### The picture: carving off one group

> [!picture] Cut a group from the remaining class
> From the students not yet placed, choose who forms the next group. Then solve the rest, which is a smaller class. Do this for every choice and keep the best.
>
> | In the classroom | In the program |
> |---|---|
> | students still to place | `mask` |
> | the group carved off | a submask `g` |
> | the group's own score | `value[g]` |
> | students left after | `mask ^ g` |
> | best score for a class | `best[mask]` |

![The seven non-empty submasks of 1011 in decreasing order.](img/submasks.svg)

### The idea in plain words

**Count down through the submasks.** Starting at `g = mask`, the next one is `(g - 1) & mask`. Subtracting one flips the lowest set bit and turns on the bits below it. The `& mask` removes any bit that is not allowed. The sequence visits every submask, from largest to smallest.

### A tiny example by hand

> [!pause] Before the table: predict
> The mask is `1011`. How many non-empty submasks does it have? What follows `1000`?

{{trace: DP-04/groups.trace.md}}

After `1000` comes `0011`, not `0111`: bit 2 is outside the mask. Seven steps cover every non-empty submask once.

How does the loop get from `1000` to `0011`? It subtracts 1, which gives `0111`. Bit 2 in there does not belong to the mask. The AND with `1011` removes it, and `0011` is left.

So `(sub - 1) & mask` does two jobs. The subtraction goes down, and the AND jumps over every number that is not a submask.

### The precise version

**The loop.**

```text
for (g = mask; g > 0; g = (g - 1) & mask)
    use g and mask ^ g
```

The empty submask is not visited by this form. To include it, loop without the condition and break after processing `g = 0`.

**The partition DP.**
1. For every group `g`, compute `value[g]`.
2. `best[0] = 0`.
3. For each `mask`, `best[mask] = max over non-empty g inside mask of value[g] + best[mask ^ g]`.

{{code: DP-04/groups.teach.cpp region=solve}}

Rules to remember:

1. **Never write** `g >= 0` **as the condition:** after `g = 0` the formula returns `mask` again and the loop never ends.
2. **Submasks come in decreasing order.**
3. `best[mask ^ g]` **is already final,** because it is a smaller number than `mask`.
4. **Precompute** `value[g]` **once,** reusing the group without its lowest member.

### Why it works

**In one breath.** `g - 1` is the next smaller number, and `& mask` jumps to the next smaller number that is a submask.

**Proof.** Let `g` be a submask. Any submask smaller than `g` is at most `g - 1`. Write `g - 1`: it keeps the bits of `g` above the lowest set bit, clears that bit and sets all lower bits. Masking keeps the higher bits, and all allowed lower bits. That is the largest submask below `g`. So the loop visits submasks in decreasing order without gaps.

**Why the total is 3^n.** Look at a pair `(mask, g)` with `g` inside `mask`. Each of the `n` items is in one of three places: not in `mask`, in `mask` but not in `g`, or in `g`. So there are exactly `3^n` pairs.

**Check on the tiny example.** Three items give `2^3 = 8` submasks, seven non-empty. ✓

### What it costs

| `n` | `3^n` | `4^n` |
|:---:|:---:|:---:|
| 10 | 59 thousand | 1 million |
| 15 | 14 million | 1 billion |
| 18 | 387 million | 69 billion |

Sixteen items are comfortable and eighteen are possible. The naive "for every `g` test whether it is inside `mask`" costs `4^n`.

### Example problem E1: the study groups

> **Problem.** `n` students and a symmetric table of scores. Split them into groups to maximise the sum of scores of pairs that share a group.
>
> Limits: `1 ≤ n ≤ 16`, scores from `-10^9` to `10^9`.

**Plan.** Precompute the value of each group, then partition.

**Testing.** The program was compared with a brute force over all set partitions for `n <= 8`.

**Contest version** removes the repeats: the group must contain the lowest remaining student.

{{code: DP-04/groups.contest.cpp region=snippet}}

**The saving.** A partition has no order, so forcing the lowest student into the next group, the same idea as in [[DP-04.04]], halves the work again.

### Other uses of the same loop

| problem | value of a group | combine |
|:---|:---|:---|
| minimum number of teams, each must be valid | 1 if valid | min of sums |
| split into exactly `k` parts | part cost | add a dimension for `k` |
| fair division: minimise the largest part | part total | min of max |
| count colourings of a graph | 1 if independent | sum of products |

The last one gives a `3^n` method for the chromatic number: a colour class is an independent set.

### Example problem E2: fewest quarrel-free teams

> **Problem.** Some pairs of students refuse to share a team. Find the fewest teams.

Call a set **calm** if it holds no quarrelling pair. A set is calm when it is calm without its lowest member and that member has no enemy in the rest:

```text
calm[g] = calm[rest] and (enemies[low] AND rest) = 0
```

Then partition into calm groups:

```text
teams[0] = 0
teams[mask] = min over calm g inside mask of teams[mask without g] + 1
```

Take five students in a ring, each quarrelling with both neighbours. Calm groups have at most two members, so at least three teams are needed, and three suffice: `{0, 2}`, `{1, 3}`, `{4}`. In graph language this is the chromatic number of a cycle of length five.

### Listing only good groups

When few groups are valid, do not loop over all submasks. Keep a list of valid groups and, for each mask, try those that contain its lowest item. For groups of size at most three among 20 items there are at most 1,350 groups, and only about 190 contain any given item. The work falls from `3^20`, about 3.5 billion, to about 200 million.

### Numbered groups

If there are exactly `k` different rooms, keep the room number in the state.

```text
best[i][mask] = best over g inside mask of best[i-1][mask without g] + value[i][g]
```

The cost is `O(k * 3^n)`. Rooms that differ may receive the empty set, so include `g = 0` if the rules allow an empty room. The submask loop with the condition `g > 0` leaves it out, so handle it separately by copying the previous row first.

### Reading the loop aloud

It helps to say what the three numbers mean. `mask` is everyone still to be placed. `g` is who goes now. `mask ^ g` is who waits. The exclusive or works as subtraction only because `g` lies inside `mask`. If it did not, `^` would add bits, and the index would point to a set that has nothing to do with the problem. That is why the loop must produce submasks and nothing else.

### Worked example: three students, all groups

Scores: 0 and 1 like each other (5), 0 and 2 do not (-3), 1 and 2 a little (2). First the value of every group:

| group | alone | `{0,1}` | `{0,2}` | `{1,2}` | `{0,1,2}` |
|:---|:---:|:---:|:---:|:---:|:---:|
| value | 0 | 5 | -3 | 2 | 4 |

Now the best partition for each mask, with the group of the lowest member chosen first:

- `{0,1}`: together 5, separately 0. Best 5.
- `{0,2}`: together -3, separately 0. Best 0.
- `{1,2}`: best 2.
- `{0,1,2}`: `{0}` with best `{1,2}` gives 2. `{0,1}` with `{2}` gives **5**. `{0,2}` with `{1}` gives -3. All together 4.

The answer is 5: student 2 works alone. Only four groups had to be tried for the full mask, those that contain student 0. That is the point of the "lowest member" rule.

### What does it cost really?

| `n` | `2^n` | `3^n` | with the lowest member fixed |
|:---:|---:|---:|---:|
| 12 | 4,096 | 531,441 | 265,720 |
| 15 | 32,768 | 14,348,907 | 7,174,453 |
| 16 | 65,536 | 43,046,721 | 21,523,360 |
| 18 | 262,144 | 387,420,489 | 193,710,244 |
| 20 | 1,048,576 | 3,486,784,401 | 1,743,392,200 |

Fixing the lowest member saves exactly half: `(3^n - 1) / 2` pairs remain. Up to 16 the loop is comfortable, 18 is possible in C++, and 20 needs another idea.

### Another idea: count instead of divide

For "fewest calm teams" one does not need the division at all, only the question "is it possible with `k` teams?" Let `i(S)` be the number of calm sets inside `S`, the empty one included. Choose `k` calm sets in any way, overlaps allowed. How many of these choices cover everyone? By inclusion–exclusion:

`c(k) = sum over all S of (-1)^(n - |S|) · i(S)^k`.

If `c(k)` is not zero, `k` teams are enough. (Overlaps do not matter. A part of a calm set is calm too, so you can remove doubles.)

**Three students who all quarrel with one another.** A set with `s` members contains `s + 1` calm sets: the empty one and the single students.

- `k = 2`: `4² - 3·3² + 3·2² - 1 = 16 - 27 + 12 - 1 = 0`. Not possible.
- `k = 3`: `4³ - 3·3³ + 3·2³ - 1 = 64 - 81 + 24 - 1 = 6`. Possible, and 6 is the number of ways to give the three teams names.

The values `i(S)` come from a simple recurrence: with the lowest member `v` of `S`, `i(S) = i(S without v) + i(S without v and its enemies)`. So `2^n` steps for the table and `2^n` per `k`. With 20 students that is about 20 million steps in place of 1.7 billion. The numbers become large; calculate modulo a prime. A wrong zero is then very unlikely.

### Which one do I take?

- You need the best **sum of values** over the groups: submask loop.
- You need only the **number** of valid groups: inclusion–exclusion.
- There are few valid groups: list them.
- Groups have size at most two: matching, [[DP-04.04]].

### Where the picture breaks

> [!picture] Where carving off stops helping
> The DP assumes groups do not affect each other.
>
> | The picture says | What to remember |
> |---|---|
> | group scores add up | rules linking two groups need more state |
> | order of groups is irrelevant | if groups are numbered and differ, keep the group number |
> | any subset can be a group | with many constraints, list only the valid groups |
> | `3^n` is fine | above 18 use faster subset convolution or smarter search |

### Mistakes and misconceptions

> [!watch] Infinite loop at zero
> For the mask `101` the loop visits `101, 100, 001, 000`. You expect it to stop now. But `(0 - 1) & 101` is `101` again, and with `g >= 0` it starts from the beginning. Signed and unsigned types behave alike. Use `g > 0`, and handle the empty set after the loop.

> [!watch] Skipping the empty part when it is allowed
> The usual loop `for (g = mask; g; g = (g-1) & mask)` ends before `g = 0`. For "give any part of the sweets to A and the rest to B" the case "A gets nothing" is then missing: 7 instead of 8 ways for three sweets. Handle 0 after the loop.

> [!watch] Computing the value of a group inside the loop
> For 16 people there are 43 million pairs of mask and submask. Adding up the scores of a group costs up to 120 steps more each time. Compute `value[g]` once for all `2^n` groups before the loop starts.

> [!watch] Allowing the empty group
> With `g = 0`, the formula reads `best[mask] = value[0] + best[mask]`: the entry depends on itself, and it is not finished yet. For a minimum the result may even stay infinite. Every group in a partition has at least one member.

> [!watch] Counting ordered splits
> Three people can be split into two groups in 3 ways. If each group in turn may be any submask, you count (A, BC) and (BC, A): 6. For `k` groups the factor is `k!`. Let each group contain the lowest member who is still free.

> [!watch] Testing every smaller number as a submask
> `for (g = 0; g <= mask; ++g) if ((g & mask) == g)` is correct, but it walks through all numbers. For 16 bits that is about 2·10^9 steps in total, against 43 million. The step `(g - 1) & mask` jumps over everything that does not fit.

> [!watch] Using the step for supersets
> For all masks that **contain** `m`, `(g - 1) & m` goes the wrong way and finds submasks. Going up, the step is `(g + 1) | m`: add one, then switch the required bits on again. Start at `m` and stop at `2^n`.

### Check yourself

**1. Predict.** Submasks of `101`, in loop order?

<details class="answer">
<summary>Count down</summary>

`101, 100, 001`, and then the loop stops at zero.

</details>

**2. True or false.** The loop visits submasks in decreasing order.

<details class="answer">
<summary>g - 1</summary>

True. Each step subtracts at least 1, and the AND can only make the number smaller.

</details>

**3. Find the bug.** `g = (g - 1) | mask`.

<details class="answer">
<summary>Which operator removes bits?</summary>

`&` keeps only bits of the mask. `|` adds them all back.

</details>

**4. What changes if...** you need supermasks of `g` instead?

<details class="answer">
<summary>Loop the complement</summary>

Enumerate submasks of `all ^ g` and add `g` to each.

</details>

**5. Compute by hand.** `(1000 - 1) & 1011`.

<details class="answer">
<summary>Binary</summary>

`0111 & 1011 = 0011`.

</details>

**6. Explain it back.** Why is the total `3^n`?

<details class="answer">
<summary>Three places per item</summary>

Each element has three possible places: outside the mask, inside but not chosen, or chosen. `n` independent choices of three give `3^n`.

</details>

### Change one thing

Require every group to have at most three students. Predict the effect on the loop. Skip submasks with more than three bits, or generate only those groups directly, which costs about `2^n * n^2` and is much faster.

### Variants and extensions

- **Sum over subsets** computes all submask sums faster, next section.
- **Subset convolution** combines two tables over disjoint subsets in `O(2^n n^2)`.
- **Counting groupings.** Let the group with the lowest free element be the submask. Each partition is then counted once, and the totals are the Bell numbers ([[CMB-05.07]]).
- **Steiner trees.** At a vertex, the set of joined points splits into two submasks ([[RARE-10.01]]).

### What to practise next

- Print all submasks of `11010` on paper.
- Count set partitions of 5 items with the DP.
- Continue with sum over subsets.

### Quick recap

- `g = (g - 1) & mask` visits all non-empty submasks.
- Stop when `g` is zero.
- Total pairs are `3^n`.
- Force the lowest member to avoid repeats.
