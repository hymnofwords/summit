---
id: CRY-06.04
title: "Groups, generators and subgroups"
level: L4
hard: false
prereqs: []
cues: ["group theory basics", "generator", "cyclic group", "order of element", "safe prime", "subgroup"]
---

A **group** is a set with one operation that is closed and associative, has an identity, and gives every element an inverse. The non-zero numbers mod a prime $p$ form one under multiplication.

The **order** of $g$ is the smallest $k$ with $g^k = 1$. It divides $p-1$. If it equals $p-1$, $g$ is a **generator** and the group is **cyclic**. Smaller orders give **subgroups**.

A **safe prime** is $p = 2q + 1$ with $q$ prime. Then subgroup sizes are only 1, 2, $q$ and $2q$, so there are no small traps. Diffie–Hellman, elliptic curves and zero-knowledge proofs all use this vocabulary.

#### Example: every element of the group mod 23

```python
p = 23
def order(g):
    return next(k for k in range(1, p) if pow(g, k, p) == 1)

by = {}
for g in range(1, p):
    by.setdefault(order(g), []).append(g)
for k in sorted(by):
    print(k, by[k])
```

```output
1 [1]
2 [22]
11 [2, 3, 4, 6, 8, 9, 12, 13, 16, 18]
22 [5, 7, 10, 11, 14, 15, 17, 19, 20, 21]
```

Only orders 1, 2, 11 and 22 appear.

> [!watch] Using an element of small order
> A secret exponent then has few possible results.

### Check yourself

<details class="answer">
<summary>What orders are possible mod 13?</summary>

Divisors of 12: 1, 2, 3, 4, 6, 12.
</details>

<details class="answer">
<summary>What is a generator?</summary>

An element whose powers give the whole group.
</details>
