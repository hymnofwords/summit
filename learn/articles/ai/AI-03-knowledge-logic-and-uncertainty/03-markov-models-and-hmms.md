---
id: AI-03.03
title: "Markov models and HMMs"
level: L5
hard: false
prereqs: ["AI-03.02", "DP-01"]
cues: ["Markov chain", "Markov property", "hidden Markov model", "HMM", "forward algorithm", "backward algorithm", "Viterbi algorithm", "Baum-Welch", "filtering smoothing decoding"]
---

> [!story] Hearing muffled footsteps behind a wall
> You can't see whether your robot is in the kitchen, hallway, or bedroom (the **hidden state** $S_t$). You only hear noisy microphone clues: clinking plates, creaking floorboards, silence (the **observations** $O_t$). A **Hidden Markov Model** combines how the robot tends to move with how each room tends to sound, turning noisy clues into a crisp trajectory.

### Markov chains

A discrete-time **Markov chain** models a sequence of states $S_1, S_2, \dots, S_T$ obeying the **first-order Markov property** (the future is conditionally independent of the past given the present):

$$P(S_t \mid S_1, \dots, S_{t-1}) = P(S_t \mid S_{t-1})$$

It is defined by an initial distribution $\pi(s) = P(S_1 = s)$ and a **transition matrix** $A_{i,j} = P(S_t = j \mid S_{t-1} = i)$ (each row sums to 1). Over many steps, an irreducible, aperiodic (ergodic) finite chain converges to a unique **stationary distribution** $\mu$ satisfying $\mu A = \mu$.

### Hidden Markov Models (HMMs)

An **HMM** adds noisy **emissions** $O_t$ generated conditionally independently from the current hidden state $S_t$:
- **Initial probabilities:** $\pi_i = P(S_1 = i)$.
- **Transition model:** $A_{i,j} = P(S_t = j \mid S_{t-1} = i)$.
- **Emission (sensor) model:** $B_j(o) = P(O_t = o \mid S_t = j)$.

The full joint probability of a state path and observation sequence is:

$$P(S_{1:T}, O_{1:T}) = \pi_{S_1} B_{S_1}(O_1) \prod_{t=2}^{T} A_{S_{t-1}, S_t}\, B_{S_t}(O_t)$$

### Three classic HMM inference algorithms (all DP!)

Let $K$ be the number of hidden states and $T$ the sequence length.

1. **Filtering / Likelihood — Forward Algorithm ($O(TK^2)$):**
   Compute $\alpha_t(j) = P(O_{1:t}, S_t = j)$:
   $$\alpha_1(j) = \pi_j B_j(O_1), \qquad \alpha_t(j) = B_j(O_t) \sum_{i=1}^K \alpha_{t-1}(i)\, A_{i,j}$$
   Total sequence likelihood is $P(O_{1:T}) = \sum_{j=1}^K \alpha_T(j)$, and filtering belief is $P(S_t \mid O_{1:t}) \propto \alpha_t$.
   *(Pairing $\alpha_t$ with the **backward pass** $\beta_t(i) = P(O_{t+1:T} \mid S_t = i)$ yields **smoothing**: $P(S_t = i \mid O_{1:T}) \propto \alpha_t(i)\beta_t(i)$!)*

2. **Most Likely State Sequence — Viterbi Algorithm ($O(TK^2)$):**
   Replace **sum** with **max**! Define $v_t(j) = \max_{s_{1:t-1}} P(s_{1:t-1}, S_t = j, O_{1:t})$:
   $$v_t(j) = B_j(O_t) \max_{i=1 \dots K} \bigl[v_{t-1}(i)\, A_{i,j}\bigr]$$
   Store backpointer `bp[t][j] = argmax_i`, and backtrack from `argmax_j v_T(j)` to recover the globally most probable hidden path!

```python
import math
def viterbi_log(obs, states, log_pi, log_A, log_B):
    T = len(obs)
    dp = [{s: log_pi[s] + log_B[s][obs[0]] for s in states}]
    bp = []
    for t in range(1, T):
        cur, prev_ptr = {}, {}
        for s in states:
            best_prev, best_val = max(
                ((p, dp[t-1][p] + log_A[p][s]) for p in states),
                key=lambda x: x[1]
            )
            cur[s] = best_val + log_B[s][obs[t]]
            prev_ptr[s] = best_prev
        dp.append(cur)
        bp.append(prev_ptr)
    path = [max(states, key=lambda s: dp[-1][s])]
    for t in range(T - 2, -1, -1):
        path.append(bp[t][path[-1]])
    return path[::-1]
```

3. **Learning Parameters — Baum–Welch (EM):**
   When transition/emission tables $A, B$ are unknown, alternate **E-step** (forward-backward computes expected transition/emission counts) and **M-step** (re-estimate $A, B$ by normalising those expected counts)—a special case of Expectation–Maximisation ([[AI-09.02]])!

> [!watch] Always use log-probabilities in Viterbi
> Multiplying $T = 1{,}000$ probabilities of size $0.1$ gives $10^{-1000}$, which silently underflows to `0.0` in IEEE 754 float64! Adding `log` probabilities turns products into sums and keeps numbers rock solid.

> [!pause] Check your understanding
> How does the **most likely single state at time $t$** (smoothing $\propto \alpha_t \beta_t$) differ from the **$t$-th state in the Viterbi path**?
>
> <details class="answer">
> <summary>Show answer</summary>
> Smoothing picks the marginal winner at each step independently—which can occasionally pick an **impossible transition** `(s_t, s_{t+1})` with probability 0! Viterbi maximises the probability of the *entire joint sequence*, so every step is guaranteed valid.
> </details>
