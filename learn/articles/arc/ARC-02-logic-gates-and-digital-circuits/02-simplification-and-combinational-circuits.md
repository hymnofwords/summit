---
id: ARC-02.02
title: "Simplification and combinational circuits"
level: L2
hard: false
prereqs: ["ARC-02.01"]
cues: ["Karnaugh map", "K-map", "Gray code", "don't care condition", "implicant", "multiplexer", "mux", "demultiplexer", "decoder", "encoder", "priority encoder", "comparator", "combinational hazard", "glitch", "propagation delay"]
---

> [!story] The railway yard switches
> At a busy railway junction, a single main track splits into eight sidings. A dispatcher sets three levers representing a 3-bit number from `000` to `111`, and the tracks steer the incoming train onto exactly the chosen siding. Reverse the direction and merge eight tracks into one main line using the same three levers: you have just invented the **demultiplexer** and the **multiplexer**.

Algebraic simplification works well for tiny expressions, but humans easily miss cancellations in three or four variables. **Karnaugh maps (K-maps)** turn Boolean simplification into visual pattern matching. Once simplified, we compose gates into reusable **combinational blocks** whose outputs depend strictly on their present inputs.

### Karnaugh maps and Gray code

A K-map rearranges a truth table into a grid so that **every pair of adjacent cells differs in exactly one input bit**. That ordering is **Gray code**: `00, 01, 11, 10`. Notice that the table also wraps around—the top row touches the bottom row, and the left column touches the right column, forming a torus.

Why does single-bit adjacency matter? Because two adjacent `1`s share all variables except one, which appears as $X$ in one cell and $\bar{X}$ in the other. Together they collapse via $TX + T\bar{X} = T$.

Rules for forming groups (prime implicants) in a K-map:

1. Group only `1`s (plus optional **don't-care** `X` cells when they let you build a larger group).
2. Every group must be a rectangle whose size is a **power of two**: `1, 2, 4, 8, 16`.
3. Groups may overlap and wrap around edges.
4. Make each group as **large** as possible (fewer literals per product term).
5. Use the **fewest** groups needed to cover every `1` (fewer terms overall). Never include a group that contains only `X`s.

#### Worked example: 4-variable K-map with don't-cares

Suppose $F(A, B, C, D) = \sum m(0, 2, 5, 7, 8, 10, 13, 15)$ with don't-cares $d(1, 3)$ (meaning inputs `0001` and `0011` can never legally occur, so the output may be `0` or `1`).

```text
          CD
       00  01  11  10
AB 00 [ 1   X   X   1 ]
   01 [ 0   1   1   0 ]
   11 [ 0   1   1   0 ]
   10 [ 1   0   0   1 ]
```

Spot the largest power-of-two rectangles:

- **Group 1 (the four corners)**: `0000`, `0010`, `1000`, `1010`. Wrapping top-bottom and left-right, $B=0$ and $D=0$ stay constant $\implies \bar{B}\bar{D}$.
- **Group 2 (middle square of 4)**: `0101`, `0111`, `1101`, `1111`. Here $B=1$ and $D=1$ stay constant $\implies BD$.

Wait—did we even need the don't-cares? Check: Group 1 and Group 2 already cover all eight `1`s! The result is:
$$F = \bar{B}\bar{D} + BD = \overline{B \oplus D} = B \text{ XNOR } D$$

(If `0000` and `0010` had not wrapped to row `10`, using the `X` cells to form a row of four in row `00` would give $\bar{A}\bar{B}$, which would be an extra redundant term. Don't-cares help only when they actually shrink the final cover.)

For 5+ variables, K-maps become awkward; real electronic design automation (EDA) tools use the **Quine–McCluskey** algorithm or heuristic minimisers such as **Espresso**.

### Standard combinational building blocks

Just as programmers build libraries of functions instead of writing everything from raw loops, hardware engineers build chips from medium-scale combinational modules.

| Block | Inputs | Outputs | What it does |
|---|---|---|---|
| **Multiplexer (`MUX`)** | $2^k$ data, $k$ select | 1 | Routes the selected data input to the output |
| **Demultiplexer (`DEMUX`)** | 1 data, $k$ select | $2^k$ | Routes the data input to the selected output line (others `0`) |
| **Decoder** | $k$ bits (+ optional enable) | $2^k$ | Asserts exactly one output corresponding to the binary input |
| **Encoder** | $2^k$ one-hot bits | $k$ | Converts a one-hot line into its binary index |
| **Priority encoder** | $2^k$ bits | $k$ + `valid` | Outputs the index of the highest-priority asserted input |
| **Magnitude comparator** | Two $n$-bit numbers $A, B$ | `LT`, `EQ`, `GT` | Compares $A$ and $B$ bit-by-bit from MSB down |

#### Multiplexers as universal logic

A $2^k$-to-1 `MUX` selects among $2^k$ inputs:
$$Y = \sum_{i=0}^{2^k - 1} m_i(S) \cdot D_i$$

Because each data input $D_i$ can be wired directly to `0`, `1`, or a remaining variable, **any $k$-variable truth table fits inside a $2^k$-to-1 `MUX`**, and in fact inside a $2^{k-1}$-to-1 `MUX` by feeding the last variable (or its complement) into the data pins! This is literally how **lookup tables (LUTs)** inside FPGAs implement arbitrary logic.

#### Worked example: 2-to-4 decoder

With enable `EN = 1`:

| `EN` | $A_1$ | $A_0$ | $Y_3$ | $Y_2$ | $Y_1$ | $Y_0$ |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| 0 | X | X | 0 | 0 | 0 | 0 |
| 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| 1 | 0 | 1 | 0 | 0 | 1 | 0 |
| 1 | 1 | 0 | 0 | 1 | 0 | 0 |
| 1 | 1 | 1 | 1 | 0 | 0 | 0 |

Decoders power **address decoding** in memory and register files: feeding a 5-bit register number into a 5-to-32 decoder enables the exact register being written.

### Propagation delay and glitches

Real gates do not switch instantaneously. Two key timing numbers describe every gate:

- **Propagation delay ($t_{pd}$)**: the maximum time from an input changing until the output settles at its final value.
- **Contamination delay ($t_{cd}$)**: the minimum time until the output *starts* to change.

The **critical path** of a combinational circuit is the path with the largest sum of $t_{pd}$ values. That delay determines how fast the circuit can settle.

When two paths from the same input have unequal delays, a transient wrong pulse called a **glitch** (or **hazard**) can appear even though the steady-state Boolean value shouldn't change. Consider $F = AB + \bar{A}C$ when $B = C = 1$ and $A$ transitions from `1` to `0`. Steady-state output should stay `1`. If the inverter producing $\bar{A}$ is slow, $AB$ turns off before $\bar{A}C$ turns on, causing a brief dip to `0` (a **static-1 hazard**). Adding the redundant consensus term $BC$ bridges the gap so the output stays `1`—though in synchronous circuits we usually ignore glitches between clock edges as long as the signal settles before the next flip-flop samples it.

### Common mistakes

> [!watch] Using binary order `00, 01, 10, 11` on a K-map
> Putting `10` next to `01` flips **two** bits at once, so adjacent cells no longer cancel one variable. Always label axes `00, 01, 11, 10`.

> [!watch] Grouping 3 or 6 cells in a K-map
> Non-power-of-two rectangles do not cancel variables cleanly. Only groups of `1, 2, 4, 8, 16` correspond to single product terms.

> [!watch] Confusing encoder and decoder
> A **decoder** expands a compact binary code (`k` bits) into one-hot lines ($2^k$ wires). An **encoder** compresses one-hot lines back into a compact binary code.

> [!watch] Ignoring multiple active inputs on a plain encoder
> If two inputs are `1` simultaneously, a plain encoder produces garbage. Whenever multiple requests can arrive at once (like hardware interrupts), you need a **priority encoder**.

### Check yourself

<details class="answer">
<summary>What is the minimised SOP of $F(A,B,C) = \sum m(1, 3, 5, 6, 7)$?</summary>

Minterms `1, 3, 5, 7` all have $C = 1$ (a group of 4 $\implies C$). Minterms `6, 7` share $A=1, B=1$ (a group of 2 $\implies AB$). So $F = C + AB$.
</details>

<details class="answer">
<summary>How many 2-to-1 multiplexers do you need to build one 8-to-1 multiplexer?</summary>

Seven: four in layer 1 (controlled by $S_0$), two in layer 2 (controlled by $S_1$), and one in layer 3 (controlled by $S_2$). In general, a $2^k$-to-1 mux built as a binary tree uses $2^k - 1$ two-to-one muxes and has depth $k$.
</details>

<details class="answer">
<summary>Implement $F(A, B, C) = A \oplus B \oplus C$ using a single 4-to-1 mux with selects $A, B$.</summary>

When $(A,B) = (0,0)$, $F = C$. When $(0,1)$, $F = \bar{C}$. When $(1,0)$, $F = \bar{C}$. When $(1,1)$, $F = C$. Wire $D_0 = C, D_1 = \bar{C}, D_2 = \bar{C}, D_3 = C$.
</details>
