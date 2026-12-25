---
id: AI-10.02
title: "Temporal difference and Q-learning"
level: L5
hard: false
prereqs: ["AI-10.01", "AI-06.02"]
cues: ["temporal difference", "TD(0)", "TD error", "Q-learning", "SARSA", "on-policy vs off-policy", "DQN", "Deep Q-Network", "experience replay", "target network", "Double DQN"]
---

> [!story] Updating your guess before the trip ends
> **Monte Carlo** methods wait until an entire game ends before updating value estimates—slow and high-variance. **Temporal-difference (TD)** learning updates your guess after **every single step** by comparing your old estimate to the reward you just got *plus* your current guess for the next state (**bootstrapping**).

### TD(0) prediction

After observing one transition $(s, a, r, s')$, nudge $V(s)$ toward the **TD target** $r + \gamma V(s')$:

$$V(s) \leftarrow V(s) + \alpha \underbrace{\bigl[r + \gamma V(s') - V(s)\bigr]}_{\text{TD error } \delta_t}$$

(If $s'$ is terminal, drop the $\gamma V(s')$ term so the target is just $r$!)

### SARSA (on-policy) vs Q-learning (off-policy)

Both update a table $Q(s, a)$ using single-step experience—differing in **one tiny term**:

- **SARSA (on-policy — learns the value of the policy you *actually follow*, including random $\epsilon$-greedy slips!):**
  $$Q(s, a) \leftarrow Q(s, a) + \alpha \bigl[r + \gamma Q(s', a') - Q(s, a)\bigr]$$
  *(Requires picking the actual next action $a'$ first—hence the tuple `S, A, R, S', A'`!)*

- **Q-learning (Watkins, 1989 — off-policy — learns $Q^*$ directly regardless of exploratory behaviour!):**
  $$Q(s, a) \leftarrow Q(s, a) + \alpha \bigl[r + \gamma \max_{a'} Q(s', a') - Q(s, a)\bigr]$$

> [!picture] The cliff-walking classic
> Walking right along a cliff edge gives the shortest path—unless an $\epsilon$-greedy exploration slip drops you off the cliff (`-100`). **SARSA** learns the **safe upper path** away from the cliff (accounting for its own clumsiness!). **Q-learning** learns the **optimal tightrope path** right along the cliff edge (assuming zero slips once $\epsilon = 0$)!

```pseudo
// Tabular Q-learning
init Q[s, a] = 0
for each episode:
    s = env.reset()
    while not done:
        a = epsilon_greedy(Q, s, eps)
        s_next, r, done = env.step(a)
        target = r if done else r + gamma * max(Q[s_next, :])
        Q[s, a] += alpha * (target - Q[s, a])
        s = s_next
```

### Scaling up: Deep Q-Networks (DQN)

Real environments (Atari pixels, robotics) have far too many states for a lookup table! **DQN (Mnih et al., 2015)** approximates $Q(s, a; \theta)$ with a neural network (e.g. a CNN reading stacked frames) minimising squared TD error.

Naive deep Q-learning diverges violently! DQN added **two crucial stabilisers**:
1. **Experience Replay Buffer:** Store transitions $(s, a, r, s', \text{done})$ in a large circular buffer and sample **random mini-batches**. This breaks the fatal temporal correlation between consecutive frames and lets each experience be reused many times!
2. **Frozen Target Network ($\theta^-$):** Compute the TD target using a separate lagged copy $Q(s', a'; \theta^-)$ synced from $\theta$ every $C$ steps—stopping the network from chasing its own rapidly moving tail!

*(**Double DQN** fixes Q-learning's **max-overestimation bias** by picking $a^* = \arg\max_{a'} Q(s', a'; \theta)$ with the online net, then *evaluating* $Q(s', a^*; \theta^-)$ with the target net!)*

> [!pause] Check your understanding
> In Q-learning, why does updating `Q(s, a)` with a random `done = True` transition omit `gamma * max(Q[s_next])`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because the episode has **ended**—there are no future rewards after a terminal state ($V(\text{terminal}) = 0$ by definition)! Including a bootstrapped guess would leak garbage values backward through the entire table.
> </details>
