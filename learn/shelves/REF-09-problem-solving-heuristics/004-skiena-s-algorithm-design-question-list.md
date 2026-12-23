---
id: REF-09.004
title: "Skiena's list of questions for designing algorithms"
level: L3
book: ADM
pages: [442, 447]
---

Steven Skiena (*The Algorithm Design Manual*, chapter 13) gives a list of questions to be asked in order. It prevents you from staying with your first idea. Here it is in short form, with the articles that belong to it.

### The questions

**1. Do I really understand the problem?**
- What exactly is the input, and what is the wanted output?
- Can I solve a small example by hand? What happens then?
- How large is a typical input? How fast must it be? Exact or approximate?
- Which form does it have: numbers, graph, geometry, text, sets? Can it be put in more than one way?

**2. Is there a simple method?**
- Does trying everything work? How do I know that it is always right? Until which size is it fast enough? ([[SRC-01]])
- Is there a rule, such as "always take the largest"? On which inputs does it fail? ([[GRD-01]])

**3. Is the problem in the catalogue?**
- What is known about it? Is there finished code? Did I look under the right name? ([[REF-10.001]] to [[REF-10.006]])

**4. Are there special cases that I can solve?**
- If I ignore some parameters? If I set them to 0 or 1?
- How can the special case be extended? Why can its method not be used in general?

**5. Which standard tool fits?**
- Can one sort the objects? Does that make it easier? ([[SRT-02]])
- Can it be halved? Is a binary search possible? ([[SRC-04]])
- Do the objects have a natural order from left to right, as in a text or a tree? Dynamic programming! ([[DP-01]])
- Is the same thing asked again and again? A data structure: dictionary, heap, search tree. ([[DS-04]])
- Does chance help? Sampling, hashing, restarts. ([[PRB-03]])
- Can it be written as a flow or as a linear programme? ([[GR-10]], [[RARE-18]])
- Is it hard? Does it resemble satisfiability, travelling salesman, clique? ([[CPX-03]])

**6. Am I still stuck?**
- Take a break, ask somebody, or begin again with question 1. The answers have probably changed.

### Strategy and tactics

Skiena distinguishes these like a general. **Strategy** is the big question: how do I model this as a graph problem? **Tactics** are the small ones: adjacency list or matrix? People often get stuck because they discuss tactics while the strategy is wrong. If you are thinking about the third kind of balanced tree, go back to question 1.

### Worked example

"Given are 10^5 appointments with start, end and value. Choose non-overlapping ones with the largest total value."

1. Example by hand: [1, 3] worth 5, [2, 5] worth 6, [4, 6] worth 5: the best is 5 + 5 = 10.
2. Trying everything: `2^n`. Rule "largest value first": takes 6 and nothing more: wrong. Rule "earliest end first": is right without values, wrong with them.
3. Catalogue: job scheduling, independent set in interval graphs.
4. Special case: all values equal: earliest end first.
5. Sort by end. From left to right: `best[i] = max(best[i−1], value_i + best[p(i)])`, with `p(i)` = last one that ends before the start of `i`, by binary search. `O(n log n)` ✓.

Step 2 was not wasted: the counterexample shows **why** one has to look at both possibilities.

### For the interview, too

The list also helps when speaking: ask, give an example, say the slow method, improve it, code, test. Whoever is silent for five minutes gives the other person nothing to judge ([[REF-11.001]]).

> [!watch] Asking question 5 first
> "Which data structure do I use?" before the problem is understood leads into a dead end most often.
