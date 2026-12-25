---
id: AI-07.03
title: "RNNs, LSTMs and GRUs"
level: L5
hard: false
prereqs: ["AI-06.02"]
cues: ["RNN", "recurrent neural network", "BPTT", "backpropagation through time", "LSTM", "cell state", "forget gate", "GRU", "bidirectional RNN", "vanishing gradient sequence"]
---

> [!story] Reading one word at a time with a notepad
> Imagine reading a mystery novel through a tiny slit showing one word per second, while keeping a fixed-size notepad of summary notes. After each word, you erase parts of your old notes and jot down new clues. That exact loop—**read token $x_t$, update hidden state $h_t$ using the same shared rules**—is a **recurrent neural network (RNN)**.

### Vanilla RNN and BPTT

At each step $t = 1 \dots T$, an RNN updates its hidden state $h_t \in \mathbb{R}^d$ using shared weights $(W_{hh}, W_{xh}, b)$:

$$h_t = \tanh(W_{hh} h_{t-1} + W_{xh} x_t + b), \qquad \hat{y}_t = W_{hy} h_t + b_y$$

To train it, **unroll** the loop across all $T$ time steps and run standard backpropagation—**Backpropagation Through Time (BPTT)** (accumulating gradients into the *same* shared weight matrices across every step!).

**The fatal flaw of vanilla RNNs:** Just like deep layers, backpropagating across $T$ steps multiplies by $W_{hh}^\top$ and $\text{diag}(1 - h_t^2)$ **$T$ times**! Across even 20–50 words (*"The author of the award-winning novels **was**..."*), gradients vanish exponentially—so the network cannot connect early clues to distant predictions!

### LSTM: the additive cell-state conveyor belt

Hochreiter & Schmidhuber (1997) solved vanishing gradients across time by giving the **Long Short-Term Memory (LSTM)** cell a *second* memory track: the **cell state $c_t$**, which runs straight across time with only **elementwise gating** (no repeated matrix multiplies inside the highway!):

1. **Forget gate** (what old memory to erase?): $\quad f_t = \sigma(W_f [h_{t-1}, x_t] + b_f)$
2. **Input gate** (what new info to write?): $\quad i_t = \sigma(W_i [h_{t-1}, x_t] + b_i)$
3. **Candidate memory:** $\quad \tilde{c}_t = \tanh(W_c [h_{t-1}, x_t] + b_c)$
4. **Cell update (additive!):** $\quad c_t = f_t \odot c_{t-1} + i_t \odot \tilde{c}_t$
5. **Output gate** (what to expose as $h_t$?): $\quad o_t = \sigma(W_o [h_{t-1}, x_t] + b_o), \quad h_t = o_t \odot \tanh(c_t)$

> [!why] Why the forget gate changes everything
> When $f_t \approx 1$ (remember!), $\frac{\partial c_t}{\partial c_{t-1}} \approx 1$—gradients cruise backwards across hundreds of steps with almost **zero decay**, just like a ResNet skip connection stretched across time! *(Initialising forget-gate bias `b_f = +1` helps training start in "remember" mode.)*

### GRU and bidirectional RNNs

- **GRU (Gated Recurrent Unit, Cho et al. 2014):** Merges `cell state` and `hidden state` into one vector $h_t$ using just **two gates** (update gate $z_t$ and reset gate $r_t$):
  $$h_t = (1 - z_t) \odot h_{t-1} + z_t \odot \tilde{h}_t$$
  Fewer parameters, faster, and typically matches LSTM accuracy on smaller datasets!
- **Bidirectional RNN (BiLSTM):** Runs one RNN left-to-right ($\vec{h}_t^{\,\rightarrow}$) and another right-to-left ($\vec{h}_t^{\,\leftarrow}$), concatenating them so every position sees *both* past and future context (great for tagging/encoding—impossible for causal text generation!).

**The remaining bottleneck:** Because $h_t$ depends strictly on $h_{t-1}$, RNNs are **inherently sequential**—GPUs cannot process all $T$ tokens in parallel during training! That limitation directly motivated **Transformers** ([[AI-08]]).

> [!pause] Check your understanding
> In an LSTM, how many separate matrix-multiply gates control the cell state and hidden state, and which exact equation prevents vanishing gradients?
>
> <details class="answer">
> <summary>Show answer</summary>
> Four transformations (`f`, `i`, `c_tilde`, `o`—3 sigmoid gates + 1 tanh candidate). The additive cell update **`c_t = f_t ⊙ c_{t-1} + i_t ⊙ c̃_t`** lets gradients flow unchanged whenever `f_t ≈ 1`, avoiding repeated matrix multiplication.
> </details>
