---
id: AI-08.03
title: "Tokenisation, pretraining and KV caching"
level: L6
hard: false
prereqs: ["AI-08.02"]
cues: ["tokenisation", "BPE", "byte-pair encoding", "next-token prediction", "scaling laws", "Chinchilla", "KV cache", "prefill vs decode", "temperature top-p sampling", "perplexity"]
---

> [!story] Turning raw text into a river of integers
> Neural networks multiply matrices of floats—they cannot read Unicode strings. Word-level vocabularies break on every typo or new variable name (`<UNK>`); character-level sequences stretch 5× too long for quadratic attention. **Subword tokenisation (BPE)** strikes the exact sweet spot: common words become 1 integer, rare words split cleanly into meaningful pieces (`un` + `believe` + `able`)!

### Byte-Pair Encoding (BPE) tokenisation

1. Start from base **bytes** (256 tokens—guarantees **zero** `<UNK>` errors on any language, emoji, or code!).
2. Repeatedly count the **most frequent adjacent pair** of tokens across the training corpus, mint a new token ID for their merge, and replace all occurrences.
3. Stop at target vocabulary size $V$ (typically $32{,}000$ to $128{,}000$ tokens—larger vocab shortens sequences, slightly enlarges the embedding/output matrix).

*(Average compression: roughly 1 token $\approx 0.75$ English words $\approx 4$ characters. Note whitespace matters: `" hello"` and `"hello"` get distinct IDs!)*

### Pretraining objective & scaling laws

A decoder-only LLM simply predicts the **next token** across trillions of tokens of text/code using cross-entropy loss ([[AI-04.03]])—**self-supervised learning**, needing zero human labels!

$$\mathcal{L} = -\frac{1}{T} \sum_{t=1}^{T} \log P_\theta(x_t \mid x_1, \dots, x_{t-1})$$

Exponentiating loss gives **perplexity** ($\text{PPL} = e^{\mathcal{L}}$): roughly the model's effective "branching factor" of uncertainty per token!

**Chinchilla scaling laws (Hoffmann et al., 2022):** Under a fixed compute budget ($C \approx 6 N D$ FLOPs for $N$ parameters and $D$ tokens), compute-optimal training scales model size and data *equally*: roughly **$D \approx 20 \cdot N$ tokens** (e.g. ~140B tokens for a 7B model—though modern inference-heavy models deliberately **over-train** smaller models on *trillions* of tokens so serving is cheaper!).

### Fast generation: KV caching (prefill vs decode)

Generating token $t$ autoregressively needs `K` and `V` vectors from *every* prior token $1 \dots t-1$. Recomputing them from scratch on every generated token wastes **$O(T^2)$ redundant projections** per reply!

**The KV cache** stores past layers' `K` and `V` tensors in GPU VRAM:
- **Prefill phase (prompt):** process all $P$ prompt tokens in parallel (compute-bound, saturates GPU tensor cores!), filling the KV cache.
- **Decode phase (generation):** feed only the **single newest token** $x_t$, compute only its `q_t, k_t, v_t`, append `k_t, v_t` to the cache, and attend `q_t` against the cached `K, V` (memory-bandwidth-bound!).

#### Exact KV cache memory formula

$$\text{KV bytes} = 2 \times L \times n_{\text{kv}} \times d_{\text{head}} \times T \times \text{bytes\_per\_elem}$$

*(Factor `2` for Key + Value!)* Example: a 32-layer model (`L=32`) with 8 KV heads (`GQA`), `d_head=128`, `fp16` (`2` bytes), at context `T = 8192`:
`2 * 32 * 8 * 128 * 8192 * 2 = 1.07 GB` **per single request**! Batch 32 users and the KV cache alone eats **34 GB**—which is why **PagedAttention (vLLM)**, GQA, and KV quantisation are essential in production!

### Sampling controls at inference

- **Temperature $\tau$:** divide logits by $\tau$ before softmax. $\tau \to 0$ becomes deterministic greedy decoding; $\tau > 1$ flattens probabilities (more creative / chaotic).
- **Top-$k$ / Top-$p$ (nucleus sampling):** keep only the top $k$ tokens (or smallest set whose cumulative probability $\ge p$, e.g. `0.95`), renormalise, and sample—clipping the weird low-probability tail!

> [!pause] Check your understanding
> If a model doubles its context length $T$ from `4k` to `8k` tokens during serving, what happens to the **KV cache memory** per request (assuming full attention, no sliding window)?
>
> <details class="answer">
> <summary>Show answer</summary>
> It **doubles** ($O(T)$ linear scaling in context length per request)! Note that attention *compute* during prefill grows $4\times$ ($O(T^2)$), while KV cache storage grows linearly ($2\times$).
> </details>
