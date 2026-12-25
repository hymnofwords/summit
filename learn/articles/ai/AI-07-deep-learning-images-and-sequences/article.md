## The 60-second version

Dense MLPs ignore geometry—flattening a $224 \times 224$ RGB image throws away pixel neighbourhoods and explodes parameter counts. **Convolutional neural networks (CNNs)** solve both with tiny **shared sliding kernels** (**translation equivariance** + massive parameter savings) and **pooling** to build hierarchical visual features from edges to objects ([[AI-07.01]]).

Very deep CNNs stall from degradation until **ResNets** add identity **skip connections** $y = F(x) + x$, creating an unimpeded gradient highway that enables hundreds of layers ([[AI-07.02]]).

For sequential data (text, audio, time series), **RNNs** share weights across time steps—but vanilla RNNs suffer vanishing gradients across long gaps. **LSTMs** and **GRUs** introduce an additive **cell state highway** controlled by learned forget/input/output gates ([[AI-07.03]]). Finally, **seq2seq + attention** breaks the fixed-length bottleneck by letting the decoder peek directly at *every* encoder hidden state at each step—the stepping stone straight to Transformers ([[AI-07.04]]).

## Use this when

**Processing images, spectrograms, or 2D/3D grids** where local patterns repeat across locations—CNNs/ResNets remain fast, sample-efficient backbones ([[AI-07.01]], [[AI-07.02]]).

**Streaming 1D telemetry or low-latency causal sequence tasks** with tiny constant memory per step—GRUs/LSTMs run in $O(1)$ memory per token ([[AI-07.03]]).

**Understanding how attention was born** before scaling up to self-attention Transformers ([[AI-07.04]], [[AI-08]]).

**Not this topic:** massive parallel text/multimodal pretraining or long-range reasoning—use **Transformers** ([[AI-08]]).

### Spotting an edge anywhere

Imagine a row of brightness values 2, 2, 8, 8. Slide a two-pixel window across it and subtract the left value from the right. What sequence do you get?

The differences are 0, 6 and 0. The large response marks the jump from dark to light. Move that jump one place and the response moves with it. A convolutional layer learns small filters and reuses their weights across locations. Later layers can combine several such responses into corners and larger shapes.

## When you're stuck on a problem like this

1. **Always check CNN output dimensions with the exact formula:** $H_{\text{out}} = \left\lfloor \frac{H + 2P - K}{S} \right\rfloor + 1$ ([[AI-07.01]]).
2. **Replace giant final `Flatten -> Dense` heads with Global Average Pooling**—slashing millions of overfitting parameters ([[AI-07.02]]).
3. **Training an RNN?** Add **gradient clipping**, orthogonal recurrent init, and **teacher forcing** (or scheduled sampling) for seq2seq decoding ([[AI-07.03]], [[AI-07.04]]).
4. **Slow epoch on long sequences?** Sequential RNNs cannot parallelise across time on GPUs; migrate to a Transformer ([[AI-08]]).

### Three classic pitfalls

**Confusing parameter count with FLOPs in CNNs.** Early large spatial layers have tiny weights but huge FLOPs; late dense layers have huge weights but tiny FLOPs!

**Expecting LSTM gates to eliminate *exploding* gradients.** Additive cell states stop *vanishing* gradients, not exploding ones—keep gradient clipping on!

**Exposure bias in seq2seq.** Training always feeds the true previous token (teacher forcing), yet inference feeds the model's *own* previous guess—one early mistake can derail the rest of the sentence.

## Cheat card

| architecture | core inductive bias | key equation / formula |
|---|---|---|
| Conv2D output size | local spatial pattern, weight sharing | $O = \lfloor (I + 2P - K)/S \rfloor + 1$ |
| Conv2D params | independent of $H, W$! | $(K_H \cdot K_W \cdot C_{\text{in}} + 1) \cdot C_{\text{out}}$ |
| ResNet block | residual learning / gradient highway | $y = F(x) + x$ (or $W_s x$ when shape changes) |
| Vanilla RNN | shared temporal recurrence | $h_t = \tanh(W_{hh} h_{t-1} + W_{xh} x_t + b)$ |
| LSTM cell state | additive gated memory | $c_t = f_t \odot c_{t-1} + i_t \odot \tilde{c}_t$ |
| GRU | lighter 2-gate LSTM cousin | $h_t = (1 - z_t) \odot h_{t-1} + z_t \odot \tilde{h}_t$ |
| Seq2seq attention | dynamic context vector | $c_t = \sum_i \alpha_{ti} h_i$, $\;\alpha_{ti} = \text{softmax}_i(e_{ti})$ |

**Check you have it.** You should be able to calculate output shape and parameter count for a Conv2D layer, explain why two $3\times 3$ convs beat one $5\times 5$, derive why skip connections prevent vanishing gradients, and trace LSTM's additive cell update.
