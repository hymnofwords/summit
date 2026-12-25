---
id: AI-01.04
title: "Predicting numbers, recommending and the limits"
level: L1
hard: false
prereqs: [AI-01.03]
cues: ["KNN regression", "recommendation system", "collaborative filtering", "cosine similarity", "curse of dimensionality", "KNN time complexity", "approximate nearest neighbours", "extrapolation", "similar users", "mean absolute error", "limits of nearest neighbours", "k-d tree"]
---

> [!story] The estate agent's glance
> Ask an experienced estate agent what a flat should rent for and she does not reach for a formula. She recalls three flats like it that went recently: one on the next street, one the same size by the station, one a floor higher. She averages them in her head and names a figure. Ask her about a castle and she shrugs. She has no three castles to compare it with.

Voting on a label is only one thing neighbours can do. They can also supply a **number**, by averaging, and they can suggest what a person might like, by finding people who have liked the same things. This lesson covers both, and then the places where the whole idea of "nearby" stops working.

### The picture: consulting comparable cases

> [!picture] Average the similar, shrug at the unfamiliar
> The same search for neighbours, with a different last step.
>
> | The agent | The method |
> |---|---|
> | recent flats like this one | the **k nearest** examples |
> | averaging their rents | **regression** |
> | "people who took this flat also asked about that one" | **recommendation** |
> | a generous person and a strict one with the same taste | comparing **direction**, not size |
> | no comparable castle | **extrapolation**, which neighbours cannot do |
> | comparing on eighty unrelated details | the **curse of dimensionality** |
>
> **Where the picture breaks.** The agent knows that a leaking roof lowers a rent even if she has seen only one. A neighbour method knows nothing that is not in the columns and the examples.

![Flats plotted by area and rent; a 50 square metre flat takes the average rent of its three nearest, giving 15 thousand.](img/regression.svg)

### Predicting a number

For regression, keep the first two steps of KNN and change the third: return the **average** of the neighbours' values.

| floor area (m²) | 30 | 38 | 45 | 52 | 60 | 75 | 90 |
|:--|--:|--:|--:|--:|--:|--:|--:|
| rent (thousand) | 9 | 11 | 13 | 14 | 18 | 21 | 27 |

#### Example: a 50 m² flat

The three closest by area are 52, 45 and 60 square metres, renting at 14, 13 and 18. The average is 15, so the prediction is 15 000 rupees. With `k = 1` it would be 14 000.

A weighted average, giving nearer flats more say, is often a little better.

To measure how good such predictions are, accuracy makes no sense, since a prediction is almost never exactly right. Common choices are:

- **mean absolute error:** the average size of the misses, in the same units as the label;
- **root mean squared error:** squares the misses first, so that large ones count much more.

"Out by 1 200 rupees on average" is something a person can act on.

The baseline here is to predict the average rent of all flats every time. A model has to do better than that.

### It cannot go beyond what it has seen

Ask for a flat of 200 square metres. The three nearest are 90, 75 and 60, so the answer is 22 000, although the trend plainly suggests far more. An average of known values can never exceed the largest of them.

> [!why] Why neighbours cannot extrapolate
> The prediction is built only from stored labels. A method that fits a line or a curve has an opinion about the region beyond the data, which may be right or badly wrong. Neighbours have none: past the edge they repeat the edge.

A good system notices this. If the nearest example is far away, say that the case is unfamiliar instead of giving a confident figure.

### Recommendations

Readers rate kinds of book from 0 to 5. The columns are mystery, science, romance and history.

| reader | mystery | science | romance | history |
|---|--:|--:|--:|--:|
| you | 5 | 4 | 1 | 2 |
| Dana | 5 | 5 | 1 | 1 |
| Ravi | 3 | 2 | 0 | 1 |
| Mei | 1 | 2 | 5 | 4 |

Find the readers most like you, then suggest books they rated highly that you have not read. This is called **collaborative filtering**: it needs no knowledge of the books, only of who liked what.

#### Example: two ways of being alike

Ravi likes the same things as you in much the same proportions but gives lower marks all round. **Cosine similarity** compares the direction of two lists and ignores their overall size:

$$\cos = \frac{a \cdot b}{|a|\,|b|}$$

The top adds the products of matching entries. The bottom multiplies the lengths of the two lists. The result is 1 for the same direction, and smaller for less alike.

| reader | Euclidean distance from you | cosine similarity |
|---|--:|--:|
| Dana | 1.41 | 0.981 |
| Ravi | 3.16 | 0.985 |
| Mei | 6.33 | 0.565 |

By distance, Dana is closest and Ravi is twice as far. By direction, Ravi is as close as Dana, even slightly closer. Mei is different by both.

Which is right? If a low mark from Ravi means the same as your low mark, use distance. If people use the scale differently, compare direction, or subtract each person's average before comparing.

A new reader has rated nothing, so has no neighbours. This is the **cold start** problem. Services handle it by asking a few questions at the start or by falling back on what is popular.

Recommendations also shape what people see. A system that only offers more of the same narrows taste and feeds itself its own suggestions, so good designs mix in some variety on purpose.

#### Example: predicting your rating

You have not read a certain book. Dana gave it 5, Ravi 4 and Mei 1. Take the two readers most like you by cosine similarity, Ravi at 0.985 and Dana at 0.981, and average their marks, weighted by similarity:

(0.985 × 4 + 0.981 × 5) / (0.985 + 0.981) = 4.5

The system would recommend the book to you. Mei's low mark is ignored because Mei's tastes are far from yours.

The same calculation can be turned round. Instead of finding similar readers, find books that tend to receive similar marks from the same people, and suggest neighbours of the books you liked. This **item-based** form is often steadier, because a book's audience changes more slowly than a person's mood.

### Too many features

Intuition about nearness comes from two or three dimensions. It fails badly in hundreds.

Take 1000 random points and one query, and divide the distance to the nearest point by the distance to the farthest.

![With 2 features the ratio is 0.02, with 10 it is 0.29, with 100 it is 0.71 and with 1000 it is 0.89.](img/dimensions.svg)

In two dimensions the nearest point is about sixty times closer than the farthest. In a thousand, the nearest is nine tenths as far as the farthest. Everything is roughly the same distance away, so "nearest" hardly means anything. This is called the **curse of dimensionality**.

Real data is kinder than random data, because features are usually related, so the points lie near a lower dimensional surface. Still, the remedies matter:

- drop features that do not help, and test that it did not hurt;
- combine related features into fewer;
- learn a better representation first, so that nearby means similar. This is what **embeddings** do in modern systems.

### Judging a recommender

Predicting marks well is not the same as making good suggestions. A reader sees only the top few, so measure how many of those were actually liked. Hide some of each person's ratings, recommend from the rest and see whether the hidden favourites appear. Also count how many different books ever get recommended. A system that offers the same ten to everyone can score well and be of little use.

### Cost

For `n` stored examples with `d` features, one prediction computes `n` distances of `d` terms each.

| examples | features | operations per query, about |
|--:|--:|--:|
| 1 000 | 10 | 10 thousand |
| 1 000 000 | 100 | 100 million |
| 100 000 000 | 1000 | 100 billion |

The last line is far too slow to do for every request.

- A **k-d tree** splits space into regions and skips those that cannot hold a closer point. It works well in few dimensions and degrades towards checking everything in many.
- **Approximate nearest neighbour** search gives up the guarantee of finding the very closest and becomes enormously faster. One family of methods, **locality-sensitive hashing**, places similar items in the same bucket. Search engines and vector databases rely on such methods.

### When to choose this method

| good fit | poor fit |
|---|---|
| a modest amount of data | millions of examples with tight time limits |
| few, meaningful features | hundreds of raw features |
| irregular boundaries between classes | a need to predict beyond the data |
| reasons should be shown as similar cases | data cannot be stored, for size or privacy |

It is an excellent first method. It is quick to build, easy to explain and a strong baseline that fancier methods must beat.

### Data that must be kept

A nearest neighbour model is its training data. Shipping the model means shipping the examples, with their sizes and their secrets. For medical or personal records that may be unacceptable, and removing one person's data is at least simple: delete their rows. Other methods compress the data into numbers, which are smaller to ship and harder to clean.

### Finding odd ones out

Distance can also tell you that something is unusual. If a new card payment is far from every earlier payment by the same customer, in amount, place and time, it deserves a second look. No labels of fraud are needed, only a record of what is normal. This is **anomaly detection**. It raises false alarms whenever someone does something new and innocent, such as travelling, so it is usually a prompt for a check and not a verdict.

#### Example: a threshold from the data

For each past payment, measure the distance to its fifth nearest neighbour. Most values are small. Suppose 99 in 100 are below 3. A new payment whose fifth neighbour is 11 away is far outside anything seen, and is worth a message to the customer.

### Speeding up the simple version

Before reaching for a special structure, the plain loop can be improved. Compare squared distances and skip the square root. Stop adding terms as soon as the running sum exceeds the worst of the current best `k`. Keep those `k` in a small heap. Compute many distances at once with a numerical library, which uses the processor far better than a loop in Python. These steps often give a large gain with no loss of exactness, and they are enough for surprisingly large collections.

#### Example: early stopping

Suppose the third best squared distance so far is 40. A new example has squared differences of 25 and 36 in its first two features. The sum is already 61, so it cannot enter the best three, and the other features need not be examined.

### Common mistakes

> [!watch] Expecting predictions beyond the data
> The average of neighbours never leaves the range of the stored values.

> [!watch] Using distance when people use a rating scale differently
> A strict rater looks unlike a generous one with the same taste. Compare direction or centre the ratings.

> [!watch] Treating missing ratings as zero
> Zero means strong dislike. An unread book is unknown.

> [!watch] Adding every column you have
> In high dimensions distances crowd together and the useful signal is lost.

> [!watch] Forgetting the cost of prediction
> A model that is instant on a laptop test may be far too slow with real data.

### Check yourself

<details class="answer">
<summary>With k = 3, what rent is predicted for a 40 m² flat in the table?</summary>

The nearest are 38, 45 and 30 m², renting at 11, 13 and 9, so 11 000.
</details>

<details class="answer">
<summary>Why can KNN regression never predict a rent above 27 here?</summary>

It averages stored rents, and 27 is the largest.
</details>

<details class="answer">
<summary>What does cosine similarity ignore?</summary>

The overall size of the two lists; it compares their direction.
</details>

<details class="answer">
<summary>What is the cold start problem?</summary>

A new user or item has no ratings, so it has no neighbours to compare with.
</details>

<details class="answer">
<summary>What happens to distances as the number of features grows very large?</summary>

The nearest and farthest become similar, so nearness carries less information.
</details>

<details class="answer">
<summary>How many distance terms does one query need with 10 000 examples of 20 features?</summary>

200 000.
</details>

### Change one thing

In the readers table, raise every one of Ravi's ratings by half: 4.5, 3, 0 and 1.5. Predict both measures. The cosine similarity is unchanged, since the direction is the same. The distance from you changes: it falls from 3.16 to 1.58, because the larger numbers sit much closer to yours.

One measure asks "do you like the same things in the same proportions?" and the other "do you give the same marks?". Decide which question you mean before writing any code.
