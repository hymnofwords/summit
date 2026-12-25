---
id: AI-10.04
title: "Monte Carlo tree search and model-based RL"
level: L6
hard: false
prereqs: ["AI-10.01", "AI-02.03"]
cues: ["MCTS", "Monte Carlo tree search", "UCT", "PUCT", "AlphaGo", "AlphaZero", "MuZero", "model-based RL", "Dyna", "self-play"]
---

> [!story] How Go fell a decade ahead of schedule
> In Go ($19 \times 19$), the branching factor is $b \approx 250$—destroying minimax/alpha-beta search ([[AI-02.03]])! **Monte Carlo Tree Search (MCTS)** abandoned exhaustive fixed-depth trees and instead built an *asymmetric* search tree that spends most of its compute zooming deep down the **most promising** lines. Combined with neural nets in **AlphaGo / AlphaZero**, it mastered Chess, Shogi, and Go purely through **self-play**!

### The four phases of MCTS

Starting from the current game state as the root, repeat thousands of simulations within the time budget:

1. **Selection:** Walk down the existing tree from the root, picking at each internal node the child maximising **UCT (Upper Confidence bounds applied to Trees)** (an extension of UCB1 from [[AI-10.01]]):
   $$a^* = \arg\max_a \left[\underbrace{Q(s, a)}_{\text{exploitation}} + \underbrace{c \sqrt{\frac{\ln N(s)}{N(s, a)}}}_{\text{exploration}}\right]$$
   where $Q(s, a)$ is mean win rate, $N(s)$ is parent visits, and $N(s, a)$ is child visits.
2. **Expansion:** Upon reaching a node with an untried move, add one new child node to the tree.
3. **Simulation (Rollout) — *or Neural Value*:** Classic MCTS plays random moves until the game ends to score win/loss (`+1`/`0`). **AlphaZero** replaces slow random rollouts with a single neural network forward pass returning **both** policy prior $P(s, a)$ and value estimate $v_\theta(s) \in [-1, 1]$!
4. **Backpropagation:** Walk back up the visited path to the root, incrementing visit counts $N(s, a)$ and updating running mean values $Q(s, a)$ (remembering to flip the sign at opponent turns in two-player zero-sum games!).

When time runs out, pick the root action with the **highest visit count $N(s, a)$** (far more robust than highest raw average $Q$!).

*(AlphaZero modifies the exploration term to **PUCT**: $Q(s, a) + c_{\text{puct}}\, P(s, a) \frac{\sqrt{N(s)}}{1 + N(s, a)}$, focusing search immediately on moves favoured by the policy net!)*

### Self-play: policy iteration with a superhuman teacher

AlphaZero bootstraps from **zero human games**:
1. Play self-play games using **MCTS** guided by the current network $(p_\theta, v_\theta)$. The MCTS visit counts $\pi_{\text{MCTS}}$ act as a *much stronger* improved policy than raw $p_\theta$!
2. Train the network to **predict the MCTS search output** ($\pi_{\text{MCTS}}$ via cross-entropy + true game outcome $z \in \{-1, +1\}$ via MSE)!
3. Repeat: smarter network $\to$ stronger MCTS $\to$ even smarter network!

### Model-based RL (learning the rules too!)

Model-free RL (DQN, PPO) burns millions of real environment steps. **Model-based RL** learns an approximate world model $\hat{P}(s', r \mid s, a)$ from experience, then plans or generates "imagined" rollouts inside that learned model (**Dyna**)!
- **MuZero (Schrittwieser et al., 2020):** Doesn't even need the game rules! It learns a latent dynamics model purely predicting future **rewards, values, and policies**, matching AlphaZero on Chess/Go *and* beating humans on Atari from pixels!

> [!pause] Check your understanding
> At the end of MCTS search, why is choosing the root move with the **most visits $N(s, a)$** usually safer than choosing the move with the highest average $Q(s, a)$?
>
> <details class="answer">
> <summary>Show answer</summary>
> A rare move visited only twice might score `Q = 1.0` purely by luck, while the strongest move visited 5,000 times might score `Q = 0.72` with rock-solid confidence. Because UCT naturally funnels visits onto truly strong lines, high visit count combines both strength and reliability!
> </details>
