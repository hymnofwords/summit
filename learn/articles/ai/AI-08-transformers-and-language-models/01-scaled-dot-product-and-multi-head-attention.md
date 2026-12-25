---
id: AI-08.01
title: "Scaled dot-product and multi-head attention"
level: L5
hard: false
prereqs: ["AI-06.04", "AI-07.03"]
cues: ["self-attention", "scaled dot-product attention", "query key value", "multi-head attention", "causal mask", "FlashAttention", "grouped-query attention", "GQA", "MQA", "attention complexity"]
---

> [!story] Everyone talks to everyone in one hop
> In an RNN, passing a clue from word 1 to word 100 takes 99 sequential telephone-game hops—information blurs and GPUs wait idle. In **self-attention**, all 100 words broadcast what they are looking for (**Query**) and what they offer (**Key**) simultaneously; in a single giant matrix multiply, every word pulls information directly from whichever words match best!

![Transformer decoder block from tokens through causal Q, K, V attention, Add and Norm, FFN, and logits](img/overview.svg)

### Scaled dot-product attention

Given an input matrix of token embeddings $X \in \mathbb{R}^{T \times d_{\text{model}}}$, project each token via learned weight matrices $W_Q, W_K, W_V$ into **Queries** $Q$, **Keys** $K$ (both $\mathbb{R}^{T \times d_k}$), and **Values** $V$ ($\mathbb{R}^{T \times d_v}$):

$$\text{Attention}(Q, K, V) = \text{softmax}\!\left(\frac{Q K^\top}{\sqrt{d_k}} + M\right) V$$

- **Why divide by $\sqrt{d_k}$?** If entries of $q$ and $k$ are independent with mean `0` and variance `1`, their dot product $\sum_{i=1}^{d_k} q_i k_i$ has variance **$d_k$** (standard deviation $\sqrt{d_k}$)! For $d_k = 128$, raw scores swing wildly around $\pm 11$, saturating softmax into near one-hot spikes whose gradients collapse toward `0`. Dividing by $\sqrt{d_k}$ restores unit variance!
- **The causal mask $M$:** In autoregressive (decoder-only) language models, token $t$ may only attend to tokens $\le t$—never future tokens! Set $M_{i,j} = -\infty$ for all $j > i$ and `0` otherwise *before* softmax, so `exp(-∞) = 0` cleanly zeroes out future probabilities!

### Multi-head attention (MHA)

One attention head computes one weighted average per token—it struggles to simultaneously track *"who is the pronoun's subject?"*, *"which verb governs the clause?"*, and *"what's the exact previous occurrence of this variable name?"*

**Multi-head attention** splits $d_{\text{model}}$ into $h$ parallel heads (each of dimension $d_k = d_{\text{model}} / h$), runs attention independently in each subspace, concatenates their outputs, and mixes via $W_O$:

$$\text{MHA}(X) = \text{Concat}(\text{head}_1, \dots, \text{head}_h)\, W_O, \qquad \text{head}_i = \text{Attention}(X W_i^Q, X W_i^K, X W_i^V)$$

Total FLOPs roughly equal a *single* full-width head, yet expressiveness skyrockets!

### Modern speed & memory variants

- **Multi-Query Attention (MQA) & Grouped-Query Attention (GQA):** Standard MHA gives every query head its own K and V heads—making the **KV cache** ([[AI-08.03]]) huge during inference! GQA (used in LLaMA-3, Mistral, Gemma) lets groups of e.g. 4–8 query heads *share* one K/V head, slashing KV cache memory by **4–8×** with virtually zero quality loss!
- **FlashAttention (Dao et al., 2022):** Materialising the full $T \times T$ attention matrix in slow GPU global memory (HBM) kills speed on long contexts! FlashAttention fuses `QK^T -> softmax -> *V` inside tiny, ultra-fast on-chip **SRAM** tiles using **online softmax** rescaling—returning the *exact same mathematical output* with **$O(T)$ memory** instead of $O(T^2)$ and 2–4× wall-clock speedup!

> [!pause] Check your understanding
> For a sequence of length $T = 4096$ tokens and $d = 128$, why is computing `softmax(QK^T / √d) V` mathematically quadratic in $T$, and how does FlashAttention avoid $O(T^2)$ GPU memory?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because $QK^\top$ produces a **$T \times T$** score matrix ($4096^2 \approx 16.7\text{M}$ entries per head per batch item!), compute is always $O(T^2 d)$. FlashAttention avoids *storing* that full matrix in GPU HBM by tiling blocks of $Q, K, V$ into fast SRAM and accumulating the softmax normalisation running max/sum on the fly—using only $O(T)$ memory!
> </details>
