---
id: AI-07.04
title: "Sequence-to-sequence and attention"
level: L6
hard: true
prereqs: ["AI-07.03"]
cues: ["seq2seq", "encoder-decoder", "Bahdanau attention", "Luong attention", "information bottleneck", "teacher forcing", "beam search", "BLEU score", "context vector"]
---

> [!story] Translating a novel using a single sticky note
> Early machine translation (**seq2seq**) compressed an entire 60-word German sentence into **one single fixed-size vector** $h_T$, handed that sticky note to a decoder, and told it *"now write the entire French translation!"* Short sentences worked fine; long sentences collapsed—the final vector simply couldn't remember every detail from the beginning! **Attention** let the decoder look back directly at *every* source word whenever it needed it.

### The encoder–decoder (seq2seq) architecture

Given a variable-length input sequence $(x_1, \dots, x_S)$ and target sequence $(y_1, \dots, y_T)$:
- **Encoder RNN:** reads input tokens and produces hidden states $h_1, \dots, h_S$.
- **Decoder RNN:** generates target tokens one at a time, starting from `<BOS>` until emitting `<EOS>`.
- **Teacher forcing (training):** feed the *ground-truth* previous token $y_{t-1}$ into the decoder at step $t$ instead of the decoder's own guess $\hat{y}_{t-1}$. (Speeds convergence dramatically, though introduces mild *exposure bias* between training and free-running inference!)

### Breaking the bottleneck: attention (Bahdanau 2014)

At every decoding step $t$, instead of reusing one static final vector $h_S$, let the decoder query **all** encoder states $\{h_1, \dots, h_S\}$ dynamically:

1. **Alignment scores:** compare decoder state $s_{t-1}$ (or $s_t$) against every encoder state $h_i$:
   - *Additive (Bahdanau):* $e_{t,i} = v^\top \tanh(W_s s_{t-1} + W_h h_i)$
   - *Multiplicative (Luong dot-product):* $e_{t,i} = s_t^\top W h_i$ (or plain dot product $s_t^\top h_i$!)
2. **Attention weights** (a probability distribution summing to 1 over source positions):
   $$\alpha_{t,i} = \frac{\exp(e_{t,i})}{\sum_{j=1}^S \exp(e_{t,j})}$$
3. **Context vector** (weighted average of encoder states):
   $$c_t = \sum_{i=1}^{S} \alpha_{t,i}\, h_i$$
4. Combine $c_t$ with $s_t$ to predict the distribution over the next target token $P(y_t \mid y_{<t}, x)$.

> [!picture] Soft differentiable lookup table
> Attention acts like a smooth Python dictionary! The decoder sends a **Query** ($s_t$), matches it against every source position's **Key** ($h_i$) to get relevance weights $\alpha_{t,i}$, and retrieves the weighted sum of **Values** ($h_i$). When translating word 5 ("`chat`"), $\alpha$ puts ~95% weight straight onto `"cat"`—even if `"cat"` sat 40 words back!

### Decoding strategies at inference time

- **Greedy decoding:** pick $\arg\max_w P(w \mid y_{<t}, x)$ at each step—fast, often misses globally better sentences.
- **Beam search (width $B$, e.g. 4–8):** keep the top $B$ highest log-probability partial sequences at every step, expanding each and pruning back to top $B$ (with length normalisation so shorter outputs aren't unfairly favoured).
- *(Evaluation for translation: **BLEU** measures clipped $n$-gram precision with a brevity penalty—imperfect for meaning, yet fast and standard.)*

### One giant leap left...

Notice attention removed the fixed-size bottleneck **and** created direct $O(1)$ gradient shortcuts between distant encoder and decoder tokens! In 2017, Vaswani et al. asked a audacious question: *"Wait—if attention works this well, do we even need the RNNs at all?"* That question gave birth to the **Transformer** ([[AI-08]]).

> [!pause] Check your understanding
> In cross-attention over a 20-token source sentence, what must the attention weights $\alpha_{t,1}, \dots, \alpha_{t,20}$ sum to, and why?
>
> <details class="answer">
> <summary>Show answer</summary>
> Exactly **`1.0`**, because they are produced by `softmax(e_t)` across the source positions—ensuring the context vector $c_t$ is a convex combination (weighted average) of encoder states regardless of sentence length!
> </details>
