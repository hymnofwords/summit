## The 60-second version

Classic AI represents world knowledge as logical **Horn clauses** and derives new facts via linear-time **forward chaining** (data-driven) or **backward chaining** (goal-driven) ([[AI-03.01]]). Real worlds are noisy, though, so probability replaces brittle true/false rules.

A **Bayesian network** factors a huge joint distribution over $n$ variables into small local conditional probability tables along a DAG. **D-separation** reads conditional independence directly off the graph—including the famous **explaining-away** effect at colliders ([[AI-03.02]]).

Over time, **Markov chains** and **Hidden Markov Models (HMMs)** track noisy sequential observations using the **forward algorithm** (filtering) and **Viterbi** dynamic programming (most likely hidden sequence) ([[AI-03.03]]). Adding actions and rewards yields **Markov Decision Processes (MDPs)**, solved by **value iteration** and **policy iteration**—the direct foundation of reinforcement learning ([[AI-03.04]]).

## Use this when

**Diagnosing causes from noisy symptoms or sensor readings** with a compact causal DAG ([[AI-03.02]]).

**Inferring a hidden discrete sequence** (speech phonemes, POS tags, gene regions, robot localisation) from noisy observations ([[AI-03.03]]).

**Choosing optimal sequential actions under stochastic transitions** with known dynamics and rewards ([[AI-03.04]]).

**Not this topic:** pure deductive proof and SAT solving belong to [[TOC-07]]. Unknown-dynamics learning from experience belongs to [[AI-10]].

### What wet grass tells you

A sprinkler always wets the grass. You wake up to wet grass. Can you conclude that the sprinkler ran? Imagine that it rained overnight.

The rule runs in one direction. Seeing the effect leaves several possible causes. To decide how plausible the sprinkler is, you would want to know how often it runs and how often rain produces the same observation. A broken sprinkler timer and a weather report could change your estimate without changing the grass at all.

## When you're stuck on a problem like this

1. **Check the three d-separation triples carefully!** Chains (`A -> B -> C`) and forks (`A <- B -> C`) are blocked when `B` is observed; **colliders** (`A -> B <- C`) are **blocked** when `B` is *unobserved* and **open** when `B` (or a descendant of `B`) is observed! ([[AI-03.02]]).
2. **Factor joint probabilities in topological order:** $P(x_1, \dots, x_n) = \prod_i P(x_i \mid \text{Parents}(x_i))$.
3. **Never sum out before multiplying inside variable elimination**—keep factors as small as possible by pushing sums inward ([[AI-03.02]]).
4. **Always work in log-space for HMMs/Viterbi** on long sequences to prevent floating-point underflow ([[AI-03.03]]).

### Three classic pitfalls

**Thinking correlation requires a direct edge.** A common cause (fork) makes two effects correlated until you condition on the cause.

**Forgetting explaining away.** Knowing the lawn is wet makes "it rained" and "the sprinkler ran" *negatively* correlated, even though rain and sprinklers are independent before observing the lawn!

**Confusing MDP discount factor $\gamma$ with a probability.** Setting $\gamma = 1$ in an infinite-horizon loop causes values to diverge to infinity; keep $0 \le \gamma < 1$ so the Bellman operator is a contraction!

## Cheat card

| model / rule | key formula |
|---|---|
| Bayes' rule | $P(H \mid E) = \frac{P(E \mid H) P(H)}{P(E)}$ |
| Bayes net factorisation | $P(X_1, \dots, X_n) = \prod_{i=1}^n P(X_i \mid \text{Pa}(X_i))$ |
| Markov blanket of $X$ | parents $\cup$ children $\cup$ co-parents of children |
| HMM forward recursion | $\alpha_t(s) = P(o_t \mid s) \sum_{s'} \alpha_{t-1}(s') P(s \mid s')$ |
| Viterbi recursion | $v_t(s) = P(o_t \mid s) \max_{s'} \bigl[v_{t-1}(s') P(s \mid s')\bigr]$ |
| MDP tuple | $(S, A, P(s' \mid s, a), R(s, a, s'), \gamma)$ |
| Bellman optimality | $V^*(s) = \max_a \sum_{s'} P(s' \mid s, a)\bigl[R(s, a, s') + \gamma V^*(s')\bigr]$ |

**Check you have it.** You should be able to test d-separation on any 5-node DAG, compute a posterior using Bayes' rule and a 2-parent CPT, write the Viterbi DP transition, and run two sweeps of value iteration by hand.
