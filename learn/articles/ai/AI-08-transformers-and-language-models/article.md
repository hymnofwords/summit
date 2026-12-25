## The 60-second version

The **Transformer** replaces sequential RNN recurrence entirely with **self-attention**, allowing *every* token in a sequence to attend to every other token simultaneously in parallel on GPUs. **Scaled dot-product attention** computes $\text{softmax}(QK^\top / \sqrt{d_k})V$; **multi-head attention** runs several independent subspaces at once so syntax, coreference, and semantics can be tracked together ([[AI-08.01]]).

Because attention alone is **permutation-equivariant**, Transformers inject order via **positional encodings**—originally sinusoids, now typically **RoPE (Rotary Position Embeddings)**—inside stacked residual blocks of **Pre-LayerNorm/RMSNorm**, attention, and **MLP/SwiGLU** feed-forward layers ([[AI-08.02]]).

Text enters through subword **tokenisers (BPE)**; **decoder-only LLMs** train by causal next-token prediction, and **KV caching** avoids recomputing past keys/values during generation, slashing per-token decode work from $O(T^2)$ to $O(T)$ ([[AI-08.03]]). Finally, a raw base model becomes a helpful assistant via **SFT** (supervised fine-tuning) and preference alignment (**RLHF/PPO** or **DPO**) ([[AI-08.04]]).

## Use this when

**Training or deploying modern NLP, code, audio, or multimodal models** (LLMs, BERT encoders, Vision Transformers) ([[AI-08.01]], [[AI-08.02]]).

**Optimising LLM inference latency and GPU VRAM**—calculate KV cache size, batching throughput, and FlashAttention benefits ([[AI-08.03]]).

**Aligning a pretrained base model** to follow instructions safely using SFT, RLHF, or DPO ([[AI-08.04]]).

**Not this topic:** ultra-long streaming contexts with tiny fixed memory where quadratic attention $O(T^2)$ dominates may favour sliding-window attention, state-space models (Mamba), or hybrid designs.

### Which earlier word matters?

Read the sentence The keys to the cabinet are missing. Just before are, the nearest noun is singular. How could a model use keys even though cabinet is closer?

In self-attention, a position forms a query and earlier positions offer keys and values. Matching the query to each key gives weights for combining the values. That lets a distant word contribute strongly to the representation used for prediction. Different heads can combine different clues, so one attention pattern need not explain the entire choice.

## When you're stuck on a problem like this

1. **Always double-check the causal mask!** Set upper-triangular future scores to $-\infty$ *before* softmax—setting them to `0` after dot product turns into non-zero probability (`exp(0) = 1`)! ([[AI-08.01]]).
2. **Remember where VRAM goes in LLM serving:** weights + activations + **KV cache** (`2 * n_layers * n_kv_heads * d_head * seq_len * bytes`). Use GQA (Grouped-Query Attention) to shrink it! ([[AI-08.03]]).
3. **Training unstable at large depth?** Use **Pre-Norm** (`x + Attn(Norm(x))`), **QK-Norm**, warmup + cosine LR decay, and AdamW ([[AI-08.02]], [[AI-06.03]]).
4. **Model repeats itself or outputs gibberish at inference?** Tune `temperature`, `top-p` (nucleus sampling), or check for missing EOS/chat-template tokens!

### Three classic pitfalls

**Forgetting the $1/\sqrt{d_k}$ scaling factor.** Without it, dot-product variance grows as $d_k$, pushing softmax into flat saturated corners with near-zero gradients!

**Thinking LLMs read characters directly.** BPE subword tokens cause classic quirks (counting letters in `"strawberry"`, splitting arithmetic digits awkwardly).

**Confusing SFT with RLHF/DPO.** Pretraining builds broad world knowledge; SFT teaches *format and instruction following*; RLHF/DPO teaches *preference and judgment* between plausible responses.

## Cheat card

| component | formula / complexity |
|---|---|
| Scaled dot-product attention | $\text{softmax}\!\left(\frac{QK^\top}{\sqrt{d_k}} + M\right) V$ — $O(T^2 d)$ compute |
| Multi-head attention | $\text{Concat}(\text{head}_1, \dots, \text{head}_h)\, W^O$ |
| Encoder vs Decoder | BERT: bidirectional; GPT/LLaMA: causal mask; T5: both |
| Modern LLM block | RMSNorm $\to$ GQA + RoPE $\to$ residual $\to$ RMSNorm $\to$ SwiGLU $\to$ residual |
| Attention memory (naive vs Flash) | naive $O(T^2)$ HBM; FlashAttention $O(T)$ HBM via SRAM tiling |
| KV cache per token | $2 \cdot L \cdot n_{\text{kv}} \cdot d_{\text{head}} \cdot b$ bytes |
| DPO objective | $-\log \sigma\!\left(\beta \log \frac{\pi_\theta(y_w|x)}{\pi_{\text{ref}}(y_w|x)} - \beta \log \frac{\pi_\theta(y_l|x)}{\pi_{\text{ref}}(y_l|x)}\right)$ |

**Check you have it.** You should be able to derive why scaling by $1/\sqrt{d_k}$ keeps variance at `1`, explain why KV caching drops decode FLOPs dramatically, compute KV cache memory for a 7B model, and contrast RLHF (reward model + PPO) with DPO.
