---
id: REF-03.001
title: "Logic: statements and quantifiers"
level: L2
book: MCS
pages: [55, 100]
---

The grammar of all proofs. Whoever can negate a statement correctly can look for a counterexample. Used in [[MTH-02]] and [[MTH-04]].

### Connecting statements

| Written | Read | False exactly when |
|---|---|---|
| `¬P` | not P | P is true |
| `P ∧ Q` | P and Q | at least one is false |
| `P ∨ Q` | P or Q (or both) | both are false |
| `P ⇒ Q` | if P, then Q | P is true and Q is false |
| `P ⇔ Q` | P exactly if Q | they differ |

**"If … then" says nothing about the case where P is false.** "If it rains, the street is wet" is not refuted by a wet street without rain.

### Related sentences

- **Contrapositive:** `¬Q ⇒ ¬P`. Means **the same** as `P ⇒ Q`.
- **Converse:** `Q ⇒ P`. Says something **different**.
- **De Morgan:** `¬(P ∧ Q) = ¬P ∨ ¬Q`, `¬(P ∨ Q) = ¬P ∧ ¬Q`.
- `P ⇒ Q` is the same as `¬P ∨ Q`.

### Quantifiers

`∀x: P(x)`: for all. `∃x: P(x)`: there is at least one.

Negating: push the "not" inwards and turn each quantifier round.

`¬∀x P(x)` = `∃x ¬P(x)`, `¬∃x P(x)` = `∀x ¬P(x)`.

**Order matters.** "For every lock there is a key" is not "there is a key for every lock". `∀x ∃y: x < y` is true for whole numbers, `∃y ∀x: x < y` is false.

### Worked example: a claim about a greedy method

Claim: "For **every** input, the greedy result is optimal." Negation: "There **is** an input for which something better exists." So one single counterexample is enough. With the coins 1, 3, 4 and the amount 6: greedy takes 4 + 1 + 1, better is 3 + 3. The claim is refuted.

A longer one: "for every ε there is an N, so that for all n ≥ N: a(n) < ε". Negated: "there is an ε, so that for every N there is an n ≥ N with a(n) ≥ ε".

### Satisfiable, valid

- **Satisfiable:** true for at least one assignment. The question "is there one?" for general formulas is the famous problem SAT ([[CPX-03]]). With two variables per clause it is easy ([[GR-07]]).
- **Valid:** true for every assignment. `P ∨ ¬P`.

A formula is valid exactly if its negation is not satisfiable.

### In code

`!(a && b)` is `!a || !b`. `any_of` with "not P" is the negation of `all_of` with P. For an empty range, "all" is true and "at least one" is false.

> [!watch] The converse used by mistake
> "Every tree has n − 1 edges. This graph has n − 1 edges. So it is a tree." Wrong: a triangle with an isolated vertex has 4 vertices and 3 edges.
