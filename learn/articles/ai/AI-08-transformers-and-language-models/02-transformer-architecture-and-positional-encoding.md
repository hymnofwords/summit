---
id: AI-08.02
title: "Transformer architecture and positional encoding"
level: L5
hard: false
prereqs: ["AI-08.01"]
cues: ["Transformer block", "Pre-Norm vs Post-Norm", "SwiGLU", "positional encoding", "sinusoidal encoding", "RoPE", "rotary position embedding", "encoder vs decoder Transformer", "ViT"]
---

> [!story] The blind spot of pure attention
> Feed self-attention `"dog bites man"` and `"man bites dog"`—without extra information, it computes the **exact same set of output vectors** (just swapped in position)! Because dot products and weighted sums ignore order completely, attention is **permutation-equivariant**. Every Transformer needs a way to stamp **where** each token sits.

### Anatomy of a modern Transformer block

Every layer stacks two residual sub-layers—**communication** across tokens (self-attention), then **computation** inside each token independently (feed-forward MLP):

```pseudo
// Modern Pre-Norm Transformer block (e.g. LLaMA / Gemma / Mistral style)
function transformer_block(x):
    x = x + MultiHeadAttention(RMSNorm(x))    // tokens mix information
    x = x + SwiGLU_MLP(RMSNorm(x))            // per-token nonlinear thinking
    return x
```

- **Pre-Norm vs Post-Norm:** The original 2017 paper placed LayerNorm *after* the residual add (`Norm(x + f(x))`), which required delicate LR warmup. Modern LLMs put LayerNorm/RMSNorm *inside* the branch (`x + f(Norm(x))`), keeping a pristine **identity residual stream** straight from embedding to output (just like ResNets in [[AI-07.02]])!
- **SwiGLU FFN:** Original Transformers used `Linear(d -> 4d) -> ReLU -> Linear(4d -> d)`. Modern LLMs use gated **SwiGLU**: `(SiLU(x W_gate) ⊙ (x W_up)) W_down` (hidden width $\approx \frac{8}{3} d$ to keep param count matched), noticeably boosting perplexity per FLOP!

*(Fun fact: ~2/3 of a Transformer's parameters live in the **FFN/MLP matrices**, only ~1/3 in attention projections!)*

### Three flavours of Transformer

| family | attention mask | examples | best suited for |
|---|---|---|---|
| **Encoder-only** | full bidirectional | BERT, RoBERTa, ViT | classification, embeddings, image patches |
| **Decoder-only** | causal (left-to-right) | GPT, LLaMA, Claude, Gemini | generation, reasoning, general-purpose LLMs |
| **Encoder–Decoder** | bidir encoder + causal/cross decoder | T5, Whisper | translation, speech transcription |

### Positional encodings: telling tokens where they are

1. **Sinusoidal (Vaswani 2017 — absolute):** Add fixed sine/cosine waves of geometrically spaced wavelengths directly to token embeddings:
   $$\text{PE}(pos, 2i) = \sin\!\left(\frac{pos}{10000^{2i/d}}\right), \qquad \text{PE}(pos, 2i+1) = \cos\!\left(\frac{pos}{10000^{2i/d}}\right)$$
   Because $\sin(a + b)$ expands linearly, relative offsets $pos + k$ become linear rotations.
2. **Learned absolute embeddings (GPT-2, BERT):** Simply learn a lookup table row per position `0..max_len-1`. Simple, but cannot extrapolate past `max_len`!
3. **RoPE — Rotary Position Embeddings (Su et al. 2021 — modern standard):** Instead of *adding* position to input embeddings, **rotate each pair of coordinates** in Query $q_m$ and Key $k_n$ by angle $m\theta_i$ and $n\theta_i$ right inside attention! Because the inner product of two rotated 2D vectors depends **solely on their angle difference $(m - n)\theta_i$**:
   $$\langle R_m q,\; R_n k \rangle = q^\top R_{n-m} k$$
   RoPE encodes **exact relative distance** cleanly, preserves vector norms, decays naturally at long distance, and extends gracefully via context-scaling tricks (YaRN / NTK-aware scaling)!

> [!pause] Check your understanding
> If you train a BERT-style Transformer with zero positional encodings at all on a bag-of-words sentiment task vs a word-order syntax task, how does each perform?
>
> <details class="answer">
> <summary>Show answer</summary>
> Sentiment ("great movie!" vs "terrible!") still works surprisingly well because word presence carries most of the signal. Word-order syntax ("Alice gave Bob the book" vs "Bob gave Alice the book") fails completely because without positional encodings the model is strictly invariant to shuffling token order!
> </details>
