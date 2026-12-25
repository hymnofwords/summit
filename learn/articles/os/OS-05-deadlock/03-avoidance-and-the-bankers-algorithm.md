---
id: OS-05.03
title: "Deadlock avoidance and the Banker's algorithm"
level: L4
hard: true
prereqs: ["OS-05.01"]
cues: ["deadlock avoidance", "Banker's algorithm", "Dijkstra", "safe state", "unsafe state", "safe sequence", "Allocation Max Need Available"]
---

> [!story] The cautious small-town banker
> A banker holds **$10k** cash and grants lines of credit to three builders. Builder A can borrow up to $7k (has $3k), Builder B up to $5k (has $2k), Builder C up to $4k (has $2k)—leaving **$3k in the vault**. Before lending *another* dollar, the banker asks: *"Can I still guarantee at least one builder can finish, repay everything they owe, giving me enough cash to fund the next, and eventually everyone?"* If yes, the state is **safe**. If no, the banker tells the borrower to wait—even though the vault isn't empty yet!

Unlike prevention (which restricts *how* locks are acquired), **deadlock avoidance** inspects every resource request dynamically and refuses any grant that would push the system into an **unsafe state**.

### Safe vs Unsafe states

- **Safe state**: there exists **at least one execution sequence** $\langle P_{i_1}, P_{i_2}, \dots, P_{i_n} \rangle$ such that each process's remaining maximum resource needs can be met using `Available` plus everything released by processes finishing earlier in the sequence. **Safe $\implies$ guaranteed NO deadlock!**
- **Unsafe state**: no such guaranteed sequence exists. **Unsafe $\neq$ already deadlocked!** (Processes *might* finish without ever hitting their declared max—yet if they all ask for their max simultaneously, deadlock is inevitable.)

```text
  [  Safe States  ]   [ Unsafe (not deadlocked yet)  [ Deadlock ] ]
```

### Data structures of Banker's Algorithm

For $n$ processes and $m$ resource types (`A, B, C, ...`):
- **`Available[m]`**: vector of currently free instances of each resource.
- **`Max[n][m]`**: maximum total demand process $i$ declared it could ever hold.
- **`Allocation[n][m]`**: instances currently held by process $i$.
- **`Need[n][m] = Max[n][m] - Allocation[n][m]`**: remaining instances process $i$ might still request.

#### Safety check algorithm

1. Set `Work = Available.copy()` and `Finish[0..n-1] = false`.
2. Find any process $i$ with `Finish[i] == false` **and** `Need[i] <= Work` (element-wise across all $m$ resource types).
3. If found: assume $P_i$ finishes and releases its holdings $\to$ `Work = Work + Allocation[i]`, `Finish[i] = true`, go to Step 2.
4. If all `Finish[i] == true` $\implies$ **SAFE**! Otherwise $\implies$ **UNSAFE**.

#### Request algorithm (when $P_i$ requests vector `Req`)

1. Check `Req <= Need[i]` (else error: exceeded declared max!).
2. Check `Req <= Available` (else `P_i` must wait—not enough free right now).
3. **Pretend** to grant: `Available -= Req`, `Allocation[i] += Req`, `Need[i] -= Req`.
4. Run **Safety check**. If **SAFE**, commit the grant! If **UNSAFE**, **roll back** and make `P_i` wait!

### Complete worked trace

3 resource types `(A, B, C)`. Currently `Available = (3, 3, 2)`.

| Process | `Allocation` | `Max` | `Need = Max - Alloc` |
|---|:-:|:-:|:-:|
| `P0` | `(0, 1, 0)` | `(7, 5, 3)` | `(7, 4, 3)` |
| `P1` | `(2, 0, 0)` | `(3, 2, 2)` | `(1, 2, 2)` |
| `P2` | `(3, 0, 2)` | `(9, 0, 2)` | `(6, 0, 0)` |
| `P3` | `(2, 1, 1)` | `(2, 2, 2)` | `(0, 1, 1)` |
| `P4` | `(0, 0, 2)` | `(4, 3, 3)` | `(4, 3, 1)` |

**Check 1: Is the initial state safe?**
Start `Work = (3, 3, 2)`:
- `P0` needs `(7,4,3)` > `(3,3,2)` (skip).
- `P1` needs `(1,2,2)` $\le$ `(3,3,2)` $\implies$ run **`P1`**! `Work = (3,3,2) + (2,0,0) = (5,3,2)`.
- `P3` needs `(0,1,1)` $\le$ `(5,3,2)` $\implies$ run **`P3`**! `Work = (5,3,2) + (2,1,1) = (7,4,3)`.
- `P4` needs `(4,3,1)` $\le$ `(7,4,3)` $\implies$ run **`P4`**! `Work = (7,4,3) + (0,0,2) = (7,4,5)`.
- `P0` needs `(7,4,3)` $\le$ `(7,4,5)` $\implies$ run **`P0`**! `Work = (7,4,5) + (0,1,0) = (7,5,5)`.
- `P2` needs `(6,0,0)` $\le$ `(7,5,5)` $\implies$ run **`P2`**! `Work = (7,5,5) + (3,0,2) = (10,5,7)`.

All finished! Safe sequence: **`<P1, P3, P4, P0, P2>`** $\implies$ **SAFE!**

**Check 2: `P1` requests `Req = (1, 0, 2)`. Grant immediately?**
- `Req (1,0,2) <= Need[P1] (1,2,2)`? Yes. `<= Available (3,3,2)`? Yes.
- Hypothetical state: `Available = (2,3,0)`, `Alloc[P1] = (3,0,2)`, `Need[P1] = (0,2,0)`.
- Safety check with `Work = (2,3,0)`: **`P1`** runs (`Need (0,2,0) <= (2,3,0)` $\to$ `Work=(5,3,2)`), then **`P3`** (`(7,4,3)`), **`P4`** (`(7,4,5)`), **`P0`** (`(7,5,5)`), **`P2`** (`(10,5,7)`). **SAFE — grant!**

**Check 3: From the *new* state (`Available = (2,3,0)`), `P0` requests `(0, 2, 0)`.**
- Fits `Need[P0]` and `Available`, leaving hypothetical `Work = (2, 1, 0)`.
- Scan every `Need` against `(2, 1, 0)`: `P0(7,2,3)`, `P1(0,2,0)`, `P2(6,0,0)`, `P3(0,1,1)`, `P4(4,3,1)`. **NONE fit!** (**0` < `1` on C for `P3`, `2` > `1` on B for `P1`!**)
- **UNSAFE — refuse request and make `P0` wait!**

### Why general-purpose OSes almost never run Banker's algorithm

1. **Dynamic processes & resources**: processes don't know their maximum memory/locks/files up front.
2. **Low utilisation**: holding back reserves even when safe sequences fail conservatively wastes resources.
3. **Runtime cost**: $O(m n^2)$ per resource request is far too slow for millions of locks per second!

### Common mistakes

> [!watch] Saying an **unsafe** state *is* a deadlock
> In Check 3 above, nobody is deadlocked *yet*—`P3` might politely exit early without ever requesting resource `C`. Banker's refuses solely because safety can no longer be *guaranteed*.

> [!watch] Forgetting to add `Allocation[i]` (NOT `Max[i]`) back to `Work`
> When `P_i` finishes, it releases what it **currently held** (`Allocation[i]`), not `Max[i]`! (Wait—you already subtracted `Need` implicitly because you never actually subtracted `Need` from `Work` during the test!)

### Check yourself

<details class="answer">
<summary>What is the time complexity of Banker's safety check for $n$ processes and $m$ resource types?</summary>

Up to $n$ passes scanning up to $n$ unfinished processes, comparing/adding length-$m$ vectors each time: **$O(m \cdot n^2)$**.
</details>

<details class="answer">
<summary>From the original state in our table (`Available = (3,3,2)`), could `P4` safely request `(3, 3, 0)`?</summary>

`Req <= Need[P4] (4,3,1)` and `<= Available (3,3,2)`. Pretend grant leaves `Work = (0, 0, 2)`. Check every `Need` against `(0,0,2)`: `P0(7,4,3)`, `P1(1,2,2)`, `P2(6,0,0)`, `P3(0,1,1)`, `P4(1,3,1)`. **None fit!** Unsafe—must **wait**!
</details>
