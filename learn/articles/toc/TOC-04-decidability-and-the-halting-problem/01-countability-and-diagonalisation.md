---
id: TOC-04.01
title: "Countability and diagonalisation"
level: L4
hard: false
prereqs: ["TOC-03.04", "MTH-02"]
cues: ["countably infinite", "uncountable", "Cantor diagonalisation", "bijection", "cardinality of languages", "unrecognisable language exists", "Hilbert hotel", "power set theorem"]
---

> [!story] The infinity gap that breaks algorithms
> Imagine writing down every possible Python program, one per line, sorted by length and then alphabetically. Because every program is a finite string of characters, that list contains **all** programs that will ever be written. Now compare it to the set of all possible boolean questions on strings (all languages $L \subseteq \Sigma^*$). That second list is so vastly bigger that it cannot even be lined up against the first—so most problems have no program at all.

Georg Cantor discovered in 1873 that infinite sets come in strictly different sizes. His **diagonalisation method** is the exact same trick that later powers the undecidability of the halting problem ([[TOC-04.02]]).

![Halting problem diagonalisation table showing machine D flipping every diagonal entry](img/overview.svg)

### Countable vs uncountable sets

Two sets $A$ and $B$ have the same size (cardinality) if there is a **bijection** (one-to-one and onto correspondence) $f: A \to B$.

- A set $A$ is **countable** if it is finite or has the same size as the natural numbers $\mathbb{N} = \{1, 2, 3, \dots\}$ (**countably infinite**, cardinality $\aleph_0$). Equivalently, its elements can be listed in a sequence $a_1, a_2, a_3, \dots$ such that every element appears at some finite index.
- A set is **uncountable** if it is not countable.

Familiar countable sets include:
- **Integers $\mathbb{Z}$:** list them as $0, 1, -1, 2, -2, 3, -3, \dots$.
- **Positive rationals $\mathbb{Q}^+$:** arrange fractions $p/q$ in a 2D grid and traverse diagonals, skipping reduced duplicates.
- **All finite strings $\Sigma^*$:** list by length, and lexicographically within each length (shortlex order).
- **All Turing machines:** every TM has a finite string encoding $\langle M \rangle \in \{0, 1\}^*$. Because the set of all TMs injects into the countable set $\{0, 1\}^*$, **there are only countably infinitely many Turing machines** (and therefore only countably many decidable and recognisable languages!).

### Cantor's diagonalisation proof

**Theorem.** The set of real numbers $\mathbb{R}$ (even just the interval $(0, 1)$) is uncountable.

**Proof.** Suppose for contradiction there is a bijection $f: \mathbb{N} \to (0, 1)$. List the decimal expansions of $f(1), f(2), f(3), \dots$ as rows of an infinite table:

| $n$ | $f(n)$ decimal digits |
|---:|---|
| 1 | `0.` **`3`** `14159...` |
| 2 | `0.5` **`0`** `00000...` |
| 3 | `0.14` **`1`** `4213...` |
| 4 | `0.867` **`5`** `309...` |

Construct a new number $x = 0.d_1 d_2 d_3 \dots \in (0, 1)$ by walking down the **main diagonal** and changing every digit:
- If the $i$-th digit of $f(i)$ is `4`, set $d_i = 5$.
- Otherwise, set $d_i = 4$.

(Using only digits `4` and `5` avoids the dual-expansion edge case `0.4999... = 0.5000...`!)

In the table above, $x = 0.4444\dots$. Does $x$ appear anywhere in the list? No: for every $i \in \mathbb{N}$, $x$ differs from $f(i)$ at the $i$-th decimal place. Therefore $x \neq f(i)$ for all $i$, contradicting that $f$ is onto. Hence $\mathbb{R}$ is uncountable!

### Corollary: unrecognisable languages exist

The set of all languages over $\Sigma = \{0, 1\}$ is the power set $\mathcal{L} = \mathcal{P}(\Sigma^*)$. Enumerate $\Sigma^* = \{s_1, s_2, s_3, \dots\}$. Every language $L \subseteq \Sigma^*$ corresponds uniquely to an infinite binary **characteristic sequence** $\chi_L \in \{0, 1\}^\infty$, where bit $i$ is `1` iff $s_i \in L$.

By the exact same diagonalisation over $\{0, 1\}^\infty$, **$\mathcal{L}$ is uncountable**. Yet there are only countably many Turing machines! By pure counting:

> Almost all languages (uncountably many) are **not even Turing-recognisable**—no program exists to decide them or even list their members.

> [!why] One table proves both theorems
> Replace the rows of Cantor's table with all Turing machines $M_1, M_2, \dots$ and the columns with all strings $s_1, s_2, \dots$. Entry $(i, j)$ says whether $M_i$ accepts $s_j$. Flipping the diagonal gives a language $D = \{s_i : M_i \text{ does not accept } s_i\}$ that disagrees with *every* machine $M_i$—so no TM recognises $D$! That exact diagonal idea powers [[TOC-04.02]].

> [!pause] Check your understanding
> Is the set of all *computable* real numbers countable or uncountable?
>
> <details class="answer">
> <summary>Show answer</summary>
> **Countable!** Every computable real number (like $\pi$, $e$, or $\sqrt{2}$) has a finite TM that computes its digits, and there are only countably many TMs. Therefore almost every real number is *uncomputable*!
> </details>
