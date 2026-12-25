---
id: SYM-02.01
title: "How DES came to be"
level: L2
hard: false
prereqs: []
cues: ["history of DES", "NSA and DES", "Lucifer", "why DES suspicion"]
---

In 1973 the American standards agency asked for a cipher to protect unclassified government data. IBM offered a design that grew from its **Lucifer** cipher. The NSA reviewed it, shortened the key to 56 bits and changed the S-boxes. It became a standard in 1977 and was reviewed again in 1983, 1987 and 1993.

The secret changes caused twenty years of suspicion of a hidden trapdoor. Later evidence pointed the other way for the S-boxes: they had been hardened against **differential cryptanalysis**, a method the public found only around 1990 and IBM already knew. The shorter key remained the fair complaint.

#### Example: fact or rumour

| claim | verdict |
|---|---|
| The key was shortened to 56 bits | fact |
| The S-boxes were altered | fact |
| The S-boxes hide a backdoor | never shown |
| A government could search the keys | true in principle, later shown in public |

It was also the first modern cipher published in full, which let a whole generation of researchers learn by attacking it.

> [!watch] Treating suspicion as proof
> Ask what evidence exists, and what would be expected if the claim were false.

### Check yourself

<details class="answer">
<summary>Which change weakened DES?</summary>

The shorter key.
</details>

<details class="answer">
<summary>What did the S-box changes protect against?</summary>

Differential cryptanalysis.
</details>
