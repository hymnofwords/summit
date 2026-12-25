---
id: PL-05.02
title: "Purity, immutability and persistent data"
level: L3
hard: false
prereqs: ["PL-05.01"]
cues: ["referential transparency", "pure function", "side effects", "immutability", "persistent data structure", "structural sharing", "HAMT", "bitmapped trie", "memoization", "equational reasoning"]
---

> [!story] Editing a book by writing a sticky-note diff
> If someone asks you to add a new paragraph to a library's rare encyclopedia, you do not erase the ink on page 42—you keep the original volume untouched and bind a new edition that copies only the chapter holding your edit while reusing the other 23 unchanged volumes on the shelf. Readers holding yesterday's edition still see yesterday's text with zero locks.

### Pure functions and referential transparency

A function is **pure** if:
1. Its return value depends *solely* on its arguments (no hidden global state, clock, RNG, or file reads).
2. It produces *no observable side effects* (no mutating caller inputs, globals, network, or disk).

Pure functions satisfy **referential transparency**: you can replace any expression `e` with its evaluated result (and vice versa) anywhere in a program without changing behaviour. That single law unlocks:
- **Equational reasoning:** `f(x) + f(x)` is guaranteed equal to `2 * f(x)`.
- **Memoization:** cache `args -> result` safely—an input's answer never goes stale.
- **Fearless parallelism & reordering:** pure sub-expressions share no mutable state, so data races are mathematically impossible ([[PL-07.01]]).
- **Trivial testing:** no mocks, stubs, or test-order pollution.

### Persistent data structures and structural sharing

Wait: if values cannot be mutated in place, doesn't updating a million-element list or map copy millions of elements? **No!** **Persistent data structures** (also covered in [[DS-13]]) preserve old versions while sharing unchanged subtrees (**structural sharing**).

#### Persistent singly linked list (cons list)

```text
v1 = [B, C, D]
v2 = prepend(A, v1)
v3 = prepend(X, v1)

v2: [A] --+
          v
v1:      [B] -> [C] -> [D] -> Nil
          ^
v3: [X] --+
```

Prepending creates **one** new node pointing straight to `v1`—$O(1)$ time and $O(1)$ space! All three versions coexist validly forever (safe because no node can ever be mutated).

#### Path copying in trees and HAMTs

For random-access arrays and maps, copying a flat array costs $O(n)$. Functional languages (Clojure, Scala, Elm, Haskell `IntMap`) instead use a **Hash Array Mapped Trie (HAMT)** or **persistent vector trie** with a large branching factor—typically $32$ (5 bits of hash or index per level):

- Height of a 1,000,000-element trie: $\lceil \log_{32}(10^6) \rceil = 4$ levels!
- Updating one key copies **only the 4 nodes along the root-to-leaf path** (each up to 32 pointers, compactly packed using a 32-bit bitmap + CPU `popcount` instruction).
- All remaining ~99.99% of the trie is shared unchanged.
- Lookup and "update" both run in effectively constant time: $O(\log_{32} n) \approx 4$–$7$ hops!

| Structure | Lookup | Immutable update | Space per update |
|---|---|---|---|
| Flat array (copy) | $O(1)$ | $O(n)$ | $O(n)$ |
| Cons list | $O(n)$ | $O(1)$ prepend / $O(n)$ mid | $O(1)$ prepend |
| Balanced BST (path copy) | $O(\log_2 n)$ | $O(\log_2 n)$ | $O(\log_2 n)$ |
| **HAMT / 32-way trie** | $O(\log_{32} n)$ | $O(\log_{32} n)$ | $O(\log_{32} n)$ (~4 nodes!) |

> [!why] Why transients bridge batch construction speed
> Building a 1-million-element HAMT one persistent insert at a time allocates 4 million short-lived intermediate nodes. Languages like Clojure offer **transients** (locally mutable views during construction, frozen to an immutable persistent structure when returned) so callers get both batch mutation speed and global immutability guarantees.

> [!pause] Pause and check
> How many levels deep is a 32-way persistent vector trie storing 1 billion ($10^9$) elements, and how many nodes must be copied to change one element?

<details class="answer">
<summary>Answer</summary>

$32^6 = 1{,}073{,}741{,}824 > 10^9$, so the trie is only **6 levels** deep. Updating one element requires copying just 6 nodes (plus the root), sharing the other ~33 million nodes unchanged.
</details>
