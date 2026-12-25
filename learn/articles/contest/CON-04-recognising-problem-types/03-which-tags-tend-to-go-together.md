---
id: CON-04.03
title: "Which tags tend to go together"
level: L2
hard: false
prereqs: [CON-04.02]
cues: ["which tags go together", "problem tags", "codeforces tags", "hide the tags", "dfs and trees", "math and number theory", "greedy and sortings", "combinatorics and dp", "implementation tag", "beginner problems tags", "Div. 4 problem types", "tag statistics", "what is a tag", "tags after solving", "lift of two tags", "tag notebook"]
---

> [!story] The tag that surprised Tomas
> Tomas solves a problem on a Saturday. It took him 50 minutes and a lot of paper. He is proud, so he turns on the tags: *dfs and similar*, *trees*, *dp*.
>
> He had solved it with a search on a tree, and he sees why the first two tags are there. But *dp*? He reads his own solution again. In the middle of the search, he had kept a number for each node and used the numbers of its children. That **is** dynamic programming on a tree, and he did not know it had a name.
>
> He writes in his log: "tree + search + a number per node = dp on a tree". Three weeks later a new statement says: *a rooted tree, each edge has a cost, find the cheapest way down from the root to any leaf*. He sees "tree", thinks of the log line, and starts with a number per node. He solves it in 25 minutes.
>
> Tags had told him nothing before he solved the problem. After he solved it, they told him which ideas keep each other company.

Tags are the one hint on a judge site that you can study with numbers. This section uses a count over the problem catalogue of Learn, to show which tags travel together, which are everywhere, and which belong to beginner rounds. Use them to build a map, not a crutch.

### The picture: ingredients that go together

> [!picture] A kitchen with a recipe book
> A cook who has made a hundred dishes knows that tomato goes with basil, that rice goes with beans, and that cream does not go with lemon in a hot pan. Nobody told the cook a rule. Over many dishes, certain ingredients appeared together much more often than chance would give. When the cook sees tomatoes and a handful of basil on the table, the cook expects a pasta sauce. Salt and oil are in nearly every dish, so seeing them tells nothing.
>
> | In the kitchen | With tags |
> |---|---|
> | a dish | a problem |
> | the ingredients | the tags |
> | tomato and basil together | *dfs and similar* with *trees* |
> | salt and oil in every dish | *greedy*, *math* and *implementation*: so common they say little |
> | a cook's sense of what goes with what | your map of tag pairs |
> | tasting the dish after cooking | reading the tags after you solved the problem |

![Horizontal bars for six tag pairs. Depth-first search with trees is 5.3 times more frequent than chance, depth-first search with graphs 4.8, graphs with trees 2.9, maths with number theory 2.4, combinatorics with dynamic programming 2.3 and greedy with sortings 1.8. A dashed line marks 1.0, which means no link.](img/pairings.svg)

### The idea in plain words

A **tag** is a short label that the authors of a problem attach to it: *greedy*, *dp*, *graphs*, *implementation*. On Codeforces, you can hide the tags of problems you have not solved. The ladder asks you to do so on day 2 ([[CON-01.06]]), and for a good reason: a tag tells you the method, which is the part of the problem you are supposed to find. Look at the tags **after** you have solved or given up, not before.

Tags have limits. They are written by people. They list the ideas that *may* be used, not the one idea that must be used. A problem has on average **2.9 tags**. A problem with six tags is not six times as hard; it only has many ways in.

What you can do with tags is learn *which pairs belong together*. That is a map, and it comes from counting. The Learn catalogue holds **11,417 Codeforces problems with tags**, using **38 different tags**. The numbers below come from a Python program that counts them, and they are the numbers for this catalogue on the day of writing. They will move a little as the catalogue grows, but the shape will not change.

### Which tags are everywhere

First, how common is each tag? Out of the 11,417 problems:

| Tag | Problems | Share |
|---|---|---|
| greedy | 3,640 | 31.9% |
| math | 3,572 | 31.3% |
| implementation | 3,092 | 27.1% |
| dp | 2,580 | 22.6% |
| constructive algorithms | 2,166 | 19.0% |
| data structures | 2,088 | 18.3% |
| brute force | 2,037 | 17.8% |
| binary search | 1,325 | 11.6% |
| sortings | 1,276 | 11.2% |
| graphs | 1,252 | 11.0% |
| dfs and similar | 1,104 | 9.7% |
| trees | 1,001 | 8.8% |
| number theory | 925 | 8.1% |
| combinatorics | 858 | 7.5% |

About a third of problems are tagged *greedy*, and another third *math*. A tag you can find on a third of all problems is a tag you will meet often, and a tag whose presence tells you little. That is the salt and oil of the kitchen.

The number of tags per problem is also worth a look. 1,894 problems (17%) have a single tag. 3,247 have two, 2,879 have three, and the tail runs out to eleven. A single tag is a sign of a focused problem; many tags are often a sign of many valid approaches.

### Which tags go together: lift

To find out which pairs go together, counting alone is not enough. *greedy + math* appears together 1,070 times, more than any other pair, but that is because both tags are very common. If you picked two tags at random, you would expect them to meet often.

The right question is: **how many times more often do they appear together than chance would give?** This number is called the **lift**.

*lift = (problems with both) ÷ (problems you would expect to have both if the tags were unrelated)*

The number you would expect is (problems with tag A) × (problems with tag B) ÷ (all problems).

A lift of 1.0 means the tags are unrelated. Above 1, they keep company. Below 1, they avoid each other.

The pairs with the strongest link (at least 300 problems each, to avoid noise from tiny counts):

| Pair | Problems with both | Lift |
|---|---|---|
| dfs and similar + trees | 514 | 5.3 |
| dfs and similar + graphs | 583 | 4.8 |
| graphs + trees | 317 | 2.9 |
| math + number theory | 695 | 2.4 |
| combinatorics + dp | 445 | 2.3 |
| binary search + data structures | 500 | 2.1 |
| combinatorics + math | 546 | 2.0 |
| data structures + trees | 364 | 2.0 |
| greedy + sortings | 711 | 1.75 |

And the pairs that are **common but not linked**:

| Pair | Problems with both | Lift |
|---|---|---|
| greedy + math | 1,070 | 0.94 |
| greedy + implementation | 887 | 0.90 |
| implementation + math | 764 | 0.79 |
| dp + greedy | 780 | 0.95 |

Read the percentages with their denominators. Among the 925 number-theory problems, 695 also carry the *math* tag, about 75%. That leaves 230 without it. Among 1,276 sorting problems, 56% carry *greedy*. These figures tell you how often a second tag appears given the first. Reversing the question changes the denominator.

The second table is the opposite lesson. *greedy + math* is the biggest pair by count, but its lift is below 1. Those tags are so common that they are often together by accident. A common tag is no evidence.

### The beginner band

Now look only at problems of rating up to 1,100, the range of Div. 4 rounds and the first problems of an ABC. The catalogue has **2,332** of them with tags. The picture changes a lot.

| Tag | Beginner share | Share of all problems |
|---|---|---|
| implementation | 44.3% | 27.1% |
| math | 39.3% | 31.3% |
| greedy | 38.3% | 31.9% |
| brute force | 19.1% | 17.8% |
| constructive algorithms | 18.7% | 19.0% |
| sortings | 12.6% | 11.2% |
| strings | 10.8% | 7.3% |
| dp | 4.3% | 22.6% |
| data structures | 3.0% | 18.3% |

Two things stand out. First, *implementation*, *math*, *greedy*, *strings* and *brute force* rise: this is the toolkit of the early phases of the ladder. Second, *dp* drops from 22.6% to 4.3%, and *data structures* from 18.3% to 3.0%. In the beginner band, those are rare. A beginner round that has a dynamic programming problem is the exception, not the rule.

Of these beginner problems, 642 (27.5%) have only one tag, and 739 (31.7%) have three or more. The pairs in this band are *greedy + math* (333), *greedy + implementation* (236), *implementation + math* (233) and *brute force + implementation* (207). The first three had a lift below 1 over the whole catalogue. At this level they are the main ingredients and meet because there is little else.

For a direct look at the rounds in your plan, take the first four problems (A to D) of the 28 Div. 4 rounds in the catalogue. That is 111 problems with tags. *implementation* appears in 75 of them (68%), *greedy* in 36 (32%), *math* in 30 (27%), *brute force* in 24 (22%), *strings* in 23 (21%), *sortings* in 19 (17%), *constructive algorithms* in 11 (10%) and *data structures* in 7 (6%). If you can read a statement and simulate it carefully, you have two thirds of the first four problems of a Div. 4 round in hand.

### How to use the pairs

The pairs are not a rule. They are a **prior**: what you should expect before you look at the details. Use them in three ways.

1. **After solving, as a notebook.** Write the tags in your log next to the problem. Add one line: *which signal in the statement matches each tag?* After twenty problems you have your own pair table.
2. **As a fast guess about a missing partner.** If a statement is about a tree and a search, think about adding a number per node: the pair *trees + dp*. If it is about counting, think about *combinatorics + dp*.
3. **As a way to choose what to read.** If your log shows *dfs and similar + trees* in four rows, one article covers both ([[CON-04.01]] lists them).

### Example 1: computing a lift by hand

Take the pair *dfs and similar* and *trees*. In the catalogue, 1,104 problems have the first tag and 1,001 the second. Out of 11,417 problems, how many would you expect to have both if the tags were unrelated?

1,104 × 1,001 ÷ 11,417 = 1,105,104 ÷ 11,417 ≈ **96.8**.

The catalogue has **514** problems with both. The lift is 514 ÷ 96.8 ≈ **5.3**. The tags are tied: they appear together more than five times as often as chance. The pair *greedy* and *math* gives 3,640 × 3,572 ÷ 11,417 ≈ 1,139 expected, and 1,070 actual: lift 0.94.

You will not do this arithmetic every day. The point is to see why a big pair is not the same as a strong one, and to know that your instinct for "these always go together" is a lift, whether you give it a number or not.

### Example 2: reading a tag list after you solve

A learner solves a problem and then sees its tags: *binary search*, *data structures*, *greedy*. She writes three lines.

- *binary search*: "the answer is a number x and I could test any x quickly: 'can we do it with x?'"
- *data structures*: "the test needed the count of numbers below x, and I kept a sorted list"
- *greedy*: "inside the test, I took the smallest number first"

*binary search + data structures* is one of the pairs with lift 2.1. Her three lines are her own recipe for the pair. A month later she meets a statement that asks for "the smallest x such that something holds", and the first two lines of her log come to mind.

### Example 3: a made-up tag notebook after ten problems

| Problem | Tags | Signal in the statement |
|---|---|---|
| 1 | implementation | "follow these steps" |
| 2 | math, greedy | "smallest total", a formula in the first example |
| 3 | sortings, greedy | "pairs", "closest" |
| 4 | graphs, dfs and similar | "towns and roads", "connected" |
| 5 | dp | "number of ways", small repeated question |

Five problems, and a pattern already shows: sortings with greedy, graphs with dfs. After 50 problems, the notebook is a map of your own.

> [!why] Why tags help after the fact, not before
> A tag before solving gives away the family, which is the thing you are learning to find. After solving, a tag is feedback: it tells you whether your idea matches what the authors saw, and it connects your problem to its neighbours. Reading tags afterwards turns each solved problem into a labelled example. The labelled examples are what build the instinct the first section called recognition.

### What it costs

| Habit | Cost |
|---|---|
| reading the tags after each problem | 20 seconds |
| writing the signal for each tag | 1 minute |
| a weekly look at your notebook | 10 minutes |

### Where the picture breaks

- **A cook's tastes agree across cooks.** Tags are written by different people with different habits. The same idea can be tagged *greedy* in one problem and *sortings* in another.
- **Ingredients are in the dish.** A tag may name an idea the problem *allows* and not the one you need. Many problems with *brute force* are also solvable another way.
- **A dish needs a recipe.** Tags give no steps. They say what, not how.
- **A cook's habit is a rule.** A lift is a statistic over thousands of problems. It says what is usual, not what is true in the problem in front of you.

### Common mistakes

> [!watch] Looking at tags before solving
> The tag says "two pointers", and you solve the problem in ten minutes. In the contest nobody shows you the tag, and finding the family is the hard half. You trained only the easy half. Switch the tags off until the problem is solved or you have given it up.

> [!watch] Treating a common pair as a strong pair
> *greedy* and *math* appear together 1,070 times, and you think that one points to the other. But both tags are so frequent that 1,139 joint problems would be expected by chance. The lift is only 0.94. Compare the number with the expected number, as in the example, before you see a link.

> [!watch] Believing a tag is the only way
> The tag says *data structures*, your solution sorts and uses two pointers, and you throw it away. But tags list ideas that **can** solve the problem, and often there are several. Prove your own method and check its cost. If both hold, submit it, whatever the tag says.

> [!watch] Reading too much into a small count
> Suppose two rare tags appear together in 12 problems, and by chance you would expect 3. The lift is 4, higher than for many well-known pairs. But one author who likes this mix can cause that alone. Trust a lift only if a few hundred joint problems stand behind it.

> [!watch] Expecting the beginner band to look like the whole catalogue
> *dp* is 22.6% of all problems and 4.3% of the beginner band. Practise the toolkit of your band first.

> [!watch] Never writing the signal
> Your log says "binary search, DP, binary search". A month later you cannot tell how you could have seen it. The missing part is the reason, for example "smallest X such that it works, and larger X is easier". Write down the **words in the statement** that led to the method. They come again.

> [!watch] Adding the counts of two tags
> 1,104 problems have *dfs and similar* and 1,001 have *trees*. Together these are not 2,105 different problems. 514 carry both tags and were counted twice, so it is `2,105 - 514 = 1,591`. Subtract the common ones whenever you ask how many problems have at least one of two tags.

### Check yourself

1. **Q1:** What does a lift of 1.0 mean for a pair of tags? What does a lift of 5.3 mean?

<details class="answer">
<summary>Show answer</summary>

1.0 means the two tags appear together exactly as often as chance would give: they are unrelated. 5.3 means they appear together about five times as often as chance would give: they are strongly linked.

</details>

2. **Q2:** 3,640 problems have *greedy*, 3,572 have *math*, out of 11,417. How many problems would you expect to have both if the tags were unrelated?

<details class="answer">
<summary>Show answer</summary>

3,640 × 3,572 ÷ 11,417 ≈ 1,139. The real number is 1,070, a little below, so the lift is about 0.94.

</details>

3. **Q3:** Why is *dp* much rarer in the beginner band than in the whole catalogue?

<details class="answer">
<summary>Show answer</summary>

Dynamic programming is usually a later skill. In the catalogue it is 22.6% of all problems and only 4.3% of the problems rated 1,100 or lower. Beginner rounds mostly test implementation, simple maths, greedy choices and brute force.

</details>

4. **Q4:** In the first four problems of the Div. 4 rounds of the catalogue, which tag is the most common, and what share is it?

<details class="answer">
<summary>Show answer</summary>

The most common tag is *implementation*. It appears on 75 of the 111 problems in this group, so its share is `75 / 111 ≈ 67.6%`. Count problems in the denominator. Summing tag frequencies would count a multi-tagged problem more than once.

</details>

5. **Q5:** When is it best to read the tags of a problem?

<details class="answer">
<summary>Show answer</summary>

After you have solved it or given up. Before, the tags hand you the family. After, they are feedback that links the problem to others.

</details>

6. **Q6:** 200 of 10,000 problems have tag X, 500 have tag Y, and 30 have both. What is the lift, and what does it say?

<details class="answer">
<summary>Answer</summary>

By chance you would expect `200 × 500 ÷ 10,000 = 10`. The lift is `30 ÷ 10 = 3`. The two tags appear together three times as often as unrelated ones would.

</details>

### Variants and extensions

- **Make your own pair table.** After 30 problems in your log, count how often each pair of tags appears.
- **Compare a band.** Take problems rated 1,200 to 1,400 and note which tags rise and which fall.
- **Add the signals.** For every tag in your notebook, keep one example sentence from a statement that would make you think of it.
- **Check a pair on a site you use.** Open the tag filter of a judge and count how many problems carry both tags.

### What to practise next

- **Drill 1:** after your next five problems, write the tags and one signal for each.
- **Drill 2:** from your log, list the three pairs you have seen most often.
- **Drill 3:** for each B problem in your A1, A2, B, C table ([[CON-04.01]]), predict the likely tags before you read the editorial, then compare.

### Quick recap

- Tags are labels from problem setters, about 2.9 a problem, and they list ideas that may work.
- Read them after solving, not before.
- Count alone says little: lift (how many times more often than chance) says more.
- Strong pairs: dfs with trees and graphs, maths with number theory, combinatorics with dp, sortings with greedy.
- The beginner band is mostly implementation, maths, greedy and brute force; dp and data structures are rare.
- Pairs are a prior and a notebook, not a rule.
