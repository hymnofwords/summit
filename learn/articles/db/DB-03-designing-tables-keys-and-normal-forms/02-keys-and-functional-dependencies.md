---
id: DB-03.02
title: "Keys and functional dependencies"
level: L3
hard: false
prereqs: ["DB-03.01"]
cues: ["functional dependency", "Armstrong axioms", "attribute closure", "superkey", "candidate key", "prime attribute", "canonical cover", "minimal cover", "trivial FD", "extraneous attribute"]
---

Normalisation theory turns vague intuition ("that column doesn't belong here") into precise mathematics using **functional dependencies (FDs)**.

### What is a functional dependency?

Given a relation $R$ and attribute sets $X, Y \subseteq R$, we write **$X \to Y$** ("$X$ functionally determines $Y$") if, in *every legally valid state* of $R$, whenever two rows agree on all attributes of $X$, they **must** agree on all attributes of $Y$:

$$\forall t_1, t_2 \in R: \quad t_1[X] = t_2[X] \implies t_1[Y] = t_2[Y]$$

For example:
- `student_id` $\to$ `name, dob` (one student ID identifies one person).
- `(order_id, product_id)` $\to$ `quantity, unit_price`.
- `postal_code` $\to$ `city` (in most jurisdictions).

Crucially, an FD is a **business rule**, not an accident of today's sample data. Seeing two rows where every customer in Delhi happens to be named Asha does *not* imply `city` $\to$ `name`.

An FD $X \to Y$ is **trivial** if $Y \subseteq X$ (for instance, `{A, B} -> A` always holds).

### Armstrong's axioms: reasoning about implied FDs

From a given set $F$ of FDs, **Armstrong's axioms** are sound and complete rules that derive every logically implied FD (the closure $F^+$):

1. **Reflexivity:** if $Y \subseteq X$, then $X \to Y$.
2. **Augmentation:** if $X \to Y$, then $XZ \to YZ$ for any $Z$.
3. **Transitivity:** if $X \to Y$ and $Y \to Z$, then $X \to Z$.

Three handy derived rules follow immediately:
- **Union:** $X \to Y$ and $X \to Z \implies X \to YZ$.
- **Decomposition:** $X \to YZ \implies X \to Y$ and $X \to Z$.
- **Pseudotransitivity:** $X \to Y$ and $WY \to Z \implies WX \to Z$.

### Attribute closure $X^+$: the workhorse algorithm

To test whether $X \to Y$ holds under $F$, or whether $X$ is a superkey, compute the **attribute closure** $X^+$ (all attributes functionally determined by $X$):

```pseudo
function closure(X, F):
    result = set(X)
    changed = true
    while changed:
        changed = false
        for each (A -> B) in F:
            if A is subset of result and B is not subset of result:
                result = result union B
                changed = true
    return result
```

- $X \to Y$ is implied by $F$ if and only if $Y \subseteq X^+$.
- $X$ is a **superkey** of $R$ if and only if $X^+ = R$.
- $X$ is a **candidate key** if $X^+ = R$ and no proper subset $X' \subsetneq X$ has $(X')^+ = R$.

### Worked example: finding all candidate keys

Let $R = (A, B, C, D, E)$ with $F = \{A \to B,\; BC \to D,\; D \to E\}$.

1. Check which attributes **never appear on any RHS**: here $A$ and $C$. Every candidate key *must* contain $\{A, C\}$.
2. Compute $\{A, C\}^+$:
   - Start: $\{A, C\}$.
   - Apply $A \to B$: $\{A, B, C\}$.
   - Apply $BC \to D$: $\{A, B, C, D\}$.
   - Apply $D \to E$: $\{A, B, C, D, E\} = R$.
3. Since $\{A, C\}$ is necessary for every key and already reaches $R$, **$\{A, C\}$ is the unique candidate key**.

What if a second FD $E \to A$ were added? Then we also test replacing $A$ with attributes that determine $A$:
- $\{C, E\}^+ = \{C, E, A, B, D\} = R$ (candidate key!).
- $\{C, D\}^+ = \{C, D, E, A, B\} = R$ (candidate key!).
- $\{B, C\}^+ = \{B, C, D, E, A\} = R$ (candidate key!).

Attributes appearing in *any* candidate key are called **prime** attributes; all others are **non-prime**.

### Canonical (minimal) cover $F_c$

Before running synthesis algorithms (such as 3NF synthesis), we simplify $F$ into a **canonical cover** $F_c$ equivalent to $F$ with:
1. Single attributes on every RHS (via decomposition).
2. No **extraneous attributes** on any LHS (drop $a \in X$ if $Y \subseteq (X - \{a\})^+$).
3. No **redundant FDs** (drop $X \to Y$ if $Y \subseteq X^+$ under $F - \{X \to Y\}$).

> [!pause] Pause and check
> Given $R = (A, B, C, D)$ and $F = \{AB \to C,\; C \to D,\; D \to A\}$, is $D \to A$ part of a key change? Find all candidate keys.
> <details class="answer">
> <summary>Reveal answer</summary>
> $B$ never appears on any RHS, so every candidate key contains $B$. Testing pairs with $B$: $\{A,B\}^+ = \{A,B,C,D\}$, $\{B,C\}^+ = \{B,C,D,A\}$, and $\{B,D\}^+ = \{B,D,A,C\}$. None of $\{B\}^+ = \{B\}$ suffices, so the three candidate keys are **$AB$, $BC$, and $BD$**. Every attribute ($A, B, C, D$) is prime!
> </details>
