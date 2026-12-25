---
id: AI-10.03
title: "Policy gradients, actor-critic and PPO"
level: L6
hard: true
prereqs: ["AI-10.02", "AI-06.03"]
cues: ["policy gradient", "REINFORCE", "score function estimator", "log-derivative trick", "actor-critic", "A2C", "GAE", "PPO", "proximal policy optimization", "clipped surrogate objective"]
---

> [!story] Teaching probabilities directly instead of scoring every action
> Q-learning struggles when actions are **continuous** (like steering a robot arm to any angle in $[-180^\circ, 180^\circ]$—you can't take `argmax` over infinitely many actions!) or when the optimal strategy is **stochastic** (like Rock-Paper-Scissors). **Policy gradient** methods parameterise the policy $\pi_\theta(a \mid s)$ directly and nudge $\theta$ to make high-return actions *more probable*!

### The Policy Gradient Theorem & REINFORCE

Define objective $J(\theta) = \mathbb{E}_{\tau \sim \pi_\theta}[R(\tau)]$. Even though environment dynamics $P(s' \mid s, a)$ are **unknown and non-differentiable**, the **log-derivative trick** ($\nabla_\theta p = p\, \nabla_\theta \log p$) eliminates $P$ completely!

$$\nabla_\theta J(\theta) = \mathbb{E}_{\tau \sim \pi_\theta}\!\left[\sum_{t=0}^{T} \nabla_\theta \log \pi_\theta(a_t \mid s_t) \cdot \Psi_t\right]$$

Intuition: increase the log-probability of actions that led to high return $\Psi_t$, and decrease it for bad actions!
- **REINFORCE:** uses raw reward-to-go $\Psi_t = G_t = \sum_{k=0}^\infty \gamma^k r_{t+k+1}$. *Unbiased, yet catastrophically high variance!*

### Actor–Critic: cutting variance with a baseline

Subtracting any state-dependent baseline $b(s_t)$ keeps the gradient **strictly unbiased** while slashing variance enormously! Choose $b(s_t) = V_\phi(s_t)$ (learned by a second head/network, the **critic**), and use the **advantage estimate** $\hat{A}_t$:

- **Actor ($\pi_\theta$):** updates policy using $\nabla_\theta \log \pi_\theta(a_t \mid s_t)\, \hat{A}_t$.
- **Critic ($V_\phi$):** regresses toward observed returns (minimising TD error / MSE).

In practice, **GAE (Generalised Advantage Estimation)** smoothly blends low-variance 1-step TD errors with unbiased multi-step Monte Carlo returns via parameter $\lambda \in [0, 1]$ (typically `0.95`)!

### PPO (Proximal Policy Optimization — Schulman et al., 2017)

Plain policy gradients are dangerously fragile: **one oversized step** ruins the policy, causing future rollouts to collect awful data from which the agent never recovers!

**PPO** measures how far the new policy has drifted from the data-collection policy $\pi_{\theta_{\text{old}}}$ via the probability ratio:

$$r_t(\theta) = \frac{\pi_\theta(a_t \mid s_t)}{\pi_{\theta_{\text{old}}}(a_t \mid s_t)}$$

And maximises the **clipped surrogate objective** (typically $\epsilon = 0.2$):

$$L^{\text{CLIP}}(\theta) = \mathbb{E}_t\!\left[\min\!\Bigl(r_t(\theta)\, \hat{A}_t,\;\; \text{clip}\bigl(r_t(\theta),\; 1 - \epsilon,\; 1 + \epsilon\bigr)\, \hat{A}_t\Bigr)\right]$$

> [!why] What clipping does cleanly
> - If $\hat{A}_t > 0$ (good action): reward pushes $r_t$ *up*, **stopping at $1 + \epsilon$** (no greedy 100× jumps!).
> - If $\hat{A}_t < 0$ (bad action): reward pushes $r_t$ *down*, **stopping at $1 - \epsilon$**!
>
> That lets PPO safely perform **multiple epochs of mini-batch updates** on the same collected batch—combining simplicity, robustness, and strong performance across robotics, games, and **RLHF** ([[AI-08.04]])!

*(Add an **entropy bonus** $c_2 H(\pi_\theta)$ to keep the actor exploring instead of collapsing prematurely to a deterministic habit!)*

> [!pause] Check your understanding
> Suppose for a **good** action ($\hat{A}_t = +2.0$) in PPO with $\epsilon = 0.2$, the ratio has already grown to $r_t = 1.5$. What is the value inside `min(...)`, and what is its gradient with respect to $\theta$?
>
> <details class="answer">
> <summary>Show answer</summary>
> Unclipped: `1.5 * 2.0 = 3.0`. Clipped: `1.2 * 2.0 = 2.4`. Taking `min` selects **`2.4`** (flat constant!), so the **gradient is `0`**—stopping the policy from pushing that action any further in this update!
> </details>
