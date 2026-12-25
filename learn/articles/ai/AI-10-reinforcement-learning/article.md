## The 60-second version

In **reinforcement learning (RL)**, an agent interacts with an unknown environment—observing states, taking actions, receiving scalar rewards—to maximise cumulative discounted return. **Value-based RL** rests on **Bellman equations** relating $V(s)$ and the action-value function **$Q(s, a)$** ([[AI-10.01]]).

Without knowing transition probabilities $P$, **temporal-difference (TD)** methods bootstrap from their own current estimates. **Q-learning** learns $Q^*$ **off-policy** using $\max_{a'} Q(s', a')$; scaling to pixels produces **DQN** with **experience replay** and a frozen **target network** ([[AI-10.02]]).

When actions are continuous or stochastic policies matter, **policy gradients (REINFORCE)** climb $\nabla_\theta J(\theta)$ directly. Subtracting a learned value **baseline** gives **actor-critic**; **PPO** adds a clipped surrogate ratio so a single bad step cannot collapse the policy ([[AI-10.03]]). Finally, **Monte Carlo Tree Search (MCTS)** combines UCB1 exploration with neural priors/values—powering **AlphaGo / AlphaZero** and modern planning agents ([[AI-10.04]]).

## Use this when

**Optimising sequential decisions where feedback is delayed** (games, robotics, control, resource scheduling, LLM reasoning/RLHF) ([[AI-10.01]], [[AI-10.03]]).

**Discrete action spaces with fast simulators**—start with **Q-learning / DQN** ([[AI-10.02]]).

**Continuous control or robust general-purpose RL**—reach for **PPO** (on-policy) or **SAC** (off-policy) ([[AI-10.03]]).

**Deterministic/known-rules games where lookahead pays off enormously**—use **MCTS** with learned policy/value networks ([[AI-10.04]]).

**Not this topic:** if you have static labelled `(input, optimal_action)` pairs, just run supervised learning (far simpler and orders of magnitude more sample-efficient!).

### A reward worth waiting for

One action gives four points and ends the game. Another gives zero now and ten points one step later. Which should an agent choose if it values a future point at half a present point?

The delayed ten is worth five today, so waiting wins. With a discount factor of one quarter it is worth only two and a half, so the immediate four wins. The rewards never changed. The discount factor tells you how strongly the agent values consequences that arrive later.

## When you're stuck on a problem like this

1. **Always verify the reward function first!** RL optimises *literally* what you reward—never what you meant (reward hacking!).
2. **Test on a tiny toy environment (`CartPole` / 4×4 gridworld)** before launching a costly run.
3. **Check exploration vs exploitation:** decaying $\epsilon$-greedy (Q-learning), entropy bonus (PPO), or UCB exploration constant $c_{\text{puct}}$ (MCTS) ([[AI-10.02]], [[AI-10.04]]).
4. **Watch the deadly triad in off-policy deep RL:** function approximation + bootstrapping + off-policy updates can diverge—use target networks, replay buffers, and small LRs ([[AI-10.02]]).

### Three classic pitfalls

**Evaluating on the training seed or reporting a single RL seed.** RL variance across random seeds is notorious; always report mean/spread across 3–5+ seeds!

**Using plain REINFORCE without a baseline.** Raw return variance makes gradients wildly noisy and training slow—subtract $V(s)$ (advantage $A(s, a)$) always!

**Forgetting target networks in DQN.** Updating the weights that produce *both* $Q(s, a)$ and its target $r + \gamma \max Q(s', a')$ chases a moving target and oscillates violently!

## Cheat card

| algorithm | type | key update / objective |
|---|---|---|
| SARSA | on-policy TD | $Q(s,a) \mathrel{+}= \alpha [r + \gamma Q(s', a') - Q(s,a)]$ |
| Q-learning | off-policy TD | $Q(s,a) \mathrel{+}= \alpha [r + \gamma \max_{a'} Q(s', a') - Q(s,a)]$ |
| DQN | deep Q-learning | replay buffer + frozen target net $Q_{\theta^-}$ |
| Policy Gradient | on-policy actor | $\nabla_\theta J = \mathbb{E}[\nabla_\theta \log \pi_\theta(a|s) \cdot A(s,a)]$ |
| PPO clip | trust-region actor | $\min(r_t A_t,\; \text{clip}(r_t, 1-\epsilon, 1+\epsilon) A_t)$ |
| MCTS (UCT) | tree planning | $\arg\max_a \left[Q(s,a) + c \sqrt{\frac{\ln N(s)}{N(s,a)}}\right]$ |

**Check you have it.** You should be able to contrast on-policy SARSA vs off-policy Q-learning, explain why DQN needs experience replay + target networks, write the PPO clipped objective, and list the four phases of MCTS.
