---
id: ADV-03.01
title: "Ali Baba's cave and graph 3-coloring"
level: L4
hard: false
prereqs: []
cues: ["Ali Baba cave", "3-coloring", "cut-and-choose", "video recording", "non-transferability", "soundness"]
---

### Ali Baba's cave (Quisquater et al., 1989)

![Three-move Sigma protocol sequence diagram showing Commit t, Challenge c, Response s, and verification check](img/overview.svg)

> [!picture] Two passages joined by a magic door
> A ring-shaped cave splits into paths **A** and **B**, joined at the back by a locked door. Peggy claims she knows the secret password to open the door; Victor wants proof—*without hearing the password*.
>
> 1. Victor waits **outside** while Peggy walks into the cave (randomly picking A or B).
> 2. Victor walks to the entrance and shouts: *"Come out of **A**!"* (or **B**, chosen uniformly at random!).
> 3. If Peggy knows the password, she opens the door if needed and **always** walks out the requested side!
> 4. If Peggy is bluffing, she only has a **50% chance** of already being on the side Victor called!
>
> Repeat **40 times**: a cheater survives with probability $(1/2)^{40} < 10^{-12}$!

**Why a video recording convinces nobody else!**
Peggy and Victor could have **colluded before recording**: *"I'll go down A, you shout A!"* So the video looks identical to a real proof—even though Peggy never knew the password! That intuition is literally the **Simulation Paradigm**!

### Zero-knowledge proof for Graph 3-Coloring (Goldreich, Micali, Wigderson, 1986)

Can Peggy prove a huge graph $G = (V, E)$ is **3-colorable** without revealing the coloring?
1. **Randomly permute** the 3 colors `{Red, Green, Blue}` (one of 6 permutations!).
2. **Commit** separately to every vertex's color: $C_v = H(\text{color}(v) \parallel r_v)$. Send all commitments to Victor.
3. **Challenge:** Victor picks **one random edge $(u, v) \in E$** and demands Peggy open *only* $C_u$ and $C_v$.
4. **Verify:** Victor checks both commitments open validly and **`color(u) != color(v)`**!

- **Zero-knowledge:** For any single edge, Victor only sees two *randomly permuted* distinct colors (e.g., `Green` and `Red`)—zero clue about the global coloring!
- **Soundness:** If $G$ is **NOT** 3-colorable, at least 1 of the $|E|$ edges must share a color, so Victor catches Peggy with probability $\ge 1 / |E|$ per round! Repeat $k \cdot |E|$ rounds for soundness error $\le e^{-k}$!
- **Mind-blowing theorem:** Because 3-Coloring is **NP-complete**, **EVERY statement in NP has a zero-knowledge proof!**

### Check yourself

<details class="answer">
<summary>Why does a video recording of Peggy repeatedly passing Ali Baba's cave fail to prove anything to a third party?</summary>

Because Peggy and Victor could have agreed on the sequence of calls ahead of time (equivalently, a **Simulator** can fabricate an indistinguishable transcript without knowing the password). Interactive zero-knowledge proofs are **non-transferable**!
</details>

<details class="answer">
<summary>In zero-knowledge 3-Coloring, why must Peggy randomly re-permute the colors before every single round?</summary>

Otherwise, Victor could remember the exact color of vertex $v$ across rounds and gradually reconstruct Peggy's entire secret 3-coloring edge by edge!
</details>
