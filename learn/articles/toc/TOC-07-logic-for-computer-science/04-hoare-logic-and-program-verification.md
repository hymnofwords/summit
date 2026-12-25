---
id: TOC-07.04
title: "Hoare logic and program verification"
level: L5
hard: true
prereqs: ["TOC-07.03", "MTH-02"]
cues: ["Hoare logic", "Hoare triple", "precondition postcondition", "loop invariant", "weakest precondition", "partial vs total correctness", "termination variant", "formal verification", "assignment axiom"]
---

> [!story] Testing shows bugs exist; proofs show they don't
> Edsger Dijkstra famously warned: *"Program testing can be used to show the presence of bugs, but never to show their absence."* When software flies aircraft, runs pacemakers, or secures cryptographic kernels, we want mathematical **proofs** that code satisfies its specification on *every* possible input. **Hoare logic** (1969) connects lines of imperative code directly to logical assertions.

### Hoare triples: partial vs total correctness

A **Hoare triple** is written:

$$\{P\}\; C\; \{Q\}$$

where $P$ is the **precondition** (logical assertion before executing command $C$), $C$ is a program statement, and $Q$ is the **postcondition** (assertion after $C$).

- **Partial correctness ($\models_{\text{par}} \{P\}\; C\; \{Q\}$):** Whenever $P$ holds in the initial state **and $C$ terminates**, $Q$ holds in the final state.
- **Total correctness ($\models_{\text{tot}} \{P\}\; C\; \{Q\}$):** Whenever $P$ holds in the initial state, **$C$ terminates** *and* $Q$ holds in the final state.

(Total correctness = partial correctness + termination!)

### The core inference rules of Hoare logic

1. **Skip:** $\quad \{P\}\; \text{skip}\; \{P\}$
2. **Assignment (works backwards!):**
   $$\{Q[x \mapsto E]\}\; x := E\; \{Q\}$$
   Replace every free occurrence of $x$ in the postcondition $Q$ with the expression $E$. For example, $\{x + 1 = 5\}\; x := x + 1\; \{x = 5\}$ simplifies to $\{x = 4\}\; x := x + 1\; \{x = 5\}$!
3. **Sequential composition:**
   $$\frac{\{P\}\; C_1\; \{R\} \qquad \{R\}\; C_2\; \{Q\}}{\{P\}\; C_1;\; C_2\; \{Q\}}$$
4. **Conditional (`if`):**
   $$\frac{\{P \land B\}\; C_1\; \{Q\} \qquad \{P \land \neg B\}\; C_2\; \{Q\}}{\{P\}\; \text{if } B \text{ then } C_1 \text{ else } C_2\; \{Q\}}$$
5. **While loop (partial correctness):**
   $$\frac{\{I \land B\}\; C\; \{I\}}{\{I\}\; \text{while } B \text{ do } C\; \{I \land \neg B\}}$$
   Here $I$ is the **loop invariant**: true before the loop starts, preserved by every execution of body $C$ (assuming guard $B$ held), and therefore combined with $\neg B$ when the loop exits!
6. **Rule of Consequence (strengthen precondition / weaken postcondition):**
   $$\frac{P' \to P \qquad \{P\}\; C\; \{Q\} \qquad Q \to Q'}{\{P'\}\; C\; \{Q'\}}$$

> [!watch] Why the assignment rule runs *backwards*
> Beginners often try $\{P\}\; x := E\; \{P[x \mapsto E]\}$—which is **wrong**! Test it on $\{x = 0\}\; x := 5\; \{?\}$. Substituting $x \mapsto 5$ into $x = 0$ gives `5 = 0` (false!). Working backwards with **weakest preconditions** handles overwrites cleanly and deterministically.

### Worked proof: total correctness of integer summation

Prove that for $n \ge 0$, the loop computes $s = \sum_{j=1}^n j = n(n+1)/2$:

```pseudo
{ n >= 0 }
i := 0;
s := 0;
while i < n do
    i := i + 1;
    s := s + i;
{ s = n * (n + 1) / 2 }
```

**Choose the loop invariant $I$ and termination variant $V$:**
- $I \equiv \bigl(0 \le i \le n\bigr) \land \bigl(s = i(i + 1)/2\bigr)$
- $V \equiv n - i$

**Verify all five obligations:**
1. **Initialisation:** Before the loop, $i = 0$ and $s = 0$. Given $n \ge 0$, we have $0 \le 0 \le n$ and $0 = 0(1)/2$. So $I$ holds!
2. **Preservation (backwards through body):** Suppose $I \land (i < n)$ holds. Working backwards from $I$:
   - After `s := s + i`, we need `0 <= i <= n` and `s + i = i(i+1)/2`.
   - Before `i := i + 1`, substitute $i \mapsto i+1$: we need `0 <= i+1 <= n` and `s + (i+1) = (i+1)(i+2)/2`.
   - Check from $I \land (i < n)$: since $0 \le i < n$, $0 \le i + 1 \le n$ holds! And $s + (i+1) = \frac{i(i+1)}{2} + (i+1) = \frac{(i+1)(i+2)}{2}$!
3. **Postcondition on exit:** When the loop exits, $I \land \neg(i < n)$ gives $0 \le i \le n$ and $i \ge n$, forcing **$i = n$**. Substituting into $I$ yields **$s = n(n+1)/2$**!
4. **Termination (well-founded variant):** $I$ ensures $V = n - i \ge 0$ throughout. Every iteration executes `i := i + 1`, strictly decreasing $V$ by 1. Since a non-negative integer cannot decrease forever, the loop **must terminate**!

*(Modern tools like **Dafny**, **F\***, **Why3**, and **Coq/Lean** automate Hoare verification by computing weakest preconditions `wp(C, Q)` and discharging the resulting proof obligations via SMT solvers like Z3!)*

> [!pause] Check your understanding
> What is the weakest precondition `wp(C, Q)` for `y := x * 2; z := y + 1` with postcondition `Q: z > 9`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Work backwards: substitute `z -> y + 1` into `z > 9` to get `y + 1 > 9`, i.e. `y > 8`. Then substitute `y -> x * 2` to get `2x > 8`, i.e. **`x > 4`**!
> </details>
