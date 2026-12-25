---
id: AI-08.04
title: "Fine-tuning, RLHF and DPO"
level: L6
hard: true
prereqs: ["AI-08.03"]
cues: ["SFT", "supervised fine-tuning", "LoRA", "QLoRA", "RLHF", "reward model", "PPO", "DPO", "direct preference optimization", "alignment", "catastrophic forgetting"]
---

> [!story] Turning a chaotic autocomplete engine into a helpful assistant
> A freshly pretrained base LLM has read half the internet, yet ask it *"What is the capital of France?"* and it might reply *"What is the capital of Germany? What is the capital of Spain?"*—completing a quiz worksheet instead of answering! **Post-training** turns raw text completion into a safe, accurate, instruction-following assistant.

### Stage 1: Supervised Fine-Tuning (SFT) & LoRA

Train the base model with the *exact same* next-token cross-entropy loss on curated `(instruction, ideal_response)` pairs—typically **masking the loss on prompt tokens** so gradients only train the assistant's answers! SFT needs far less data than pretraining (thousands to millions of high-quality examples), with a much smaller learning rate to avoid **catastrophic forgetting**.

**LoRA (Low-Rank Adaptation, Hu et al. 2021):** Fine-tuning all 70B weights requires massive AdamW optimizer memory. LoRA **freezes** the base matrix $W_0 \in \mathbb{R}^{d \times k}$ and learns only a tiny low-rank update:

$$W = W_0 + \frac{\alpha}{r}\, B A \qquad (B \in \mathbb{R}^{d \times r},\; A \in \mathbb{R}^{r \times k},\; r \ll \min(d, k))$$

With rank $r = 16$ on a $4096 \times 4096$ matrix, LoRA trains only **0.8%** of the parameters—and merges back into $W_0$ with **zero inference latency overhead**! (**QLoRA** additionally quantises frozen $W_0$ to 4-bit NormalFloat, letting you fine-tune massive models on a single consumer GPU!)

### Stage 2: RLHF (Reinforcement Learning from Human Feedback)

SFT mimics demonstrations, yet cannot easily teach *"between two fluent answers, which one is more honest, concise, and harmless?"* **RLHF (InstructGPT / Christiano et al.)** runs three steps:

1. **Collect preference pairs:** Given prompt $x$, sample two responses $(y_w, y_l)$ and have annotators mark which one **wins** ($y_w \succ y_l$).
2. **Train a Reward Model $r_\phi(x, y)$:** Fit a scalar reward head using the **Bradley–Terry pairwise ranking loss**:
   $$\mathcal{L}_{\text{RM}} = -\mathbb{E}\bigl[\log \sigma\bigl(r_\phi(x, y_w) - r_\phi(x, y_l)\bigr)\bigr]$$
3. **Optimise policy $\pi_\theta$ with PPO ([[AI-10.03]]):** Maximise reward minus a **KL-divergence leash** keeping the model close to the SFT reference policy $\pi_{\text{ref}}$ so it doesn't **reward-hack** by outputting gibberish that fools $r_\phi$!
   $$\max_\theta\; \mathbb{E}_{y \sim \pi_\theta(\cdot|x)}\bigl[r_\phi(x, y)\bigr] - \beta\, D_{\text{KL}}\bigl(\pi_\theta(\cdot|x) \,\|\, \pi_{\text{ref}}(\cdot|x)\bigr)$$

### Direct Preference Optimization (DPO)

RLHF/PPO requires keeping *four* models in memory simultaneously (policy, reference, reward, critic) and tuning finicky RL hyperparameters. **DPO (Rafailov et al., 2023)** showed mathematically that the optimal KL-constrained policy induces an **exact closed-form implicit reward** $r(x, y) = \beta \log \frac{\pi_\theta(y|x)}{\pi_{\text{ref}}(y|x)}$!

Plugging that straight into Bradley–Terry eliminates the separate reward model and RL loop completely—just a clean **supervised classification loss** on preference pairs $(x, y_w, y_l)$:

$$\mathcal{L}_{\text{DPO}}(\theta) = -\mathbb{E}\!\left[\log \sigma\!\left(\beta \log \frac{\pi_\theta(y_w \mid x)}{\pi_{\text{ref}}(y_w \mid x)} - \beta \log \frac{\pi_\theta(y_l \mid x)}{\pi_{\text{ref}}(y_l \mid x)}\right)\right]$$

Intuitively, DPO pushes up the log-probability of the preferred answer $y_w$ *relative to $\pi_{\text{ref}}$*, and pushes down the rejected answer $y_l$! *(Related modern advances like **GRPO** skip the critic and train reasoning models directly on verifiable math/code rewards!)*

> [!pause] Check your understanding
> In RLHF, why is the KL-divergence penalty $\beta\, D_{\text{KL}}(\pi_\theta \| \pi_{\text{ref}})$ essential? What happens if you set $\beta = 0$?
>
> <details class="answer">
> <summary>Show answer</summary>
> Without the KL leash ($\beta = 0$), the policy quickly drifts away from coherent natural language and exploits quirks in the imperfect reward model (**Goodhart's law / reward hacking**)—scoring sky-high on $r_\phi$ while producing repetitive, unhelpful, or nonsensical text!
> </details>
