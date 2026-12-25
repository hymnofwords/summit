---
id: AI-06.01
title: "Perceptrons and multilayer networks"
level: L4
hard: false
prereqs: ["AI-04.03"]
cues: ["perceptron", "XOR problem", "multilayer perceptron", "MLP", "activation function", "ReLU", "leaky ReLU", "GELU", "tanh", "universal approximation theorem", "hidden layer"]
---

> [!story] The XOR crisis that nearly killed AI
> Frank Rosenblatt's 1958 **Perceptron** learned linear decision boundaries from data. Then Marvin Minsky and Seymour Papert proved in 1969 that a single-layer perceptron can **never** solve **XOR** (`(0,0)->0, (1,1)->0, (0,1)->1, (1,0)->1`)—because no single straight line separates opposite corners of a square! Funding froze for a decade—until **hidden layers** and backpropagation showed how combining two lines solves XOR effortlessly.

![Multilayer perceptron forward pass from input to loss and backward gradient flow](img/overview.svg)

### From neuron to multilayer perceptron (MLP)

An artificial neuron computes a weighted sum plus bias, passed through a scalar **activation function** $\phi$:

$$a = \phi(w^\top x + b)$$

Stacking layers of neurons forms a **feedforward neural network (MLP)**:

$$h^{(1)} = \phi(W^{(1)} x + b^{(1)}), \quad h^{(2)} = \phi(W^{(2)} h^{(1)} + b^{(2)}), \quad \dots, \quad \hat{y} = W^{(L)} h^{(L-1)} + b^{(L)}$$

*(The final output layer omits $\phi$ for regression, applies sigmoid for binary classification, or softmax for multi-class classification.)*

### Why nonlinear activations are mandatory

Suppose you removed $\phi$ (setting $\phi(z) = z$). Then two layers collapse to:

$$W^{(2)}(W^{(1)} x + b^{(1)}) + b^{(2)} = (W^{(2)} W^{(1)}) x + (W^{(2)} b^{(1)} + b^{(2)}) = W' x + b'$$

Even 1,000 linear layers have **no more expressive power than a single linear regression**! Nonlinear activations bend space so subsequent layers can combine features hierarchically.

### Common activation functions

| activation | formula | pros | cons |
|---|---|---|---|
| **Sigmoid** | $\frac{1}{1+e^{-z}}$ | outputs $(0, 1)$ (great for gates/probs) | saturates (vanishing gradient $\le 0.25$), not zero-centred |
| **tanh** | $\frac{e^z - e^{-z}}{e^z + e^{-z}}$ | zero-centred $(-1, 1)$ | still saturates for large $\|z\|$ |
| **ReLU** | $\max(0, z)$ | fast, non-saturating for $z > 0$, sparse | **"dying ReLU"**: $z < 0$ gets exact `0` gradient forever |
| **Leaky ReLU** | $\max(\alpha z, z)$ ($\alpha \approx 0.01$) | avoids dead neurons | tiny extra hyperparameter |
| **GELU** | $z \cdot \Phi(z)$ | smooth near 0, standard in Transformers | slightly costlier than ReLU |
| **SiLU / Swish** | $z \cdot \sigma(z)$ | smooth, strong in modern LLMs (SwiGLU) | slightly costlier |

### Solving XOR with one hidden layer (2 neurons!)

Compute `h1 = step(x1 + x2 - 0.5)` (**OR**) and `h2 = step(x1 + x2 - 1.5)` (**AND**), then output `y = step(h1 - h2 - 0.5)` (**OR and NOT AND**):
- `(0,0)` $\to h=(0,0) \to y=0$
- `(0,1)` $\to h=(1,0) \to y=1$
- `(1,0)` $\to h=(1,0) \to y=1$
- `(1,1)` $\to h=(1,1) \to y=0$

### Universal approximation theorem (and the catch)

**Theorem (Cybenko 1989, Hornik 1991).** A feedforward network with just **one** hidden layer containing finitely many neurons (with a non-polynomial activation like sigmoid or ReLU) can approximate *any* continuous function on a compact subset of $\mathbb{R}^d$ to arbitrary precision $\epsilon > 0$.

> [!watch] Existence $\neq$ easy learning
> Universal approximation doesn't say a single layer is efficient (it may need **exponentially many** neurons!) or that SGD will find the weights. **Depth** allows exponential parameter efficiency by composing hierarchical features (edges $\to$ shapes $\to$ objects)!

> [!pause] Check your understanding
> How many learnable parameters (weights + biases) are in a dense MLP mapping input dimension `784` $\to$ hidden `128` $\to$ output `10`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Layer 1: `784 * 128 + 128 = 100,480`. Layer 2: `128 * 10 + 10 = 1,290`. Total: **`101,770` parameters**. Notice the matrix multiplies dominate parameter count!
> </details>
