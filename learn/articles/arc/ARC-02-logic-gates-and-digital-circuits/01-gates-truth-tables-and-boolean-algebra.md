---
id: ARC-02.01
title: "Gates, truth tables and Boolean algebra"
level: L1
hard: false
prereqs: ["ARC-01"]
cues: ["logic gates", "AND OR NOT XOR", "NAND NOR universal gates", "truth table", "Boolean algebra laws", "De Morgan theorem", "CMOS transistor gate", "sum of products", "product of sums", "canonical form", "minterm maxterm"]
---

> [!story] Light switches in a hallway
> A hallway light controlled by two switches—one at each end—turns on when the two switches are in different positions (or flipped an odd number of times). Flip either switch and the light changes state. That everyday wiring is not just convenient; it is an `XOR` gate built from metal contacts instead of silicon.

In [[ARC-01]] you saw that computers encode every number, letter, and pixel as bits (`0` and `1`). To actually compute with those bits, hardware needs physical circuits whose output voltage follows strict logical rules. Those building blocks are **logic gates**, and the mathematics that describes and rearranges them is **Boolean algebra**.

![Combinational logic gates (AND, OR, NOT, XOR) feeding half and full adders into a clocked D flip-flop with feedback.](img/overview.svg)

### Basic logic gates and truth tables

A **truth table** lists every possible combination of binary inputs and the resulting output. For $n$ inputs there are $2^n$ rows. Six two-input gates plus the one-input inverter (`NOT`) form the standard vocabulary of digital design.

| $A$ | $B$ | `NOT A` | `AND` ($A \cdot B$) | `OR` ($A + B$) | `NAND` ($\overline{A \cdot B}$) | `NOR` ($\overline{A + B}$) | `XOR` ($A \oplus B$) | `XNOR` ($\overline{A \oplus B}$) |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| 0 | 0 | 1 | 0 | 0 | 1 | 1 | 0 | 1 |
| 0 | 1 | 1 | 0 | 1 | 1 | 0 | 1 | 0 |
| 1 | 0 | 0 | 0 | 1 | 1 | 0 | 1 | 0 |
| 1 | 1 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |

Notice how each operator reads intuitively:

- **`AND` (conjunction)**: `1` only when all inputs are `1`.
- **`OR` (disjunction)**: `1` when at least one input is `1`.
- **`NOT` (inverter)**: flips `0` to `1` and `1` to `0`.
- **`NAND` / `NOR`**: `AND` / `OR` followed by `NOT`.
- **`XOR` (exclusive OR)**: `1` when inputs differ (odd parity for multiple inputs).
- **`XNOR`**: `1` when inputs match (equality tester for single bits).

### Why real chips build `NAND` and `NOR` first

Modern processors use **CMOS** (Complementary Metal-Oxide-Semiconductor) technology. Each logic gate pairs two transistor networks:

- A **pull-up network** of PMOS transistors connected to high voltage ($V_{DD}$, logic `1`). A PMOS conducts when its gate input is `0`.
- A **pull-down network** of NMOS transistors connected to ground (`0` V, logic `0`). An NMOS conducts when its gate input is `1`.

Because the two networks are complementary, in steady state one connects the output to power or ground while the other is off. Almost no static current flows, which is why billions of CMOS transistors do not immediately melt.

However, CMOS networks naturally **invert**: pulling down with two NMOS transistors in series conducts only when both $A$ and $B$ are `1`, which forces the output to `0`—that is a **`NAND` gate**, using just **4 transistors**. Putting two NMOS transistors in parallel builds a **`NOR` gate** (also 4 transistors). An `AND` gate actually requires 6 transistors because you must build a `NAND` followed by a 2-transistor inverter.

```text
CMOS NAND gate (4 transistors):
        VDD
      /     \
  [PMOS A] [PMOS B]   (parallel pull-up: output=1 if A=0 OR B=0)
      \     /
       --+-- Out
         |
     [NMOS A]         (series pull-down: output=0 if A=1 AND B=1)
         |
     [NMOS B]
         |
        GND
```

### Universal gates

A gate set is **functionally complete** (universal) if it can construct every possible Boolean function. Remarkably, **`NAND` alone** is universal, and **`NOR` alone** is universal. Here is how `NAND` builds the three basic operators:

- `NOT A` = `A NAND A`
- `A AND B` = `(A NAND B) NAND (A NAND B)`
- `A OR B` = `(A NAND A) NAND (B NAND B)` (by De Morgan's law)

In practice, standard-cell chip libraries lean heavily on `NAND`, `NOR`, and inverters because they are smaller, faster, and lower-power than non-inverting gates.

### Boolean algebra laws

Boolean algebra uses `+` for `OR`, `·` (or juxtaposition) for `AND`, and an overbar ($\bar{A}$) or prime ($A'$) for `NOT`.

| Law | AND form | OR form |
|---|---|---|
| Identity | $A \cdot 1 = A$ | $A + 0 = A$ |
| Annulment (domination) | $A \cdot 0 = 0$ | $A + 1 = 1$ |
| Idempotent | $A \cdot A = A$ | $A + A = A$ |
| Complement | $A \cdot \bar{A} = 0$ | $A + \bar{A} = 1$ |
| Double negation | $\overline{\bar{A}} = A$ | — |
| Commutative | $AB = BA$ | $A + B = B + A$ |
| Associative | $(AB)C = A(BC)$ | $(A + B) + C = A + (B + C)$ |
| Distributive | $A(B + C) = AB + AC$ | $A + BC = (A + B)(A + C)$ |
| Absorption | $A(A + B) = A$ | $A + AB = A$ |
| Consensus | $AB + \bar{A}C + BC = AB + \bar{A}C$ | $(A+B)(\bar{A}+C)(B+C)=(A+B)(\bar{A}+C)$ |
| De Morgan | $\overline{AB} = \bar{A} + \bar{B}$ | $\overline{A + B} = \bar{A}\bar{B}$ |

> [!why] Why the second distributive law works
> In ordinary arithmetic, $x + yz \neq (x + y)(x + z)$. In Boolean algebra it **does** hold! Expand the right-hand side: $(A + B)(A + C) = AA + AC + AB + BC = A + AC + AB + BC$. By absorption, $A + AC + AB = A$, leaving $A + BC$.

**De Morgan's theorems** are the single most used identities in both hardware design and programming. Pushing a negation bar across an operator flips `AND` to `OR` and `OR` to `AND`. In circuit diagrams, a bubble (inversion) moves across a gate by changing its shape.

### Canonical forms: SOP and POS

Any truth table can be translated mechanically into a Boolean formula in two standard ways:

- **Sum of Products (SOP)**, using **minterms** ($m_i$): take every row where output is `1`. Write an `AND` term containing every variable (complemented if `0`, uncomplemented if `1`), then `OR` those terms together.
- **Product of Sums (POS)**, using **maxterms** ($M_i$): take every row where output is `0`. Write an `OR` term containing every variable (complemented if `1`, uncomplemented if `0`), then `AND` those terms together.

#### Worked example: majority-of-3 circuit

A majority gate outputs `1` whenever at least two of $(A, B, C)$ are `1`. The `1`-rows are `011` ($m_3$), `101` ($m_5$), `110` ($m_6$), and `111` ($m_7$).

1. Canonical SOP:
   $$F = \bar{A}BC + A\bar{B}C + AB\bar{C} + ABC$$
2. Duplicate the term $ABC$ (valid by idempotence: $ABC = ABC + ABC + ABC$) and group with each neighbour:
   $$F = (\bar{A}BC + ABC) + (A\bar{B}C + ABC) + (AB\bar{C} + ABC)$$
3. Factor and apply $X + \bar{X} = 1$:
   $$F = BC + AC + AB$$

The gate count drops from four 3-input `AND`s plus a 4-input `OR` down to three 2-input `AND`s plus a 3-input `OR`.

### Common mistakes

> [!watch] Forgetting parentheses when applying De Morgan
> $\overline{AB}$ is $\bar{A} + \bar{B}$, **not** $\bar{A}\bar{B}$. The latter is `NOR`, not `NAND`. Always verify on the $(0, 1)$ row.

> [!watch] Treating `AND` and `OR` with wrong precedence
> Just as multiplication binds tighter than addition, `AND` binds tighter than `OR`, and `NOT` binds tightest of all. So $\bar{A}B + C$ means $((\bar{A}) \cdot B) + C$.

> [!watch] Assuming `AND` is universal
> `AND` and `OR` alone are **monotone**: flipping an input from `0` to `1` can never flip an output from `1` to `0`. Without negation (`NOT`), you can never build an inverter or `XOR`.

### Check yourself

<details class="answer">
<summary>Simplify $\overline{\overline{A} + B} + A B$.</summary>

Apply De Morgan to the first term: $\overline{\bar{A} + B} = A \bar{B}$. Now $A\bar{B} + AB = A(\bar{B} + B) = A \cdot 1 = A$.
</details>

<details class="answer">
<summary>How many transistors does a 3-input CMOS `NAND` gate need?</summary>

Six transistors: 3 PMOS in parallel (pull-up) and 3 NMOS in series (pull-down). Each input drives one PMOS and one NMOS.
</details>

<details class="answer">
<summary>Write `A XOR B` using only `NAND` gates (minimum is 4 gates).</summary>

Let $t = A \text{ NAND } B$. Then $A \text{ XOR } B = (A \text{ NAND } t) \text{ NAND } (B \text{ NAND } t)$. Check: when $A=B=1$, $t=0$, both inner NANDs output `1`, outer outputs `0`. When $A=B=0$, $t=1$, both inner NANDs output `1`, outer outputs `0`. When $A \neq B$, $t=1$, one inner NAND outputs `0`, outer outputs `1`.
</details>

<details class="answer">
<summary>Why is $A \oplus B \oplus C$ equal to 1 when all three inputs are 1?</summary>

`XOR` is associative and computes odd parity: $1 \oplus 1 \oplus 1 = 0 \oplus 1 = 1$. It tests whether an odd number of inputs are `1`, not whether "exactly one" input is `1`.
</details>
