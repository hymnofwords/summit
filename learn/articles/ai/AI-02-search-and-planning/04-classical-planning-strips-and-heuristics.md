---
id: AI-02.04
title: "Classical planning: STRIPS and heuristics"
level: L4
hard: false
prereqs: ["AI-02.02"]
cues: ["STRIPS", "classical planning", "PDDL", "precondition add delete lists", "delete relaxation", "planning graph", "FF heuristic", "forward vs backward search", "frame problem"]
---

> [!story] Beyond black-box states
> In $\text{A}^*$ pathfinding, states are opaque atoms—the solver doesn't know what lives *inside* a state, so a human must hand-craft a custom heuristic for every single problem. **Classical planning** exposes the *structure* of states and actions as logical facts, letting a single general-purpose planner automatically invent strong heuristics for robotics, logistics, and manufacturing.

### The STRIPS representation (and PDDL)

In **STRIPS** (Stanford Research Institute Problem Solver, 1971—modernised as **PDDL**, the Planning Domain Definition Language):
- A **state** is a conjunction (set) of positive ground literals (facts) that are currently true (using the **closed-world assumption**: any unlisted fact is false).
  - Example: `At(Truck1, Depot) ∧ At(Pkg1, Depot) ∧ Empty(Truck1)`.
- A **goal** is a conjunction of literals that must hold in the final state (partial specification—unmentioned facts may be true or false).
- An **action schema** has three parts:
  - **Precondition (`PRE`):** literals that must hold to execute the action.
  - **Add list (`ADD`):** facts made **true** by the action.
  - **Delete list (`DEL`):** facts made **false** by the action.

```text
Action: Load(pkg, truck, loc)
  PRE: At(pkg, loc) ∧ At(truck, loc)
  ADD: In(pkg, truck)
  DEL: At(pkg, loc)
```

Applying action $a$ in state $s$ (valid iff $\text{PRE}(a) \subseteq s$) yields:

$$\text{RESULT}(s, a) = (s \setminus \text{DEL}(a)) \cup \text{ADD}(a)$$

Notice how cleanly this solves the **frame problem**: every fact *not* mentioned in `ADD` or `DEL` stays unchanged automatically!

### Forward (progression) vs backward (regression) search

- **Forward search (progression):** Start at the initial state $s_0$ and apply applicable actions until the goal is a subset of $s$. Easy to implement, but high branching factor (many irrelevant actions exist in large warehouses!).
- **Backward search (regression):** Start at the goal $G$ and pick actions whose `ADD` list contributes to $G$ (and whose `DEL` list doesn't clobber another needed literal in $G$!). The regressed subgoal before $a$ is:
  $$G' = (G \setminus \text{ADD}(a)) \cup \text{PRE}(a)$$
  Backward search focuses on relevant actions, though it can be trickier with variables and conflicting subgoals.

### Domain-independent heuristics: delete relaxation

How does a planner like **Fast-Forward (FF)** or **Fast Downward** automatically compute an accurate heuristic $h(s)$ for *any* domain it has never seen before?

**Ignore all delete lists!** In the **delete-relaxed problem**, once a fact becomes true, it stays true forever—actions only accumulate facts monotonically!

- Checking whether the goal is reachable in the relaxed problem takes **polynomial time** (build a relaxed **planning graph**, alternating fact layers $F_i$ and action layers $A_i$ until all goal facts appear!).
- **Optimal relaxed cost ($h^+$):** length of the shortest relaxed plan (admissible, though NP-hard to compute exactly).
- **$h_{\max}$:** earliest layer where all goal facts appear (admissible, fast, often weak).
- **$h_{\text{add}}$:** sum of individual earliest layers of each goal fact (faster, *inadmissible* when actions achieve multiple goals at once, very informative).
- **$h_{\text{FF}}$ (Fast-Forward heuristic):** extract *one* concrete relaxed plan by walking backwards greedily from the goal layer, and return its action count! (Fast, usually inadmissible, extraordinarily effective in practice.)

> [!why] Subgoal independence assumption
> Most automated planning heuristics work because they temporarily pretend subgoals don't interfere (no deletes). Real plans occasionally run into **Sussman's anomaly**—where fixing subgoal A undoes subgoal B—so the search layer ($\text{A}^*$, greedy best-first, or enforced hill-climbing) corrects the heuristic's optimism!

> [!pause] Check your understanding
> In the `Load(pkg, truck, loc)` action above, suppose the initial state is `{At(P1, A), At(T1, A)}`. What is the exact state after executing `Load(P1, T1, A)`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Apply $(s \setminus \text{DEL}) \cup \text{ADD}$: remove `At(P1, A)` and add `In(P1, T1)`, leaving **`{At(T1, A), In(P1, T1)}`**.
> </details>
