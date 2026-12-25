---
id: AI-02.03
title: "Adversarial search and alpha-beta"
level: L4
hard: false
prereqs: ["AI-02.01", "GAM-01"]
cues: ["minimax", "alpha-beta pruning", "adversarial search", "zero-sum game", "evaluation function", "quiescence search", "horizon effect", "iterative deepening game engine", "transposition table", "Zobrist hashing"]
---

> [!story] Thinking against someone who wants you to lose
> In single-agent search, the maze doesn't fight back. In Chess or Connect Four, every brilliant plan you spot meets an opponent actively trying to ruin it. **Minimax** evaluates a game tree by assuming both players play perfectly—and **alpha-beta pruning** lets you ignore huge swaths of moves that can *never* affect the final decision.

### Minimax for two-player zero-sum games

For a deterministic, turn-based, perfect-information, zero-sum game with players **MAX** (trying to maximise utility) and **MIN** (trying to minimise utility):

$$\text{MINIMAX}(s) = \begin{cases} \text{UTILITY}(s) & \text{if } s \text{ is terminal}, \\ \max_{a \in A(s)} \text{MINIMAX}(\text{RESULT}(s, a)) & \text{if player}(s) = \text{MAX}, \\ \min_{a \in A(s)} \text{MINIMAX}(\text{RESULT}(s, a)) & \text{if player}(s) = \text{MIN}. \end{cases}$$

Minimax runs a DFS to the leaves: time $O(b^m)$, space $O(bm)$. For chess ($b \approx 35$, $m \approx 80$), $35^{80}$ is impossible! So real engines stop at a cutoff depth $d$ and call a heuristic **evaluation function** `EVAL(s)` (material balance + positional features).

### Alpha-beta pruning

Maintain two bounds along the active root-to-node path:
- **$\alpha$:** the **highest** value MAX is *already guaranteed* to achieve somewhere along the path (starts at $-\infty$).
- **$\beta$:** the **lowest** value MIN is *already guaranteed* to achieve somewhere along the path (starts at $+\infty$).

Whenever **$\alpha \ge \beta$** (i.e. $\beta \le \alpha$), the current branch **cannot possibly improve** the caller's choice—prune all remaining sibling moves immediately!

```pseudo
function alpha_beta(state, depth, alpha, beta, maximizing):
    if depth == 0 or is_terminal(state):
        return eval(state)
    if maximizing:
        value = -inf
        for move in ordered_moves(state):
            value = max(value, alpha_beta(apply(state, move), depth - 1, alpha, beta, false))
            alpha = max(alpha, value)
            if alpha >= beta:
                break    // beta cutoff
        return value
    else:
        value = +inf
        for move in ordered_moves(state):
            value = min(value, alpha_beta(apply(state, move), depth - 1, alpha, beta, true))
            beta = min(beta, value)
            if beta <= alpha:
                break    // alpha cutoff
        return value
```

> [!why] Why alpha-beta is *exact*
> Suppose MAX already found a move scoring $\alpha = 5$ elsewhere. Now we explore a second move where MIN replies and achieves $v = 3$ (so $\beta = 3 \le \alpha = 5$). Even if MIN's remaining unexamined replies score $100$ or $-10$, MIN will *at least* keep the $3$—so this move can never beat $\alpha = 5$ for MAX! Pruning never changes the minimax value or best move.

### The power of move ordering

- **Worst-case order:** No cutoffs occur $\to O(b^m)$ (same as plain minimax).
- **Random order:** Roughly $O(b^{3m/4})$.
- **Optimal move order** (strongest move checked first at every node): **$O(b^{m/2})$**!

In plain English: optimal move ordering **doubles the search depth** for the exact same time budget! For chess ($b \approx 35$), searching depth 8 instead of depth 4 evaluates $35^4 \approx 1.5\text{M}$ nodes instead of $35^8 \approx 2.2\text{T}$!

Real game engines stack four practical upgrades onto alpha-beta:
1. **Iterative deepening:** Search depth 1, 2, 3, ... so the previous depth's best move is searched *first* at the next depth—and you always have a valid answer when the clock expires!
2. **Transposition tables (Zobrist hashing):** Cache evaluated board positions (different move orders reach the same board!) with exact/upper/lower bound flags.
3. **Quiescence search:** Don't stop at a fixed depth in the middle of a queen trade (**horizon effect**)—keep searching captures and checks until the position is "quiet."
4. **Principal Variation Search (PVS) / Killer heuristic:** Try the first move with a full window and siblings with a fast zero-width probe.

> [!pause] Check your understanding
> A MAX node has already seen child 1 return `6`. Now it evaluates child 2 (a MIN node). Child 2's first grandchild returns `4`. What should happen next?
>
> <details class="answer">
> <summary>Show answer</summary>
> **Beta/alpha cutoff!** MAX has $\alpha = 6$. Child 2 (MIN) gets $\beta = \min(+\infty, 4) = 4$. Since $\beta = 4 \le \alpha = 6$, stop exploring child 2's remaining grandchildren—MIN can force at most 4, so MAX will stick with child 1 (scoring 6).
> </details>
