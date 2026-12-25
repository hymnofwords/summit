---
id: ARC-02.03
title: "Binary arithmetic and the ALU"
level: L2
hard: false
prereqs: ["ARC-02.02"]
cues: ["half adder", "full adder", "ripple carry adder", "carry lookahead adder", "CLA", "generate propagate carry", "two's complement subtractor", "overflow detection", "ALU", "arithmetic logic unit", "barrel shifter", "NZCV flags"]
---

> [!story] Passing the carry down a line of clerks
> Imagine 64 clerks standing shoulder to shoulder, each adding one column of a huge sum. Clerk 0 adds the ones digits and shouts "carry!" to Clerk 1, who cannot finish until Clerk 0 speaks, and so on all the way to Clerk 63. The clerks are fast, yet the waiting line slows everything down. A clever supervisor notices that any clerk can tell in advance whether they will *generate* a carry, *kill* it, or simply *pass along* whatever arrives—cutting a 64-step wait down to a handful of steps.

Once we have gates and multiplexers, we can build the mathematical heart of a CPU: the **Arithmetic Logic Unit (ALU)**. Everything starts with adding two single bits.

### Half adder and full adder

A **half adder** adds two bits $A$ and $B$ with no incoming carry:

- Sum: $S = A \oplus B$
- Carry: $C = A \cdot B$

It cannot sit in middle bit positions because it has nowhere to accept a carry from the right. A **full adder** adds three bits: $A$, $B$, and $C_{\text{in}}$:

- Sum: $S = A \oplus B \oplus C_{\text{in}}$
- Carry out: $C_{\text{out}} = AB + C_{\text{in}}(A \oplus B) = AB + AC_{\text{in}} + BC_{\text{in}}$

Notice that $C_{\text{out}}$ is simply the majority-of-3 circuit from [[ARC-02.01]]! A full adder can be built from two half adders plus one `OR` gate.

### Ripple-carry adder and its bottleneck

Chain $n$ full adders together by wiring bit $i$'s $C_{\text{out}}$ to bit $i+1$'s $C_{\text{in}}$. That is a **ripple-carry adder (RCA)**.

```text
  A3 B3       A2 B2       A1 B1       A0 B0
   |  |        |  |        |  |        |  |
  [FA 3] <-- [FA 2] <-- [FA 1] <-- [FA 0] <-- Cin
    |          |          |          |
    S3         S2         S1         S0
 (Cout)
```

It is tiny and simple ($O(n)$ gates), yet painfully slow for wide words: the carry must ripple through all $n$ stages, giving delay $O(n)$ (specifically around $2n$ gate delays for the carry chain). For a 64-bit CPU running at several gigahertz, waiting linearly through 64 full adders is far too slow.

### Carry-lookahead adder (CLA)

To escape the linear chain, ask for each bit $i$ independently (using only $A_i$ and $B_i$):

- **Generate ($G_i = A_i \cdot B_i$)**: bit $i$ creates a carry of `1` regardless of $C_i$.
- **Propagate ($P_i = A_i \oplus B_i$, or $A_i + B_i$)**: bit $i$ forwards an incoming carry $C_i$ to $C_{i+1}$.

Then the carry recurrence is:
$$C_{i+1} = G_i + P_i C_i$$

Unrolling the recurrence computes every carry in **two levels of logic** directly from $C_0$, $G$, and $P$:

- $C_1 = G_0 + P_0 C_0$
- $C_2 = G_1 + P_1 G_0 + P_1 P_0 C_0$
- $C_3 = G_2 + P_2 G_1 + P_2 P_1 G_0 + P_2 P_1 P_0 C_0$
- $C_4 = G_3 + P_3 G_2 + P_3 P_2 G_1 + P_3 P_2 P_1 G_0 + P_3 P_2 P_1 P_0 C_0$

In practice, fan-in limits prevent one giant 64-bit gate, so hardware builds **hierarchical CLA** (or parallel prefix adders such as Kogge–Stone and Brent–Kung): 4-bit blocks produce group generate/propagate signals fed into a second lookahead tree. Delay drops from $O(n)$ to **$O(\log n)$**!

#### Worked example: 4-bit addition with $G$ and $P$

Compute `A = 0111` (7) + `B = 0101` (5), with $C_0 = 0$:

| bit $i$ | $A_i$ | $B_i$ | $G_i = A_i B_i$ | $P_i = A_i \oplus B_i$ |
|:-:|:-:|:-:|:-:|:-:|
| 0 | 1 | 1 | 1 | 0 |
| 1 | 1 | 0 | 0 | 1 |
| 2 | 1 | 1 | 1 | 0 |
| 3 | 0 | 0 | 0 | 0 |

Compute carries in parallel:
- $C_1 = G_0 + P_0 C_0 = 1 + 0 = 1$
- $C_2 = G_1 + P_1 G_0 + P_1 P_0 C_0 = 0 + 1 \cdot 1 + 0 = 1$
- $C_3 = G_2 + P_2 C_2 = 1 + 0 = 1$
- $C_4 = G_3 + P_3 C_3 = 0 + 0 = 0$

Sum bits $S_i = P_i \oplus C_i$:
- $S_0 = 0 \oplus 0 = 0$, $S_1 = 1 \oplus 1 = 0$, $S_2 = 0 \oplus 1 = 1$, $S_3 = 0 \oplus 1 = 1$.

Result: `1100` (12), $C_4 = 0$.

### Subtraction and overflow detection

In two's complement ([[ARC-01]]), $A - B = A + (\bar{B} + 1)$. So a single adder performs **both** addition and subtraction! Feed each $B_i$ through an `XOR` gate controlled by a `sub` signal, and wire `sub` directly to $C_0$:

- When `sub = 0`: $B_i \oplus 0 = B_i$ and $C_0 = 0 \implies A + B$.
- When `sub = 1`: $B_i \oplus 1 = \bar{B}_i$ and $C_0 = 1 \implies A + \bar{B} + 1 = A - B$.

How does the hardware detect **overflow**? The two interpretations use different flags:

- **Unsigned carry/borrow (`C`)**: simply $C_n$ (the carry out of the MSB). For unsigned addition, `C = 1` means the result wrapped past $2^n - 1$.
- **Signed overflow (`V`)**: adding two positives yields a negative, or adding two negatives yields a positive. Equivalently, $V = C_{n-1} \oplus C_n$ (the carry **into** the sign bit differs from the carry **out of** the sign bit).

> [!why] Why $C_{n-1} \oplus C_n$ catches signed overflow
> Adding two positive numbers means both sign bits are `0`, so $C_n$ can only be `0`; overflow occurs precisely when $C_{n-1} = 1$ flips the result sign to `1`. Adding two negative numbers means both sign bits are `1`, so $C_n$ is always `1`; overflow occurs precisely when $C_{n-1} = 0$ leaves the result sign as `0`. In both cases, $C_{n-1} \neq C_n$.

### Shifts and the barrel shifter

Shifting left or right by 1 bit is just rewiring. Shifting by an arbitrary amount `0..n-1` in a single clock cycle uses a **barrel shifter**: a logarithmic cascade of $\log_2 n$ layers of 2-to-1 multiplexers. For a 32-bit shifter:

- Layer 0 shifts by `0` or `1` (controlled by `shamt[0]`).
- Layer 1 shifts by `0` or `2` (controlled by `shamt[1]`).
- Layer 2 shifts by `0` or `4` (controlled by `shamt[2]`).
- Layer 3 shifts by `0` or `8` (controlled by `shamt[3]`).
- Layer 4 shifts by `0` or `16` (controlled by `shamt[4]`).

Any shift distance from `0` to `31` completes in just 5 mux delays regardless of distance!

### Assembling a complete ALU

An **ALU** computes several operations (`AND`, `OR`, `XOR`, `ADD`, `SUB`, `SLT` set-less-than, shifts) in parallel on operands `A` and `B`, then uses a **multiplexer** controlled by `ALUOp` to choose which result leaves on `Result`.

```text
   A ----+----> [ AND ]  ---+
   B ----+----> [ OR  ]  ---+
         +----> [ XOR ]  ---+--> [ MUX ] ---> Result
         +----> [ADD/SUB]---+       ^
         +----> [ Shift ]---+     ALUOp
                    |
                    +---> Flags: N (negative), Z (zero), C (carry), V (overflow)
```

Status flags are generated right alongside the result:

- **`N` (Negative)**: copy of the MSB of `Result` (`Result[n-1]`).
- **`Z` (Zero)**: `NOR` of all result bits (`1` iff every bit of `Result` is `0`).
- **`C` (Carry)**: carry-out $C_n$ from the adder.
- **`V` (Overflow)**: $C_{n-1} \oplus C_n$.

A comparison like `A < B` simply performs `SUB` (`A - B`) and inspects the flags: unsigned `A < B` checks `C` (inverted borrow), while signed `A < B` checks `N XOR V`.

### Common mistakes

> [!watch] Checking `C_out` for signed overflow
> In 4-bit signed arithmetic, `(-1) + (-1)` is `1111 + 1111 = 1 1110` (`-2`). `C_out` is `1`, yet `-2` fits comfortably! Here $C_3 = 1$ and $C_4 = 1$, so $V = 1 \oplus 1 = 0$ (no signed overflow).

> [!watch] Testing signed `A < B` using only `N`
> If `A - B` overflows, the sign bit `N` flips to the wrong answer! For example in 4-bit signed: `-8 - 1 = -9`, which wraps to `+7` (`N = 0, V = 1`). `N XOR V = 1`, correctly reporting `-8 < 1`.

> [!watch] Forgetting that `ALU` computes all paths simultaneously
> In hardware, `AND`, `OR`, and `ADD` all evaluate at once inside combinational logic; `ALUOp` selects the winner at the output mux (though power-aware designs gate unused blocks).

### Check yourself

<details class="answer">
<summary>Compute $C_4$, `V`, `N`, and `Z` for 4-bit `0110 + 0100` (6 + 4).</summary>

`0110 + 0100 = 1010` (`-6` signed, `10` unsigned). Carry into MSB is $C_3 = 1$ (from `1 + 1 = 10` at bit 2). Carry out of MSB is $C_4 = 0$. Therefore `N = 1`, `Z = 0`, `C = 0`, and `V = 1 XOR 0 = 1` (signed overflow occurred!).
</details>

<details class="answer">
<summary>How many multiplexer layers does a 64-bit barrel shifter need?</summary>

$\log_2 64 = 6$ layers, shifting by 1, 2, 4, 8, 16, and 32 bits.
</details>

<details class="answer">
<summary>Why is carry-lookahead propagation sometimes written $P_i = A_i + B_i$ instead of $A_i \oplus B_i$?</summary>

When $A_i = B_i = 1$, $G_i = 1$ already guarantees $C_{i+1} = 1$, so whether $P_i$ is `0` or `1` does not change $G_i + P_i C_i$. For computing the sum bit $S_i = A_i \oplus B_i \oplus C_i$, however, you specifically need the `XOR` form.
</details>
