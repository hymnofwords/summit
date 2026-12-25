---
id: AI-01.01
title: "Learning from examples"
level: L0
hard: false
prereqs: []
cues: ["what is machine learning", "artificial intelligence versus machine learning", "supervised learning", "unsupervised learning", "reinforcement learning", "features and labels", "what is a model", "training data", "classification versus regression", "when to use machine learning", "rules versus learning", "how does a computer learn"]
---

> [!story] Teaching a child what a dog is
> Nobody teaches a small child the definition of a dog. No parent says: four legs, a tail, fur, between two and ninety kilograms, barks. The child is shown a dog, then another, then told "no, that one is a cat". After a few dozen animals she points at a breed she has never seen and says "dog", correctly. Ask her for the rule and she cannot give it. She has learnt something she could not write down.

Most programs work from rules that a person wrote. To compute a tax bill, a programmer reads the tax law and turns each rule into code. That works beautifully when someone knows the rules.

Try writing rules that decide whether a photograph contains a dog. Where does fur begin and carpet end? What about a dog seen from behind, half hidden by a chair, at night? People do this without effort and cannot explain how. **Machine learning** is the approach for such problems: give the computer many examples with the right answers, and let it work out a rule that fits them.

This lesson introduces the ideas and words. The next three build and test a real method, one simple enough to do by hand.

### The picture: examples in, rule out

> [!picture] The arrows are turned round
> In ordinary programming the rule goes in. In learning, the rule comes out.
>
> | Teaching the child | Machine learning |
> |---|---|
> | the animals she is shown | the **training data** |
> | what she notices: size, ears, sound | the **features** |
> | "dog" or "cat" | the **label** |
> | what she carries in her head afterwards | the **model** |
> | being shown a new animal | **prediction**, also called inference |
> | guessing "dog" for a wolf | an error |
>
> **Where the picture breaks.** A child brings years of knowledge about the world. A learning program knows only the numbers it was given. It may decide that "dog" means "photograph with grass in it" if most dog photos were taken outdoors.

![Ordinary programming takes data and rules and gives answers. Machine learning takes data and answers and gives a model, which is the rule.](img/rules.svg)

### A few words that everything else uses

An **example** is one thing you know about: one email, one flat, one patient.

A **feature** is a measured property of the example, usually turned into a number: the number of links in the email, the floor area of the flat, the patient's age.

A **label** is the answer you want to predict: spam or not, the rent, whether the illness is present.

A **model** is whatever the training produces that turns features into a prediction. It might be a short list of thresholds, a set of numbers to multiply by, millions of numbers inside a neural network or, as in the next lesson, the stored examples themselves.

**Training** is building the model from labelled examples. **Prediction** is using it on an example whose label is unknown.

#### Example: describing flats

Three flats to rent, written as a table. Each row is an example, the first three columns are features and the last is the label.

| floor area (m²) | bedrooms | km to station | rent (thousand rupees) |
|--:|--:|--:|--:|
| 30 | 1 | 0.5 | 9 |
| 52 | 2 | 2.0 | 14 |
| 75 | 3 | 1.0 | 21 |

To a learning method a flat is a list of three numbers, `(52, 2, 2.0)`. Everything the model can ever know about that flat is in those numbers. If the reason it is expensive is a view of the sea and no column records the view, no method will find it.

Choosing which features to record is often the most valuable work in the whole project.

### Three kinds of learning

**Supervised learning** uses labelled examples. It is the most common kind and splits by the sort of label.

| task | the label is | examples |
|---|---|---|
| **classification** | a category | spam or not; which digit was written |
| **regression** | a number | a rent; tomorrow's temperature |

**Unsupervised learning** has no labels. It looks for structure in the data: grouping customers who shop alike, finding unusual bank transactions or squeezing many columns into a few that keep most of the variety.

**Reinforcement learning** has no table of right answers. A program acts, receives rewards or penalties and gradually learns which actions pay. Game playing and robot walking are typical uses.

Large language models are trained mainly by predicting the next piece of text, so the text supplies its own labels, and are then adjusted with further examples and feedback. They are huge, but the vocabulary above still describes them.

#### Example: naming the task

| problem | kind |
|---|---|
| is this review positive or negative? | supervised classification |
| how many units will we sell next week? | supervised regression |
| which of our readers have similar tastes, with no categories in advance? | unsupervised grouping |
| teach a program to balance a pole | reinforcement |

Naming the task first tells you what data you need. If you want classification and have no labels, the first job is to get some.

### What training actually does

Behind most training is one idea: pick a family of possible rules, measure how wrong each is on the examples and keep the least wrong. The measure of wrongness is often called the **loss**.

#### Example: learning one number

Suppose the only feature of an email is how many links it contains, and the family of rules is "call it spam if it has more than `t` links". Training means choosing `t`.

| links in each email | label |
|---|---|
| 0, 1, 1, 2, 4 | not spam |
| 3, 5, 6, 8 | spam |

Try each value of `t` and count the mistakes.

| t | mistakes |
|--:|--:|
| 0 | 4 |
| 1 | 2 |
| 2 | 1 |
| 3 | 2 |
| 4 | 1 |
| 5 | 2 |

The best rules make one mistake, at `t = 2` or `t = 4`. No rule of this family makes none, because an honest email with four links sits above a spam email with three. To do better the model needs another feature, not a cleverer search.

That is training in miniature. Larger models have millions of numbers in place of one, and cannot try every value, so they adjust the numbers a little at a time in whatever direction reduces the loss. The idea is unchanged.

### Where artificial intelligence fits

**Artificial intelligence** is the wider field of making machines do things that seem to need intelligence. It includes searching for moves in a game and planning routes, which involve no learning at all. **Machine learning** is the part that improves from data. **Deep learning** is the part of machine learning that uses neural networks with many layers. Each sits inside the one before.

### When not to use it

Learning is a poor tool when a clear rule exists. Do not train a model to decide whether a year is a leap year, or to add tax. A written rule is exact, explainable and free to run.

It is also the wrong tool when a mistake is unacceptable and cannot be checked, when there are very few examples or when the future will not resemble the past.

| use learning when | write rules when |
|---|---|
| people can do it but cannot say how | the rules are known and stable |
| there are many examples with answers | there is little data |
| occasional errors are tolerable | every case must be right |
| the pattern changes and can be relearnt | the reason must be shown exactly |

> [!why] Why a learnt rule can never be certain
> The model has seen a sample, not every possible case. Many different rules agree with the same examples and disagree elsewhere. Training picks one of them by some preference, usually for the simpler. It is a well founded guess, and it has to be tested like one.

### The data decides

A model reflects its examples, including their faults.

- **Too few:** it learns coincidences.
- **Unrepresentative:** a model trained only on daytime photos fails at night.
- **Wrong labels:** it learns the mistakes faithfully.
- **Unfair history:** if past decisions were biased, a model trained to imitate them repeats the bias, with an air of objectivity.

That last point matters wherever models touch people's lives, such as lending, hiring or medicine. Removing a sensitive column is often not enough, since other columns can stand in for it, as a postcode can for income or community.

#### Example: the clever shortcut

A team trains a model to tell huskies from wolves and gets excellent scores. On inspection, nearly every wolf picture has snow in the background. The model has learnt to detect snow. It will call a husky in winter a wolf.

The program did exactly what it was asked, which was to separate the examples given. The mistake was in the examples. Looking at what a model gets wrong, and at what it gets right for suspicious reasons, is part of the job.

### A project from start to finish

1. State the question and how the answer will be used.
2. Collect labelled examples that resemble the cases you will face.
3. Set some aside for testing, before looking closely.
4. Choose features and clean the data.
5. Start with the simplest method, and a baseline that needs no learning.
6. Measure, study the errors and improve.
7. Watch it after release, because the world drifts.

Most of the time goes on steps 2 and 4. The training itself is often a few lines of code.

### Getting labels

Labels are often the expensive part. Sometimes they arrive on their own: a customer did or did not cancel. Sometimes people must make them one by one, such as marking tumours on scans, which needs a specialist's time. Two experts may disagree, and then no model can be expected to agree with both. Before building anything, have two people label the same hundred cases and see how often they match. That figure is a sensible ceiling for what to hope for.

### What a model cannot tell you

A model finds things that go together. It does not find causes. Flats near a station may rent for more, and a model will use the distance happily. That does not show that building a station would raise every rent by the same amount. Acting on a pattern and predicting from it are different claims, and only experiments or careful reasoning support the first.

### Common mistakes

> [!watch] Using learning where a rule would do
> A simple condition is cheaper, clearer and always right. Try it first.

> [!watch] Treating a model's answer as a fact
> It is a prediction with an error rate. Ask what the rate is and what happens when it is wrong.

> [!watch] Believing more features are always better
> Irrelevant columns add noise, and some methods are badly misled by them.

> [!watch] Ignoring how the data was collected
> A sample of people who answered a survey is not a sample of everyone.

> [!watch] Expecting a model to work outside its experience
> A model of city rents says little about farm buildings, however confident its output looks.

### Check yourself

<details class="answer">
<summary>In the flats table, which column is the label?</summary>

The rent. The other three are features.
</details>

<details class="answer">
<summary>Is predicting a house price classification or regression?</summary>

Regression, because the answer is a number.
</details>

<details class="answer">
<summary>What is missing in unsupervised learning?</summary>

Labels. The method looks for structure without being told the right answers.
</details>

<details class="answer">
<summary>Name one problem better solved by a written rule.</summary>

Any with a known exact rule, such as computing a leap year or a tax amount.
</details>

<details class="answer">
<summary>Why did the wolf detector fail on huskies in snow?</summary>

Snow separated the training pictures, so the model used it in place of anything about the animal.
</details>

<details class="answer">
<summary>Can a model be unfair if no column mentions gender?</summary>

Yes. Other columns can carry the same information, and unfair past labels are imitated.
</details>

### Change one thing

In the flats table, add a column "flat number" and suppose by chance the expensive flats have high numbers. Predict what a learning method might do. It may well use the flat number, because it separates the examples neatly, and then fail completely on a new building.

The method has no idea which columns are meaningful. That judgement is yours, and it is why understanding the subject matters as much as understanding the algorithm. Someone who has rented flats would never have added that column, and would have noticed at once if the model leaned on it. Keep such a person close while you build, and show them the mistakes as soon as there are any.
