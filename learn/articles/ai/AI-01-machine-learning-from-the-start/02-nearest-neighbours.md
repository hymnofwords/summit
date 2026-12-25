---
id: AI-01.02
title: "k nearest neighbours"
level: L1
hard: false
prereqs: [AI-01.01]
cues: ["k nearest neighbours", "KNN algorithm", "euclidean distance", "classification by similarity", "majority vote", "feature scaling", "normalisation min max", "lazy learner", "how to measure similarity", "choose the closest examples", "distance between two points in n dimensions", "KNN in python"]
---

> [!story] The new neighbour's question
> You have moved to a street and want to know whether the corner bakery is any good. You do not survey the city. You ask the three people whose tastes are most like yours: the woman who also dislikes sweet bread, the man who buys the same sourdough and your cousin. Two say yes and one says no. You go. You have just classified the bakery by consulting your nearest neighbours.

This is one of the simplest learning methods there is, and it is a serious one. To label something new, find the examples most like it and take their answer. There is no equation to fit and almost nothing to train.

It is worth learning first because every idea in it, features, distance, scale, settings and testing, returns in far larger methods.

### The picture: points on a map

> [!picture] Similar things are close together
> Turn each example into a point, and "similar" becomes "near".
>
> | Asking the neighbours | The algorithm |
> |---|---|
> | each person and their tastes | a labelled point in space |
> | how alike two people are | the **distance** between their points |
> | asking three people | **k** = 3 |
> | going with the majority | **voting** |
> | asking someone about bread and someone about films | features that must be **scaled** and relevant |
>
> **Where the picture breaks.** On a street map both directions are metres. In data one direction might be grams and another a score out of ten, and then "near" depends on the units.

![A scatter of weight against redness with apples and oranges; dashed lines join the unknown fruit to its three nearest, two apples and one orange.](img/neighbours.svg)

### The algorithm

To predict the label of a new point:

1. Compute its distance to every stored example.
2. Take the `k` examples with the smallest distances.
3. Return the label that occurs most often among them.

That is all. The "training" is remembering the examples.

```pseudo
predict(new, examples, k):
    for each example: d = distance(new, example.features)
    nearest = the k examples with smallest d
    return the most common label in nearest
```

### Measuring distance

For two features, the straight line distance comes from Pythagoras:

$$d = \sqrt{(x_1 - y_1)^2 + (x_2 - y_2)^2}$$

With more features, add more squared differences under the same root. This is **Euclidean distance**. Another choice adds the absolute differences without squaring, called **Manhattan distance**, like walking along city blocks.

To find which is nearest you can skip the square root, since it does not change the order.

#### Example: sorting fruit

A stall records weight and a redness score from 0 to 10.

| fruit | weight (g) | redness | label |
|---|--:|--:|---|
| A1 | 150 | 8 | apple |
| A2 | 170 | 9 | apple |
| A3 | 140 | 7 | apple |
| O1 | 200 | 4 | orange |
| O2 | 190 | 3 | orange |
| O3 | 160 | 4 | orange |

A new fruit weighs 165 g with redness 7. Its distances are:

| fruit | calculation | distance |
|---|---|--:|
| A2 | √(5² + 2²) | 5.39 |
| O3 | √(5² + 3²) | 5.83 |
| A1 | √(15² + 1²) | 15.03 |
| A3 | √(25² + 0²) | 25.00 |
| O2 | √(25² + 4²) | 25.32 |
| O1 | √(35² + 3²) | 35.13 |

With `k = 3` the neighbours are A2, O3 and A1: two apples and one orange. The prediction is **apple**.

### The units problem

Look at the table again. The weight differences are 5 to 35 and the redness differences 0 to 4. Weight decides almost everything, for no better reason than that grams are small units. Had the weight been in kilograms, redness would decide instead.

The repair is to **scale** each feature to a common range before measuring. One simple way, called min-max scaling, maps the smallest value to 0 and the largest to 1:

$$x' = \frac{x - min}{max - min}$$

Another subtracts the mean and divides by the standard deviation, so that each feature measures "how unusual is this value".

> [!why] Why scaling is not optional here
> Distance adds the features together. Adding grams to redness points has no meaning, so the units silently set how much each feature counts. Scaling makes that choice deliberate: by default every feature has similar weight, and you can raise one on purpose if you know it matters more.

#### Example: the answer changes

A second fruit weighs 185 g with redness 7.

| method | three nearest | prediction |
|---|---|---|
| raw numbers | O2 (orange), A2 (apple), O1 (orange) | orange |
| scaled to 0 to 1 | A2 (apple), O1 (orange), A1 (apple) | apple |

The same fruit, the same examples and the same `k` give different answers. Raw numbers judged it by weight alone. Scaled, its red colour counts too.

Neither answer is proven correct by this. Which scaling is right is something to **test**, the subject of the next lesson. What is certain is that leaving the units to chance is not a decision.

Use the minimum and maximum of the **training** examples, and apply the same two numbers to every new point.

### The scaled calculation in full

It is worth doing once by hand. The lightest fruit weighs 140 g and the heaviest 200 g, so scaled weight is (w − 140) / 60. Redness runs from 3 to 9, so scaled redness is (r − 3) / 6.

| fruit | scaled weight | scaled redness | distance to the new fruit |
|---|--:|--:|--:|
| A1 | 0.17 | 0.83 | 0.30 |
| A2 | 0.50 | 1.00 | 0.34 |
| A3 | 0.00 | 0.67 | 0.42 |
| O3 | 0.33 | 0.17 | 0.51 |
| O1 | 1.00 | 0.17 | 0.77 |
| O2 | 0.83 | 0.00 | 0.79 |
| new | 0.42 | 0.67 | |

The three nearest are now A1, A2 and A3: a unanimous **apple**, where the raw numbers gave two votes to one. An orange that was second closest has dropped to fourth, because its low redness now counts.

The share of votes is a rough measure of confidence. Three out of three is a firmer answer than two out of three, though with so few examples neither deserves much trust.

### Where the boundary lies

Imagine asking the model about every possible point on the chart and colouring each by the answer. The chart divides into an apple region and an orange region. With `k = 1` the border is jagged and wraps tightly round individual examples, and a single strange fruit creates its own little island. With a larger `k` the border becomes smoother and the islands disappear.

No line or curve is ever written down. The boundary exists only as a consequence of where the examples lie, so adding one example can move it, and nothing needs retraining.

### Beyond fruit

The same method works wherever a sensible distance can be defined. A small black and white picture of a handwritten digit, 28 pixels on each side, is a list of 784 numbers. Two pictures of a 7 have similar numbers in similar places. Comparing a new picture with many labelled ones and voting recognises digits surprisingly well, considering that the program knows nothing about what a 7 is.

It also shows the weakness. Shift a digit a few pixels sideways and every number changes, so the distance grows although a person sees the same digit. The method is only as good as the meaning of its distance, which is why choosing features, or learning a better representation, matters more than the voting.

#### Example: picking features

To suggest films, "age of the viewer" and "length of their name" are both easy to record. The first might relate to taste a little. The second relates to nothing, yet it enters the distance with the same weight as anything else. Ask of each feature why two people who are close on it should like the same things. If there is no answer, leave it out.

### The code

```python
import math
from collections import Counter

def knn(train, query, k):
    nearest = sorted(train, key=lambda row: math.dist(row[0], query))[:k]
    votes = Counter(label for _, label in nearest)
    return votes.most_common(1)[0][0]

train = [((150, 8), "apple"), ((170, 9), "apple"), ((140, 7), "apple"),
         ((200, 4), "orange"), ((190, 3), "orange"), ((160, 4), "orange")]

print(knn(train, (165, 7), 3))   # apple
print(knn(train, (185, 7), 3))   # orange, using raw units
```

`math.dist` gives the Euclidean distance. Sorting everything costs `n log n`; keeping only the best `k` in a small heap costs `n log k`.

### Choosing k

With `k = 1` the single closest example decides. One wrongly labelled or odd example then controls its whole surroundings.

With a large `k` the vote is steadier but includes far away examples. At the extreme, `k` equal to the number of examples returns the most common label for everything, ignoring the features.

The best value lies between, and is found by testing. An odd number avoids ties in a two-label problem.

Votes can also be **weighted** so that closer neighbours count for more, for instance by one over the distance.

#### Example: k changes the answer

Take five neighbours of a point in order of distance: orange, apple, apple, orange, orange.

| k | votes | prediction |
|--:|---|---|
| 1 | 1 orange | orange |
| 3 | 2 apple, 1 orange | apple |
| 5 | 3 orange, 2 apple | orange |

Three settings, three flips. A prediction that swings like this is a sign that the point is near the boundary between the classes, and the model should be treated as unsure.

### What kind of learner this is

KNN is called a **lazy** learner: it does no work until asked. Training is instant. Each prediction is slow, since it compares with every example. For a thousand examples this is nothing. For a hundred million it is too slow, and special structures or approximate searches are used.

It needs no assumption about the shape of the boundary between classes, so it can follow very irregular ones. It can also show its reasons: "these three similar cases were apples", which people find easy to check.

Features that are not numbers need care. Colours coded 1 for red, 2 for green and 3 for blue would make blue "further" from red than green is, which is nonsense. A common fix is one column of 0 or 1 for each colour.

### Ties, duplicates and missing values

Small details decide real results. Two examples may be exactly the same distance away, so say which is preferred, or your program's answer depends on the order of the data. Duplicate examples count twice in a vote, which may or may not be what you want. A missing feature cannot take part in a distance at all. Common choices are to fill it with a typical value from the training set or to drop the example, and either one should be decided once and applied the same way to new cases.

#### Example: a tie

With `k = 4` the neighbours are two apples and two oranges. One rule reduces `k` by one until the tie breaks. Another gives the decision to the single closest. A third weighs each vote by closeness. All are reasonable, and the point is to choose one deliberately.

### How the pieces grow up

Every part of this small method has a larger relative. Scaling becomes preparing data. The choice of `k` becomes the settings of any model, chosen by testing. The distance becomes a learnt notion of similarity. When you meet a system that searches documents by meaning, it is very often turning each document into a list of numbers and returning its nearest neighbours.

### Common mistakes

> [!watch] Forgetting to scale
> The feature with the biggest numbers silently decides every answer.

> [!watch] Scaling new data with its own range
> Use the training minimum and maximum, or old and new points are measured with different rulers.

> [!watch] Including irrelevant features
> Each one adds to the distance. A few useless columns can drown the useful ones.

> [!watch] Using an even k with two classes
> Ties then have to be broken by some arbitrary rule.

> [!watch] Numbering categories as if they were quantities
> The distance will treat the numbering as real closeness.

### Check yourself

<details class="answer">
<summary>Compute the distance between (1, 2) and (4, 6).</summary>

√(3² + 4²) = 5.
</details>

<details class="answer">
<summary>What happens when k equals the number of examples?</summary>

Every prediction is the most common label, whatever the features.
</details>

<details class="answer">
<summary>Why did the 185 g fruit change label after scaling?</summary>

Redness now counted as much as weight, so the red apples came closer than weight alone had suggested.
</details>

<details class="answer">
<summary>Is training KNN expensive or cheap? And prediction?</summary>

Training is cheap; it stores the data. Prediction is the expensive part.
</details>

<details class="answer">
<summary>Why is an odd k preferred for two classes?</summary>

The vote cannot be tied.
</details>

<details class="answer">
<summary>How should "colour: red, green or blue" be turned into features?</summary>

As three columns, each 0 or 1, so no colour is artificially closer to another.
</details>

### Change one thing

Record weight in kilograms instead of grams, without scaling, and classify the first new fruit again. Predict which neighbours win. The weight differences shrink to thousandths and redness decides: A3 has identical redness and becomes the closest of all, although it is 25 g lighter.

Nothing about the fruit changed. Writing the same weight in another unit reordered the neighbours. That is the clearest argument there is for scaling. Whenever a result depends on the unit of measurement, something has been left to chance.
