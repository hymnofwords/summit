---
id: DP-10.10
title: "Open groups: splitting people into teams while you sweep"
level: L7
hard: false
prereqs: [DP-10.04]
cues: ["partition into groups", "sum of max minus min over groups", "imbalance of a team", "how many teams are still open", "count partitions with total cost at most x"]
---

> [!story] The coding company
> A company has `n` programmers with skills from beginner to expert. They are split into teams of any size. A team is unbalanced by the difference between its strongest and its weakest member. The boss wants to know: in how many ways can the teams be formed so that all imbalances together are at most `x`?
>
> For 100 people the number of splits has more than 100 digits. A mask of "who is placed already" is useless. But do you really need to know who is in which team? Think of the people coming through the door in order of skill.

### The picture

> [!picture] Tables that wait for one more guest
> The guests arrive from weakest to strongest. Some tables are closed. At others a sign says "we wait for someone stronger". While time passes from one guest to the next, each waiting table gets more unbalanced by the same amount.
>
> | At the door | In the program |
> |---|---|
> | the next guest | position `i` in the sorted list |
> | the tables with a sign | `open`, only their number |
> | the step in skill between two guests | `gap = skill[i] - skill[i-1]` |
> | all signs cost the same during the step | `cost += open · gap` |
> | choosing one of the waiting tables | a factor of `open` |

![Three waiting tables each pay the gap to the next guest](img/groups.svg)

### The idea in plain words

The imbalance of a team is "maximum minus minimum". You learn the minimum early and the maximum late, and in between you would have to remember it. The trick is to never remember it. A difference of two far points is the sum of the small steps between them. So whenever the sweep moves from one skill to the next, every team that is still open pays that small step at once.

What remains to be stored is how many teams are open and how much has been paid. Which teams they are does not matter: when somebody joins an open team, we multiply by the number of open teams.

### A tiny example by hand

Skills `1 2 4`, limit `x = 2`. The possible splits:

| split | imbalance | allowed |
|---|:---:|:---:|
| 1 / 2 / 4 | 0 | yes |
| 1 2 / 4 | 1 | yes |
| 1 / 2 4 | 2 | yes |
| 1 4 / 2 | 3 | no |
| 1 2 4 | 3 | no |

The answer is 3. Now with the sweep. The state is (open, cost).

| guest | gap | states with their numbers |
|:---:|:---:|---|
| 1 | 0 | (0,0): 1, (1,0): 1 |
| 2 | 1 | (0,0): 1, (1,0): 1, (1,1): 2, (2,1): 1, (0,1): 1 |
| 4 | 2 | (0,0): 1, (0,1): 1, (0,2): 1, and open states |

In the second row, the state (1,0) with one open team pays 1. From there guest 2 can be alone (1,1), can join as a middle member (1,1), can open another team (2,1) or can close the open one (0,1). In the third row, (1,1) would pay `1 · 2` and reach 3, which is over the limit. The closed states add up to 3 ✓.

> [!pause] Why are there two ways into (1,1)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> In one, guest 2 forms a team alone while team 1 stays open. In the other, guest 2 joins team 1 and it still waits for somebody stronger. Both have one open team and the same cost, but they are different splits.
>
> </details>

### The precise version

Sort the skills. `ways[open][cost]` counts the partial splits of the people so far. For the next person with the gap `g`:

1. The new cost is `c = cost + open · g`. If `c > x`, drop the state.
2. The person can do one of four things:
   - be a team of one: `open` stays, factor 1;
   - be the first member of a team that waits: `open + 1`, factor 1;
   - be a middle member of an open team: `open` stays, factor `open`;
   - be the last member of an open team: `open - 1`, factor `open`.

At the end only `open = 0` counts.

{{code: DP-10/groups.main.cpp region=open}}

### Why it works

**Each split has exactly one story.** Given a split, sort each team. The weakest member opens it, the strongest closes it, the others are middle members, and a team of one opens and closes at the same moment. So each person's action is fixed by the split. In the other direction, a sequence of actions with the chosen teams fixes the split. The factor `open` counts the possible choices, since the open teams are different from each other: they contain different people.

**The cost is right.** A team with the minimum `m` and the maximum `M` is open exactly while the sweep goes from `m` to `M`. It pays all the gaps in this stretch, and they add up to `M - m`.

**Equal skills do no harm.** Between two equal values the gap is 0. The order among equals is fixed by the sorting, and the argument above uses only positions.

**In one breath.** Pay the difference step by step, and remember only how many are paying.

### What it costs

There are `n` people, up to `n` open teams and `x + 1` costs, with four transitions each: `O(n² · x)`. For `n = 100` and `x = 5000` that is 50 million states, well below a second. Two layers are enough, so the memory is `O(n · x)`.

One improvement is almost free. A person who opens a team needs somebody to close it later. So `open` never has to exceed the number of people still to come. This halves the work.

### Example problem E1: only pairs

> **Problem.** `2m` players are split into pairs. In how many ways can this be done so that the sum of the differences is at most `x`?
>
> Example: `1 2 4 7` with `x = 5`. The pairings are 1-2 and 4-7 with `1 + 3 = 4`, 1-4 and 2-7 with 8, 1-7 and 2-4 with 8. The answer is 1.

**From first reading to a plan.** Each player is either the weaker one of a pair and opens it, or the stronger one and closes it. Middle members and teams of one do not exist. Two of the four transitions disappear.

{{code: DP-10/groups.main.cpp region=pairs}}

The state `open` now has a fixed parity: after `i` players it is odd exactly if `i` is odd. If the number of players is odd, the result is 0 by itself.

### A second example: teams with a size limit

Suppose each team must have at least two members. Then "team of one" is forbidden, and the other three transitions stay. Suppose instead that every team must have exactly three members. Then an open team has one or two members, and these are different: a team with one member can take a middle member, a team with two can only be closed. So the state needs two numbers, the open teams of each kind. The cost line uses their sum.

The rule for the state is always the same. Open teams that behave alike are counted together. As soon as they behave differently, count them separately.

### Costs that are not sums of gaps

What if a team's cost is only its maximum? Then nothing is paid while it is open, and the last member pays `skill[i]`. If the cost is "maximum minus minimum" and `x` is large, you can also let the opener pay `-skill[i]` and the closer `+skill[i]`. The totals are the same at the end, but in between the cost becomes negative and may reach large values. The gap version keeps the partial costs between 0 and `x`, and that is the reason why it is fast. **Whenever a limit applies to a sum of differences, pay by gaps.**

A related trick helps with absolute values. In "sum of `|a_i - a_j|` over neighbours in an order", insert the numbers from small to large. Each number is added with a plus sign once for every smaller neighbour and with a minus sign for every larger one. That is the connected component DP of [[DP-10.04]], where blocks have two ends. Here a team has only one end that matters.

> [!pause] Would the gap version work for neighbours in an order?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes. Every open end of a block will later touch a larger number, so it pays each gap. With `b` blocks and `e` fixed outer ends there are `2b - e` paying ends.
>
> </details>

### Where the picture breaks

> [!picture] Where the tables mislead
>
> | The picture suggests | What is true |
> |---|---|
> | you know which table is which | you know only the number; if tables have names or limits, the state must say so |
> | guests arrive in the given order | they must be sorted; for a cost by position in the original order, this DP does not apply |
> | teams are numbered | the DP counts unlabelled teams; for numbered teams multiply by the factorial of their number, which must then be in the state |

### Mistakes and misconceptions

> [!watch] Paying the gap after the action
> The gap lies **before** the new person. The teams that were open until now pay it. A team that this person opens pays nothing for it, but a team that this person closes does pay.

> [!watch] Forgetting the factor `open`
> For four guests without a limit there are 15 ways to split them into teams. Without the factor you get 14. With two open teams, a new guest can join either of them, and these are different splits. For three guests both versions give 5, so small samples pass. Multiply when a guest joins and when a guest closes a team.

> [!watch] Counting teams of one twice
> If a person may open a team and close it at the same moment **and** there is a separate transition for a team of one, each is counted twice. Choose one of the two.

> [!watch] Not sorting the skills
> For the skills 4, 1, 2 the first gap is `1 − 4 = −3`. The cost index becomes negative and leaves the table. The idea "each open team pays the step" also needs the sweep to go upwards only. Sort first.

> [!watch] Adding up all states at the end
> States with `open > 0` contain teams that still wait. Only `open = 0` is a finished split.

> [!watch] An `int` overflow in `open · gap`
> With gaps up to `10^9` and 100 open teams, the product is `10^11`. Compute it in `long long` and compare with `x` before you use it as an index.

> [!watch] Storing all layers
> 100 guests, up to 100 open teams and 5,000 cost values make 50 million entries, 400 MB with 8 bytes each. Each layer needs only the one before. Keep two and swap them, which leaves 8 MB.

### Check yourself

**1. Compute by hand.** Skills `3 3 3 3`, limit 0. How many splits are there?

<details class="answer">
<summary>Answer</summary>

Every split has the cost 0. Four different people can be split in 15 ways, the Bell number for 4 ([[CMB-05.07]]).

</details>

**2. Predict.** The limit `x` is larger than `n · (max - min)`. What does the program count?

<details class="answer">
<summary>Answer</summary>

All splits, so the Bell number of `n`. This is a good test for small `n`: 1, 2, 5, 15, 52.

</details>

**3. True or false.** The DP needs to know the minimum of each open team.

<details class="answer">
<summary>Answer</summary>

False. The team has already paid everything from its minimum up to the current skill.

</details>

**4. Find the bug.** The program returns 0 for one person with limit 0.

<details class="answer">
<summary>Answer</summary>

The transition "team of one" is missing. A single person can then only open a team, which never closes.

</details>

**5. Explain it back.** Why may you multiply by `open` although the DP does not know the teams?

<details class="answer">
<summary>Answer</summary>

For every partial split counted in the state there are exactly `open` different open teams, whatever they look like. Each choice leads to a different split.

</details>

**6. What changes if.** you want the smallest total imbalance with exactly `k` teams?

<details class="answer">
<summary>Answer</summary>

Replace counting by minimum, and add the number of teams to the state. The factor `open` disappears. For this version greedy is possible as well: sorted neighbours form the teams, and you cut at the `k - 1` largest gaps.

</details>

**7. Estimate.** `n = 200`, `x = 1000`. How many steps are needed?

<details class="answer">
<summary>Answer</summary>

`200 · 200 · 1000 = 4 · 10^7` states with four transitions. With the limit "open at most the people still to come", it is about half. That runs well below a second.

</details>

### Change one thing

Every team pays an additional fee of 3 for its room. Predict which transitions change.

Those that create a team: "team of one" and "first member". They add 3 to the cost. Middle and last members stay as they are.

### Quick recap

- Sort the values and sweep. A team is open from its smallest to its largest member.
- Pay the gap for every open team, so that no minimum has to be remembered.
- Four actions: alone, open, middle (times `open`), close (times `open`).
- Only the number of open teams is stored; teams that behave differently are counted separately.
- Test with a huge limit: the result must be the Bell numbers.
