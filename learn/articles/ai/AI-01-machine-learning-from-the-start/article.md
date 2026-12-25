## The 60-second version

**Machine learning** builds a rule from examples when nobody can write the rule down. Each example has **features**, the things measured, and in supervised learning a **label**, the answer. Training produces a **model** that predicts labels for new cases ([[AI-01.01]]).

The simplest serious method is **k nearest neighbours** ([[AI-01.02]]):

1. turn each example into a list of numbers;
2. scale the numbers so that no unit dominates;
3. find the `k` stored examples closest to the new one;
4. take their majority label, or their average for a number.

Then find out whether it works, on examples it has never seen. Keep a test set sealed, compare with a baseline and look at precision and recall as well as accuracy ([[AI-01.03]]).

Neighbours cannot predict beyond their data, grow slow with many examples and lose meaning with very many features ([[AI-01.04]]).

The same ideas, data, features, a measure of error and an honest test, carry through to the largest models in use.

## Use this when

**You have examples with answers and no clear rule** ([[AI-01.01]]).

**"Similar cases should get similar answers" is reasonable** for your problem. That is exactly what nearest neighbours assumes ([[AI-01.02]]).

**You want a first model in an hour** to see whether the data holds any signal at all.

**You need to explain a prediction** by pointing at comparable cases.

**You want to suggest items** a person might like from what similar people liked ([[AI-01.04]]).

**A model scores suspiciously well.** Check for leakage before believing it ([[AI-01.03]]).

**Someone asks for artificial intelligence.** Translate the request into a question with inputs, an answer and a cost for being wrong. Often a report or a rule is what is wanted.

**Not this topic:** linear models, decision trees, clustering, neural networks and language models each have their own topic in Artificial Intelligence. How data is stored as numbers is in [[ARC-01]].

Before any method, ask whether a plain rule would do. If it would, write the rule.

### How many neighbours get a vote?

A new fruit weighs 151 grams. The three closest labelled fruits weigh 150, 154 and 155 grams. The first is a pear and the other two are apples. What does your model predict?

With one neighbour the pear wins by being just one gram away. With three neighbours the apples win two votes to one. Increasing the neighbourhood can soften the influence of a single unusual example. To choose a size, compare predictions on labelled fruit you held aside before fitting the model.

## When you're stuck on a problem like this

1. **Say what is being predicted**, and what will be done with the prediction ([[AI-01.01]]).
2. **Is it a category or a number?** That is classification or regression.
3. **What would you really know** at the moment of prediction? Only those are features ([[AI-01.03]]).
4. **Set a test set aside** before exploring.
5. **Build a baseline** that uses no learning.
6. **Scale the features**, then try a few values of `k` with cross-validation ([[AI-01.02]]).
7. **Read the errors**, one by one, not only the score.
8. **Poor on training too?** The features are not informative. **Good on training, poor on new data?** The model is overfitting ([[AI-01.03]]).

### Three small cases

**The model is 97% accurate and finds none of the fraud.** Fraud is 3% of cases, so saying "honest" to everything scores 97%. Measure recall and precision.

**Adding more columns made it worse.** The new features are noise and now count in every distance. Remove them and compare on the validation set.

**Excellent in testing, poor after release.** Either information leaked into the test, or the new cases differ from the old ones. Check how each feature is obtained in real use.

### A first experiment to run

Pick something you can label yourself in an evening: a hundred of your own saved articles marked "read later" or "never". Choose two or three features you can compute, such as length, the site they came from and the hour you saved them. Hold back twenty. Run nearest neighbours on the other eighty, and compare with the baseline of always guessing the commoner label.

The result will probably be modest, and that is instructive. You will see how much depends on features, how noisy your own judgement is and how quickly a score on twenty examples jumps about.

### Words people use loosely

| heard | worth asking |
|---|---|
| "the model is 95% accurate" | on what data, and what would guessing score? |
| "the computer learnt it, so it is objective" | learnt from whose past decisions? |
| "we have lots of data" | with labels, and like the cases we will meet? |
| "it understands" | what does it do on a case unlike its examples? |

### When the results disappoint

Look at the training score first. If it is low, the method cannot even describe what it has seen, so add better features. If it is high and the validation score is low, simplify or gather more data. If both are good and users are unhappy, you are probably measuring the wrong thing: go back to what they need and choose a measure that matches it. Changing the algorithm is rarely the first fix that works.

### What can go wrong for people

A model that decides about people deserves extra care. Check how its errors fall on different groups, since an overall score can hide that one group is served far worse. Give a way to question a decision and have a person review it. Be honest about uncertainty. Where the cost of a mistake is high and cannot be undone, a model should inform a human judgement and not replace it.

Privacy belongs here as well. The examples are often people. Collect only what the task needs, protect it as you would any sensitive data and say what it is used for.

### How the pieces connect

The loop is always the same: collect, represent, fit, measure and revise. Collecting decides what can be learnt. Representing, the choice of features, decides what counts as similar. Fitting is the part with the famous names. Measuring decides what you believe. When results disappoint, walk the loop backwards: check the measurement, then the features, then the data, and change the method last.

## Cheat card

| word | meaning |
|---|---|
| feature | a measured property |
| label | the answer to predict |
| model | what training produces |
| classification | predicting a category |
| regression | predicting a number |
| distance | how unlike two examples are |
| k | how many neighbours are consulted |
| overfitting | learning the noise |
| baseline | the score of a method with no learning |
| leakage | the answer sneaking into the inputs |

**Formulas.**

| name | formula |
|---|---|
| Euclidean distance | square root of the sum of squared differences |
| min-max scaling | (x − min) / (max − min) |
| accuracy | correct / all |
| precision | true positives / flagged |
| recall | true positives / real positives |
| cosine similarity | dot product / product of lengths |

**Rules.**

- Scale before measuring distance.
- Never judge on training data.
- Touch the test set once.
- Always report a baseline.
- Say how many examples a score came from.

**Check you have it.** You should be able to classify a point by hand with `k = 3`, explain why units change the answer, say why 98% accuracy may be worthless, and give one thing neighbours cannot do.

### Questions people often ask

**How much data do I need?** It depends on how complicated the pattern is and how noisy. Start with what you have and plot the validation score against the number of training examples. If it is still climbing, more data will help.

**Do I need heavy mathematics?** Not to begin. Distances and averages carry you through this topic. Probability, linear algebra and calculus pay off for the methods that follow.

**Which programming language is used?** Python is the usual choice, with libraries such as scikit-learn. Write the method yourself once, as in the second lesson, then use a library.

**Is nearest neighbours artificial intelligence?** It is a small, honest piece of it. It learns from data and makes predictions, with no understanding of what the numbers mean.

**Will the model improve as it is used?** Not by itself. A stored model is fixed until someone adds data and retrains. Systems that learn continuously exist, and they need careful monitoring, because they can also learn bad habits continuously.

### A route through the topic

Read the vocabulary first. Work the fruit example by hand before running the code. Then spend the most time on testing, which separates results you can trust from results that only look good. The last lesson shows where to be cautious. Then return to the fruit and try a different `k`, a different scaling and one new example, predicting each effect before you sit down to compute it for yourself.
