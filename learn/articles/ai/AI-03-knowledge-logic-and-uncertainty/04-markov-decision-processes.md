---
id: AI-03.04
title: "Markov decision processes"
level: L5
hard: false
prereqs: ["AI-03.03"]
cues: ["MDP", "Markov decision process", "Bellman equation", "value iteration", "policy iteration", "discount factor", "optimal policy", "reward shaping", "stochastic planning"]
---

> [!story] Planning when the floor is slippery
> In deterministic search ([[AI-02]]), commanding a robot "go North" always moves it North. On a wet kitchen floor, "go North" might succeed 80% of the time, slide West 10%, and slide East 10%—next to a flight of stairs! A **Markov Decision Process (MDP)** replaces a single path with a **policy** $\pi(s)$ telling the agent the best action from *every* state, no matter where luck drops it.

### Formal definition of an MDP

A discounted finite MDP is a 5-tuple $(S, A, P, R, \gamma)$:
- **$S$:** finite set of states.
- **$A$:** finite set of actions.
- **$P(s' \mid s, a)$:** transition probability model (Markovian: depends only on current $s, a$).
- **$R(s, a, s')$:** immediate reward received after transitioning from $s$ to $s'$ via action $a$.
- **$\gamma \in [0, 1)$:** **discount factor** valuing immediate reward over distant future reward (ensuring infinite-horizon sums converge to finite values!).

The objective is to find a **policy** $\pi: S \to A$ maximising expected discounted cumulative reward:

$$G_t = \sum_{k=0}^{\infty} \gamma^k R_{t+k+1}$$

### Value functions and the Bellman equations

- **State-value function $V^\pi(s)$:** expected return starting at $s$ and following policy $\pi$ forever. It satisfies the linear **Bellman expectation equation**:
  $$V^\pi(s) = \sum_{s' \in S} P(s' \mid s, \pi(s))\,\bigl[R(s, \pi(s), s') + \gamma V^\pi(s')\bigr]$$
- **Optimal value function $V^*(s) = \max_\pi V^\pi(s)$:** satisfies the nonlinear **Bellman optimality equation**:
  $$V^*(s) = \max_{a \in A} \sum_{s' \in S} P(s' \mid s, a)\,\bigl[R(s, a, s') + \gamma V^*(s')\bigr]$$

Once you know $V^*$, extracting the **optimal policy $\pi^*(s)$** is a single one-step lookahead:

$$\pi^*(s) = \arg\max_{a \in A} \sum_{s' \in S} P(s' \mid s, a)\,\bigl[R(s, a, s') + \gamma V^*(s')\bigr]$$

### Two classic exact algorithms (known $P$ and $R$)

#### 1. Value iteration

Start with $V_0(s) = 0$ everywhere and repeatedly apply the **Bellman backup operator** $B$ across all states:

$$V_{k+1}(s) \leftarrow \max_{a \in A} \sum_{s' \in S} P(s' \mid s, a)\,\bigl[R(s, a, s') + \gamma V_k(s')\bigr]$$

**Why it always converges:** The Bellman optimality operator is a **$\gamma$-contraction** in the max-norm: $\|BU - BV\|_\infty \le \gamma \|U - V\|_\infty$. By the Banach fixed-point theorem, $V_k$ converges uniquely to $V^*$ at a geometric rate $\gamma^k$, regardless of initialisation!

#### 2. Policy iteration

Start with any arbitrary policy $\pi_0$, and alternate two steps until $\pi$ stops changing:
1. **Policy evaluation:** solve the *linear* system for $V^{\pi_k}$ (no `max`!).
2. **Policy improvement:** update $\pi_{k+1}(s) = \arg\max_a \sum_{s'} P(s' \mid s, a)[R(s, a, s') + \gamma V^{\pi_k}(s')]$.

Policy iteration is guaranteed to improve strictly at every step (until optimal) and typically converges to the *exact* optimal policy in far fewer iterations than value iteration (though each evaluation solves a $|S| \times |S|$ linear system).

> [!why] Bridge to reinforcement learning
> Value and policy iteration require *knowing* the exact world model $P(s' \mid s, a)$ and $R(s, a, s')$. When the agent does **not** know the model and must learn solely by trying actions and observing rewards, we enter **reinforcement learning** ([[AI-10]]).

> [!pause] Check your understanding
> In a deterministic gridworld with step reward `-0.04`, goal reward `+1`, and trap reward `-1` ($\gamma = 1$ since finite episodes terminate), what happens if you accidentally change the step reward to `+0.1`?
>
> <details class="answer">
> <summary>Show answer</summary>
> The agent discovers an infinite-reward exploit: instead of heading to the `+1` goal, it **walks in circles forever** collecting `+0.1` on every step! Negative step rewards (or discounting $\gamma < 1$) encourage reaching the goal promptly.
> </details>
