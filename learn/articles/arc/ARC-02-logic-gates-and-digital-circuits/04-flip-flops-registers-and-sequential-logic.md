---
id: ARC-02.04
title: "Flip-flops, registers and sequential logic"
level: L3
hard: true
prereqs: ["ARC-02.03"]
cues: ["SR latch", "D latch", "D flip-flop", "edge triggered", "setup time", "hold time", "clock to Q", "metastability", "register", "shift register", "counter", "finite state machine", "Moore Mealy", "sequential circuit"]
---

> [!story] The camera shutter vs the open window
> A transparent **latch** is an open window: while the curtain is pulled back, you see everything moving outside in real time. An edge-triggered **flip-flop** is a camera shutter: it snaps a single crisp photograph at the exact instant you press the button, ignoring everything that changes before or after until the next click. Processors need shutters—otherwise signals racing around loops would blur into chaos.

Combinational circuits have no memory: cut the inputs and the output forgets immediately. **Sequential circuits** add **feedback** so outputs depend on both present inputs and stored **state**.

### From feedback to latches

Connect two cross-coupled `NOR` gates and you get an **SR (Set–Reset) latch**:

- `S=1, R=0`: forces $Q=1, \bar{Q}=0$ (**set**).
- `S=0, R=1`: forces $Q=0, \bar{Q}=1$ (**reset**).
- `S=0, R=0`: outputs hold their previous values (**memory**!).
- `S=1, R=1`: **forbidden** (forces both outputs to `0`, and returning both to `0` simultaneously causes a race).

Adding an enable input `EN` and feeding `D` to `S` and `NOT D` to `R` creates a **gated D latch**. It eliminates the forbidden state:

- When `EN = 1`, the latch is **transparent**: $Q$ follows $D$ continuously.
- When `EN = 0`, the latch **holds** whatever value $D$ had when `EN` fell.

### Edge-triggered D flip-flops

Transparency is dangerous in loops: if a register feeds back into itself through combinational logic while `CLK = 1`, the value races around multiple times during a single high pulse!

To make state update **once per clock cycle**, chain two D latches back-to-back in a **leader–follower** (master–slave) arrangement driven by opposite clock phases:

```text
          +---------+       +----------+
  D ----->| D Latch |---Qm->| D Latch  |-----> Q
          | (CLK')  |       |  (CLK)   |
          +---------+       +----------+
```

- While `CLK = 0`, the leader is open and copies `D` to `Qm`; the follower is closed and holds the old `Q`.
- At the **rising edge** (`0 -> 1`), the leader closes (freezing `Qm`) and the follower opens (copying `Qm` to `Q`).
- While `CLK = 1`, the leader ignores any new changes on `D`, so `Q` stays frozen until the next rising edge!

This is a **positive-edge-triggered D flip-flop**: the foundational 1-bit storage element of synchronous hardware.

### Timing constraints and metastability

Because real transistors take finite time to charge and discharge, every flip-flop has three timing parameters:

| Parameter | Symbol | Meaning |
|---|---|---|
| **Setup time** | $t_{\text{setup}}$ | How long `D` must be stable **before** the clock edge |
| **Hold time** | $t_{\text{hold}}$ | How long `D` must remain stable **after** the clock edge |
| **Clock-to-Q** | $t_{\text{clk-to-Q}}$ | Delay from the clock edge until `Q` updates |

Between two flip-flops connected through combinational logic with min delay $t_{\text{comb,min}}$ and max delay $t_{\text{comb,max}}$, two inequalities govern correctness:

1. **Setup constraint (max-delay / frequency limit)**:
   $$t_{\text{clk-to-Q}} + t_{\text{comb,max}} + t_{\text{setup}} \le T_{\text{clk}}$$
   This caps maximum clock frequency $f_{\max} = 1 / T_{\text{clk}}$.
2. **Hold constraint (min-delay / race check)**:
   $$t_{\text{clk-to-Q,min}} + t_{\text{comb,min}} \ge t_{\text{hold}}$$
   Notice that clock period $T_{\text{clk}}$ does **not** appear here! Slowing the clock cannot fix a hold violation; you must insert delay buffers or reduce clock skew.

If an external asynchronous signal (such as a button press or signal from another clock domain) changes inside the setup/hold window, the flip-flop can enter **metastability**: balanced halfway between `0` and `1` for an unpredictable duration, like a coin balanced on its edge. Hardware reduces failure probability exponentially by passing asynchronous inputs through a **two-flip-flop synchroniser**.

### Registers, shift registers, and counters

- **Register**: $n$ D flip-flops sharing a common clock (and optional write-enable mux). One 64-bit register stores one 64-bit word.
- **Shift register**: flip-flops chained `Q -> D` so every clock edge moves data one bit left or right (serial-to-parallel conversion, UARTs, SPI).
- **Binary counter**: a register whose next-state logic adds `+1` on each clock edge (used directly for the **program counter** inside a CPU).

### Synchronous finite state machines (FSMs)

Every control unit and hardware protocol engine follows the canonical synchronous FSM pattern:

```text
Inputs ---> [ Next-State  ] ---> D [ State    ] Q ---+---> [ Output Logic ] ---> Outputs
       +--> [ Comb. Logic ]        [ Register ]      |          ^
       |         ^                      ^            |          | (Mealy only)
       |         +--- current state ----+------------+          |
       +--------------------------------------------------------+
```

- **Moore machine**: outputs depend **only on the current state** (stored in flip-flops). Outputs are synchronous and glitch-free, but may react one cycle later.
- **Mealy machine**: outputs depend on **current state and present inputs**. Can react immediately in the same cycle and often needs fewer states, but input glitches can propagate straight to outputs.

#### Worked example: designing a `101` sequence detector (Moore)

Detect overlapping occurrences of `101` on a serial 1-bit input stream `x`. Define four states tracking the longest matched prefix:

| State | Meaning | If `x=0` | If `x=1` | Output `y` |
|---|---|---|---|:-:|
| `S0` | no match | `S0` | `S1` | 0 |
| `S1` | seen `1` | `S2` | `S1` | 0 |
| `S2` | seen `10` | `S0` | `S3` | 0 |
| `S3` | seen `101` | `S2` | `S1` | **1** |

Notice that from `S3`, receiving `0` transitions to `S2` (not `S0`), because the trailing `1` of `101` followed by `0` forms the prefix `10` for an overlapping match! Encode the 4 states with 2 flip-flops (`S0=00, S1=01, S2=10, S3=11`), plug the transition rows into K-maps ([[ARC-02.02]]), and wire the resulting gates straight into the two `D` inputs.

### Common mistakes

> [!watch] Confusing a latch with a flip-flop
> A **latch** is **level-sensitive** (transparent while clock is high or low). A **flip-flop** is **edge-triggered** (updates only on the rising or falling clock edge).

> [!watch] Trying to fix a hold violation by lowering clock frequency
> Hold time is checked relative to the *same* clock edge launching the new value and capturing it downstream. Slowing the clock does nothing for hold violations.

> [!watch] Leaving unused FSM states unhandled
> A 3-flip-flop FSM has 8 binary codes; if you only use 5 states, a stray cosmic ray or bad reset could land in one of the 3 unused states. Always route unused encodings safely back to `RESET`/`S0`.

### Check yourself

<details class="answer">
<summary>Given $t_{\text{clk-to-Q}} = 0.2\text{ ns}$, $t_{\text{comb,max}} = 1.6\text{ ns}$, and $t_{\text{setup}} = 0.2\text{ ns}$, what is the maximum clock frequency?</summary>

Minimum clock period $T_{\text{clk}} = 0.2 + 1.6 + 0.2 = 2.0\text{ ns}$. Maximum frequency $f_{\max} = 1 / (2.0 \times 10^{-9}\text{ s}) = 500\text{ MHz}$.
</details>

<details class="answer">
<summary>Why do real circuits prefer D flip-flops over bare SR latches?</summary>

Flip-flops eliminate the forbidden `S=R=1` state and isolate inputs from outputs except at the clock edge, making timing analysis and feedback loops predictable.
</details>

<details class="answer">
<summary>How many states does a Mealy `101` overlapping detector need compared to the 4-state Moore detector?</summary>

Three states (`seen none`, `seen 1`, `seen 10`): in `seen 10`, receiving `x=1` immediately outputs `y=1` and transitions to `seen 1`.
</details>
