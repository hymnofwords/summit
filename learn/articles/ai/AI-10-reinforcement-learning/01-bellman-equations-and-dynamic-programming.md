---
id: AI-10.01
title: "Bellman equations and dynamic programming"
level: L5
hard: false
prereqs: ["AI-03.04"]
cues: ["reinforcement learning", "action-value function", "Q function", "Bellman expectation equation", "Bellman optimality equation", "advantage function", "exploration vs exploitation", "multi-armed bandit", "UCB1"]
---

> [!story] Learning from trial, error, and delayed applause
> Supervised learning hands you an answer key after every single question. **Reinforcement learning** puts you in a game where you make 40 moves, receive `0` reward on moves 1–39, and finally see `+1` ("You won!") on move 40. The core puzzle—**credit assignment**—is figuring out which of those 40 choices actually earned the victory.

![Reinforcement learning feedback loop connecting agent actions to environment states and rewards](img/overview.svg)

### The RL interaction loop & Q-function

Building on MDPs ([[AI-03.04]]), an agent interacts with an environment in episodes (or continuously): at step $t$, it sees state $s_t$, picks action $a_t \sim \pi(\cdot \mid s_t)$, receives reward $r_{t+1}$, and transitions to $s_{t+1}$.

While $V^\pi(s)$ scores being in *state* $s$, model-free RL relies heavily on the **action-value function $Q^\pi(s, a)$**: the expected discounted return starting at $s$, taking action $a$, and following $\pi$ thereafter!

$$Q^\pi(s, a) = \mathbb{E}_\pi\!\left[\sum_{k=0}^\infty \gamma^k R_{t+k+1} \;\Big|\; S_t = s,\; A_t = a\right]$$

Notice how useful the **advantage function** $A^\pi(s, a) = Q^\pi(s, a) - V^\pi(s)$ is: it asks *"how much better (or worse) is action $a$ than my average action in state $s$?"*

### Bellman equations for $Q$

Splitting the sum into immediate reward + discounted future value gives the recursive **Bellman equations**:

$$Q^\pi(s, a) = \sum_{s'} P(s' \mid s, a)\,\bigl[R(s, a, s') + \gamma V^\pi(s')\bigr]$$

$$Q^*(s, a) = \sum_{s'} P(s' \mid s, a)\,\bigl[R(s, a, s') + \gamma \max_{a' \in A} Q^*(s', a')\bigr]$$

**Why $Q^*$ is magic without a model:** Once you know $Q^*$, picking the optimal action needs **zero knowledge of transition probabilities $P$**—just compute:

$$\pi^*(s) = \arg\max_{a \in A} Q^*(s, a)$$

*(Contrast $V^*$: extracting $\pi^*(s)$ from $V^*$ requires knowing $P(s' \mid s, a)$ to look one step ahead!)*

### Exploration vs exploitation (bandits in miniature)

Before jumping to multi-step games, notice the **multi-armed bandit** (a 1-state RL problem with $K$ slot machines): should you pull the best machine seen so far (**exploit**), or test a less-tried machine that might actually pay more (**explore**)?

- **$\epsilon$-greedy:** explore randomly with probability $\epsilon$ (e.g. `0.1`, decaying over time), otherwise pick $\arg\max_a Q(a)$.
- **UCB1 (Upper Confidence Bound — optimism under uncertainty!):** pick the arm with the highest optimistic estimate:
  $$a_t = \arg\max_a \left[\hat{\mu}(a) + c \sqrt{\frac{\ln t}{N(a)}}\right]$$
  Unexplored arms (small $N(a)$) receive a large bonus; well-tested arms shrink back toward their true mean $\hat{\mu}(a)$! (UCB1 achieves optimal logarithmic regret $O(\log T)$ and powers MCTS in [[AI-10.04]]!)

> [!pause] Check your understanding
> If you know $Q^*(s, a)$ for every state-action pair in an unknown maze, why can you act optimally without ever learning the transition matrix $P(s' \mid s, a)$?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because $Q^*(s, a)$ already folds the expectation over $P(s' \mid s, a)$ inside its score! You simply execute $\arg\max_a Q^*(s, a)$ at your current state with zero lookahead simulation.
> </details>
