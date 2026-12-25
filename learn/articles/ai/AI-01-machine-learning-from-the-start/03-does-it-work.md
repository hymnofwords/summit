---
id: AI-01.03
title: "Does it work? Testing a model honestly"
level: L1
hard: false
prereqs: [AI-01.02]
cues: ["training set and test set", "validation set", "cross validation", "overfitting", "underfitting", "accuracy", "precision and recall", "confusion matrix", "false positive false negative", "data leakage", "baseline model", "choosing k", "imbalanced classes", "generalisation"]
---

> [!story] The student with the answer sheet
> A student practises with last year's paper until he can recite every answer. He scores full marks on that paper and boasts of it. In the real examination the questions are new, and he fails. He did not learn the subject. He learnt the paper. A teacher who wants to know what he understands has to ask something he has not seen.

A model can do the same. It can fit its training examples perfectly and be useless on anything else. The only score worth having is on examples the model did **not** learn from, and producing that score honestly is most of the discipline of machine learning.

This lesson shows how to split the data, what overfitting looks like, which numbers to report and the ways an experiment can cheat without anyone meaning it to.

### The picture: the sealed examination

> [!picture] Keep some questions locked away
> Learn on one set, choose settings on a second, judge on a third.
>
> | In school | In machine learning |
> |---|---|
> | the textbook exercises | the **training set** |
> | a practice examination | the **validation set** |
> | the sealed final paper | the **test set** |
> | memorising answers | **overfitting** |
> | not having studied enough | **underfitting** |
> | "passing by always writing C" | a **baseline** to beat |
>
> **Where the picture breaks.** A final examination is written fresh. A test set comes from the same collection as the training data, so it cannot warn you that the world has since changed.

![The labelled examples split into training, validation and test parts.](img/split.svg)

### Three sets

- **Training set:** the model learns from it.
- **Validation set:** used to compare choices, such as the value of `k` or which features to keep.
- **Test set:** used once, at the end, to estimate how well the chosen model will do.

A common split is about 60, 20 and 20 per cent, after shuffling.

Why three? If you pick the `k` that scores best on the test set, that score is no longer honest. You have fitted `k` to those particular examples, and some of its success is luck.

> [!why] Why trying many settings inflates the score
> Each setting's score is partly skill and partly chance. Choose the highest of twenty and you have favoured the lucky ones. Fresh examples do not share the luck, so performance drops. The more things you try against one set, the less that set can tell you.

### Cross-validation

With little data, holding out 40 per cent hurts. **Cross-validation** reuses it. Split the training data into, say, five parts. Train on four and validate on the fifth, five times, changing which part is held out. Average the five scores.

Every example is used for validation exactly once, and the spread of the five scores shows how much the result depends on the particular split. The test set stays sealed.

### Overfitting and underfitting

For nearest neighbours, `k` controls how closely the model follows the data.

| k | training score | new data | what is happening |
|--:|---|---|---|
| 1 | perfect | worse | **overfitting**: follows every odd point |
| moderate | slightly lower | best | follows the pattern, ignores noise |
| very large | low | low | **underfitting**: too blunt to see the pattern |

With `k = 1` each training point is its own nearest neighbour, so the training score is 100 per cent and tells you nothing at all.

The pattern is general. A more flexible model fits the training data better and, past a point, new data worse. The gap between the two scores is the sign to watch.

#### Example: reading two scores

| training accuracy | validation accuracy | diagnosis | what to try |
|--:|--:|---|---|
| 99% | 70% | overfitting | simpler model, larger k, more data, fewer features |
| 68% | 66% | underfitting | better features, more flexible model |
| 88% | 86% | healthy | improve features or stop here |
| 70% | 85% | suspicious | check the split and the data |

The last row is worth a pause. Doing better on unseen data than on training data usually means the validation set is small, unusually easy or contaminated.

### Which number to report

**Accuracy** is the share of predictions that were right. It is easy to explain and easy to be fooled by.

Suppose 20 people in 1000 have a condition. A screening model produces this result.

![A confusion matrix: 8 cases found, 12 missed, 5 false alarms and 975 correctly cleared.](img/confusion.svg)

The accuracy is (8 + 975) / 1000 = 98.3 per cent. A "model" that says *no* to everyone scores 98 per cent. Nearly all of that impressive number comes from the condition being rare.

The table above is a **confusion matrix**. It separates the two kinds of error.

| term | meaning here |
|---|---|
| true positive | ill, and flagged: 8 |
| false negative | ill, but missed: 12 |
| false positive | healthy, but flagged: 5 |
| true negative | healthy, and cleared: 975 |

Two numbers summarise what matters.

- **Precision:** of those flagged, how many are really ill? 8 / 13, about 62 per cent.
- **Recall:** of those ill, how many were flagged? 8 / 20, or 40 per cent.

The model misses six of every ten real cases. That is the headline, and accuracy hid it.

Which error is worse depends on the use. A screening test that leads to a harmless second check should favour recall. A filter that deletes email should favour precision, since losing a real message is costly. Moving the threshold trades one for the other.

#### Example: two filters

| filter | precision | recall |
|---|--:|--:|
| A | 99% | 60% |
| B | 80% | 95% |

For moving mail to a junk folder that people check, B may be fine. For deleting mail permanently, A is the only reasonable choice. The "better" filter depends on what happens to a mistake.

### Always have a baseline

Before believing a result, compare it with something that needs no learning: predict the most common label, predict last week's value or apply one obvious rule. A model that cannot beat this is not earning its place, however sophisticated it is.

### Leakage: cheating by accident

**Data leakage** means information about the answer reaches the model in a way that will not exist in real use. Scores look wonderful and collapse in practice.

| leak | example |
|---|---|
| a feature that is a result of the answer | predicting illness using "was prescribed the treatment" |
| scaling before splitting | minimum and maximum computed using test rows |
| duplicates across sets | the same photo in training and testing |
| the future in the past | predicting Monday using data collected on Tuesday |
| the same person on both sides | several recordings of one speaker split between sets |

For data ordered in time, train on the earlier part and test on the later, not on a random mixture.

#### Example: a perfect score

A model predicts which customers will cancel and scores 99 per cent. One feature is "number of calls to the cancellation desk". It works for a plain reason: people call that desk in order to cancel. At the moment the prediction is needed, weeks earlier, the column is zero for everyone.

When a result is far better than expected, look for the leak before celebrating. Ask of every feature: would I really have this value at the time of prediction?

### How sure can you be?

A score measured on 50 examples is rough. If 45 are right, one more or less changes the figure by two points, and a different 50 might easily give 40. With thousands of test examples the estimate steadies. Report how many examples a score came from, and do not celebrate a one point difference on a small set.

Also look at the errors themselves. Twenty misclassified cases read one by one often reveal a mislabelled group, a missing feature or a kind of case the training data never contained. No summary number will tell you that.

### Choosing k with cross-validation

Put the pieces together. For each candidate `k`, run five-fold cross-validation on the training data and average.

| k | scores on the five parts | average |
|--:|---|--:|
| 1 | 75, 80, 70, 85, 70 | 76 |
| 5 | 80, 85, 75, 90, 80 | 82 |
| 25 | 75, 80, 70, 80, 75 | 76 |

The middle value wins, and the shape of the three averages, low, high, low, is the usual one. The scores within a row vary by 15 points, which warns that a difference of one or two points between settings would mean nothing.

Having chosen `k = 5`, train on all the training data and only then open the test set.

### When one class is rare

With one positive in fifty, a neighbour vote will almost always be won by the common class. Several remedies exist: weigh votes by class, lower the share of votes needed to raise the alarm, collect more examples of the rare class or give the model examples in a more balanced mixture. Whatever you change in training, **measure on data with the real mixture**, or the precision you report will be a fantasy.

### Watching after release

A test score describes the past. Prices rise, fashions change, a sensor is replaced and spammers adapt to the filter that blocks them. The gap between the data the model learnt from and the data it now meets is called **drift**. Keep collecting a sample of true answers, score the model on recent cases and retrain when it slips. A model is a part that wears out.

#### Example: writing the result down

"Accuracy 96 per cent" tells a colleague little. Compare: "On 2 000 emails from March, none used in training, the filter caught 91 per cent of spam and moved 3 genuine messages to junk. Blocking only known senders caught 60 per cent." The second says what was measured, on what, against which baseline and what the errors cost.

### A threshold, not only a label

Most classifiers can give a score as well as a decision. With neighbours, the score is the share of votes: two of five is 0.4. The decision comes from comparing the score with a threshold, which need not be one half. Raising it flags fewer cases, with higher precision and lower recall. Lowering it does the opposite. Plotting both against the threshold shows every trade available, and lets the people who bear the costs choose among them.

#### Example: the same model, three thresholds

| flag when the spam share is at least | behaviour |
|--:|---|
| 0.2 | catches nearly all spam, loses some real mail |
| 0.5 | the ordinary majority vote |
| 0.9 | loses almost no real mail, lets much spam through |

Nothing about the model changed between the rows. Only the decision rule did, and it is often the cheapest thing to improve.

### A short checklist before reporting

Ask five questions. Was the test set untouched until the end? Could every feature be known at prediction time? Is there a baseline beside the score? Are the two kinds of error shown separately? Is the number of test examples stated? A result that passes all five may still be disappointing, but it can be believed, and a believable 70 per cent is worth more than a mysterious 99.

### Common mistakes

> [!watch] Reporting the training score
> It measures memory. With k = 1 it is always perfect.

> [!watch] Tuning against the test set
> Once a choice depends on it, it is a validation set, and you no longer have an honest test.

> [!watch] Trusting accuracy when one class is rare
> Doing nothing can score very high. Report precision and recall.

> [!watch] Splitting after preparing the data
> Any statistic computed from all rows carries the test set into training.

> [!watch] Comparing models on different splits
> A difference may come from the split. Use the same one for both.

### Check yourself

<details class="answer">
<summary>Why is a test set used only once?</summary>

Choosing anything by its score fits the choice to those examples, so the score stops being an unbiased estimate.
</details>

<details class="answer">
<summary>Training accuracy 99%, validation 65%. What is the problem?</summary>

Overfitting.
</details>

<details class="answer">
<summary>TP = 30, FP = 10, FN = 20. What are precision and recall?</summary>

Precision 30/40 = 75%. Recall 30/50 = 60%.
</details>

<details class="answer">
<summary>What baseline applies when 95% of cases are negative?</summary>

Always predicting negative, which scores 95% accuracy and 0% recall.
</details>

<details class="answer">
<summary>How is five-fold cross-validation carried out?</summary>

Split into five parts, train on four and validate on the fifth, repeating for each part, then average.
</details>

<details class="answer">
<summary>Why is it leakage to compute the scaling range from all the data?</summary>

The test values influence how the training data is prepared, which could not happen with truly unseen data.
</details>

### Change one thing

In the screening example, lower the threshold so that the model flags more people: it now finds 16 of the 20 and raises 60 false alarms. Predict the three numbers. Recall rises to 80 per cent. Precision falls to 16/76, about 21 per cent. Accuracy falls to 93.6 per cent, below the do-nothing baseline.

By accuracy this model is worse than saying nothing. For finding ill people it is far better than before. The right measure comes from the purpose, and must be chosen before looking at the results.
