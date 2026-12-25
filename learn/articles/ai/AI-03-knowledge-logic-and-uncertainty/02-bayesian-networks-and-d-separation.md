---
id: AI-03.02
title: "Bayesian networks and d-separation"
level: L4
hard: false
prereqs: ["PRB-01"]
cues: ["Bayesian network", "Bayes net", "DAG", "conditional probability table", "CPT", "d-separation", "explaining away", "collider", "Markov blanket", "variable elimination"]
---

> [!story] Breaking the exponential table
> A full joint probability table over 30 binary symptoms and diseases requires $2^{30} - 1 \approx 1\text{ billion}$ numbers—impossible to collect, store, or compute with. Yet if each variable depends directly on at most 3 parent causes, a **Bayesian network** stores the entire joint distribution in at most $30 \times 2^3 = 240$ numbers!

### Structure and factorisation

A **Bayesian network (Bayes net)** is a **directed acyclic graph (DAG)** where:
- Each node represents a random variable $X_i$.
- Directed edges represent direct probabilistic (often causal) dependencies.
- Each node carries a **conditional probability table (CPT)** specifying $P(X_i \mid \text{Parents}(X_i))$.

By the chain rule of probability plus the **local Markov property** (each node is conditionally independent of its non-descendants given its parents), the full joint distribution **factors cleanly**:

$$P(X_1, \dots, X_n) = \prod_{i=1}^{n} P(X_i \mid \text{Parents}(X_i))$$

Classic example (Pearl's Burglar Alarm): `Burglary (B)` and `Earthquake (E)` both point to `Alarm (A)`, which points to `JohnCalls (J)` and `MaryCalls (M)`. Only 10 independent probabilities specify all $2^5 = 32$ joint outcomes:

$$P(B, E, A, J, M) = P(B)\, P(E)\, P(A \mid B, E)\, P(J \mid A)\, P(M \mid A)$$

### D-separation: reading independence directly from the graph

When are two sets of nodes $X$ and $Y$ **conditionally independent** given observed evidence $Z$ ($X \perp Y \mid Z$)? Check every **undirected** path between any node in $X$ and any node in $Y$: they are **d-separated** if **every** path is **blocked**!

A path is blocked if it contains at least one triple $(u, v, w)$ that is blocked given $Z$:

| triple structure | name | blocked when... | intuition |
|---|---|---|---|
| $u \to v \to w$ | causal chain | **$v \in Z$** (observed) | once we know $v$, $u$ tells us nothing new about $w$ |
| $u \leftarrow v \to w$ | common cause (fork) | **$v \in Z$** (observed) | knowing the cause makes its effects independent |
| $u \to v \leftarrow w$ | common effect (collider / v-structure) | **$v \notin Z$ and NO descendant of $v$ is in $Z$** | **explaining away**: observing an effect *couples* its causes! |

> [!watch] Colliders work backwards from intuition!
> In `Burglary -> Alarm <- Earthquake`:
> - **Unobserved `Alarm`:** `B ⊥ E` (independent! Knowing an earthquake happened elsewhere doesn't tell you about burglars).
> - **Observed `Alarm` (or `JohnCalls`!):** `B` and `E` become **dependent**! Hearing the alarm go off raises suspicion of a burglary—and then hearing an earthquake report **explains away** the alarm, lowering the burglary probability!

**Markov blanket:** A node $X$ is conditionally independent of *every other node in the entire graph* given its **Markov blanket**: its **parents**, its **children**, and its **children's other parents (co-parents)**.

### Inference: variable elimination

To answer a query $P(Q \mid E = e)$:
1. Fix observed evidence variables to their values $e$.
2. Sum out all hidden variables $H$: $P(Q, e) = \sum_{h} \prod_i P(x_i \mid \text{Pa}(x_i))$.
3. Normalise so probabilities sum to 1: $P(Q \mid e) = \frac{P(Q, e)}{\sum_q P(q, e)}$.

Naive enumeration wastes massive work re-summing identical sub-terms. **Variable elimination** pushes sums inside products—summing out one hidden variable $h$ at a time by multiplying *only* the factors mentioning $h$ and summing $h$ out immediately to form a smaller factor. (Exact inference in general Bayes nets is **$\#\mathbf{P}$-hard**, though treewidth-bounded graphs solve in polynomial time; for huge loopy graphs, use **Gibbs sampling** / MCMC or loopy belief propagation!)

> [!pause] Check your understanding
> In Pearl's alarm network (`B -> A`, `E -> A`, `A -> J`, `A -> M`), is `JohnCalls (J)` conditionally independent of `MaryCalls (M)` given `Alarm (A)`? What about given `Burglary (B)`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Given `Alarm (A)`: **YES** (`J <- A -> M` is a fork blocked by observing `A`). Given `Burglary (B)`: **NO** (the fork `J <- A -> M` is *not* blocked because `A` is unobserved, so John calling still makes it far more likely the alarm rang and Mary will call too).
> </details>
