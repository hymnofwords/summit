## The 60-second version

Digital hardware turns voltage levels into pure logic, then stacks simple switches into machines that calculate and remember.

- **Logic gates** implement Boolean operators (`AND`, `OR`, `NOT`, `NAND`, `NOR`, `XOR`). `NAND` and `NOR` are universal: any Boolean function can be built from either one alone ([[ARC-02.01]]).
- **Boolean algebra and Karnaugh maps** shrink expressions into fewer gates, lowering cost, power, and delay ([[ARC-02.02]]).
- **Combinational circuits** depend only on current inputs. Multiplexers, decoders, adders, and the ALU belong here ([[ARC-02.02]], [[ARC-02.03]]).
- **Carry-lookahead adders** compute carries in parallel so addition scales logarithmically instead of linearly with bit width ([[ARC-02.03]]).
- **Sequential circuits** add feedback and a clock. Flip-flops capture state on clock edges, making registers, counters, and finite state machines possible ([[ARC-02.04]]).

## Use this when

**You want to understand how `a + b` or `if (x && !y)` runs in silicon.** Every expression compiles down to gates and adders ([[ARC-02.01]], [[ARC-02.03]]).

**You need to simplify a messy Boolean condition or hardware control equation.** De Morgan's laws and Karnaugh maps cut redundant terms cleanly ([[ARC-02.01]], [[ARC-02.02]]).

**A digital circuit behaves unpredictably or glitches.** Check propagation delays, hazards, setup/hold times, and clock-domain crossings ([[ARC-02.02]], [[ARC-02.04]]).

**You are designing a protocol controller or state machine.** Moore and Mealy finite state machines turn specifications into flip-flops plus combinational next-state logic ([[ARC-02.04]]).

**Not this topic:** software bit manipulation tricks live in [[BITS-01]], and full processor fetch-decode-execute orchestration begins in [[ARC-03]].

### When should the door open?

A lab door opens if a teacher is present or if a student has both a card and a booking. Give each condition a switch. Can you wire the switches using just two gates?

Feed the card and booking switches into AND. Its output answers one small question, whether the student qualifies. Feed that answer and the teacher switch into OR. Now test a teacher arriving without a booking. If the door stays shut, you probably put the booking requirement on the entire expression.

## When you're stuck on a problem like this

Walk through these checks in order.

1. **Is the circuit combinational or sequential?** If output can differ for identical current inputs, there is stored state (a latch, flip-flop, or feedback loop) ([[ARC-02.04]]).
2. **Write the complete truth table.** For up to 4 inputs (16 rows), writing the truth table removes guesswork immediately ([[ARC-02.01]]).
3. **Check active-high versus active-low polarity.** Real chips often negate enables and resets (`RESET_N`), which swaps `AND`/`OR` thinking via De Morgan's laws ([[ARC-02.01]]).
4. **In a K-map, verify Gray-code ordering.** Columns and rows must go `00, 01, 11, 10`—not `00, 01, 10, 11`—and edges wrap around like a torus ([[ARC-02.02]]).
5. **Trace the critical path.** Find the longest chain of gates from input (or flip-flop output) to output (or next flip-flop input); that sets maximum clock frequency ([[ARC-02.03]], [[ARC-02.04]]).
6. **Check timing constraints on every flip-flop.** Data must stabilise before the clock edge (setup time) and stay put after it (hold time) ([[ARC-02.04]]).

### Three small cases

**A 4-input K-map misses a simplification.** Someone forgot that the leftmost and rightmost columns are adjacent (or grouped six 1s instead of a power of two: 1, 2, 4, 8, or 16).

**An adder produces the right low bits but wrong overflow flag.** Unsigned carry-out (`C_out`) is not signed overflow (`V`). Signed overflow occurs when two same-sign operands produce the opposite sign, equivalently `C_in XOR C_out` into the top bit.

**A circuit works in simulation and fails at higher clock speed.** Combinational propagation delay plus flip-flop clock-to-Q and setup time exceeded the clock period. Either shorten the critical path (for instance with carry-lookahead) or slow the clock.

### Which lesson to open

- Gates, CMOS switches, Boolean laws, and De Morgan: [[ARC-02.01]].
- K-maps, muxes, decoders, and combinational blocks: [[ARC-02.02]].
- Adders, subtraction, overflow, and the ALU: [[ARC-02.03]].
- Latches, flip-flops, timing, registers, and FSMs: [[ARC-02.04]].

## Cheat card

| Concept | Rule or Formula |
|---|---|
| De Morgan | $\overline{A \cdot B} = \bar{A} + \bar{B}$ and $\overline{A + B} = \bar{A} \cdot \bar{B}$ |
| Universal gates | `NAND` alone or `NOR` alone can express any Boolean function |
| Half adder | $S = A \oplus B$, $C = A \cdot B$ |
| Full adder | $S = A \oplus B \oplus C_{\text{in}}$, $C_{\text{out}} = A B + C_{\text{in}}(A \oplus B)$ |
| Signed overflow | $V = C_{n-1} \oplus C_n$ (carry into MSB XOR carry out of MSB) |
| Carry-lookahead | $G_i = A_i B_i$, $P_i = A_i \oplus B_i$, $C_{i+1} = G_i + P_i C_i$ |
| Setup constraint | $t_{\text{clk-to-Q}} + t_{\text{comb,max}} + t_{\text{setup}} \le T_{\text{clk}}$ |
| Hold constraint | $t_{\text{clk-to-Q}} + t_{\text{comb,min}} \ge t_{\text{hold}}$ |
| $k$-input mux | $2^k$ data inputs, $k$ select lines, 1 output |
| $k$-to-$2^k$ decoder | Exactly one output asserted for each binary input code |
| Moore vs Mealy | Moore outputs depend only on state; Mealy depends on state and inputs |

**One sentence:** Combinational logic computes answers from right now; sequential logic adds a clock edge so answers can depend on what happened before.
