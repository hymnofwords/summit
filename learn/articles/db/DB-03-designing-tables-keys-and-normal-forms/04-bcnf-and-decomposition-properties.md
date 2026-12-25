---
id: DB-03.04
title: "BCNF and decomposition properties"
level: L4
hard: true
prereqs: ["DB-03.03"]
cues: ["BCNF", "Boyce-Codd normal form", "3NF vs BCNF", "lossless join", "dependency preservation", "overlapping candidate keys", "BCNF decomposition", "spurious tuples"]
---

**Boyce-Codd Normal Form (BCNF)** closes the single tiny loophole left by 3NF: the rule that allowed $X \to A$ when $A$ is a prime attribute.

> [!why] Definition of BCNF
> A relation $R$ is in **BCNF** if for **every non-trivial** functional dependency $X \to Y$ in $F^+$, **$X$ is a superkey of $R$**.

Every BCNF table is automatically in 3NF, 2NF, and 1NF. In 95% of real-world schemas, 3NF and BCNF are identical. They diverge only when a table has **two or more overlapping composite candidate keys**.

### Classic case where 3NF passes but BCNF fails

Consider `tutoring(student, subject, tutor)` with business rules:
1. Each tutor teaches only **one** subject: `tutor` $\to$ `subject`.
2. Each student has only **one** tutor per subject: `(student, subject)` $\to$ `tutor`.

Find the candidate keys:
- `{(student, subject)}` determines `tutor` $\implies$ candidate key!
- `{(student, tutor)}` determines `subject` $\implies$ candidate key!

Every attribute (`student`, `subject`, `tutor`) is **prime**.
- Is it in **3NF**? Yes! Because in `tutor -> subject`, `subject` is prime.
- Is it in **BCNF**? **No!** `tutor` is *not* a superkey, yet `tutor -> subject` repeats which subject Tutor Ravi teaches on every row for every student Ravi tutors!

### Two essential properties of any decomposition

When you split a relation $R$ into $R_1, R_2, \dots, R_k$, you must check two properties:

1. **Lossless-join property:** joining the decomposed tables back together recovers the *exact* original rows—no missing rows and no **spurious (invented) tuples**.
   - **Binary test:** splitting $R$ into $(R_1, R_2)$ is lossless if and only if the shared columns $R_1 \cap R_2$ form a superkey of $R_1$ *or* a superkey of $R_2$:
     $$(R_1 \cap R_2) \to R_1 \quad \text{or} \quad (R_1 \cap R_2) \to R_2$$
2. **Dependency preservation:** every FD in $F$ can be checked by inspecting a **single** table (using `PRIMARY KEY` / `UNIQUE`), without performing a join across tables on every `INSERT` or `UPDATE`.

### What happens when we decompose `tutoring` into BCNF?

Using the violating FD `tutor -> subject`, split `tutoring` into:
- `tutors(tutor PK, subject)`
- `student_tutors(student, tutor, PK (student, tutor))`

Check both properties:
- **Lossless?** Shared column is `{tutor}`. `tutor` is the PK (superkey) of `tutors`. **Yes, lossless!**
- **Dependency-preserving?** We enforce `tutor -> subject` in `tutors`. What about `(student, subject) -> tutor`? No single table contains all three columns! A database could insert `(Asha, Ravi)` and `(Asha, Priya)` where both Ravi and Priya teach Maths—violating the business rule unless enforced via a trigger or extra column.

> [!watch] The fundamental theorem of database normalisation
> - **BCNF:** always achieves a **lossless-join** decomposition with zero FD redundancy, but **cannot always** preserve all dependencies.
> - **3NF:** always achieves a **lossless-join AND dependency-preserving** decomposition (via Bernstein's synthesis algorithm).
>
> In practice, choose **BCNF** unless enforcing a cross-table constraint is genuinely expensive or fragile, in which case **3NF** (often with a carefully documented composite `UNIQUE` constraint) is the pragmatic winner.

### Worked trap: a lossy decomposition

Suppose `scores(student, city, score)` has `student -> city` and `student -> score`. If you mistakenly split it into `(student, city)` and `(city, score)`:
- Shared column is `{city}`.
- Does `city -> student`? No. Does `city -> score`? No!
- Rejoining two students who both live in Pune pairs each student with the *other* student's score—creating **spurious tuples**. Never decompose on a non-key shared attribute.

### BCNF decomposition algorithm

```pseudo
result = { R }
while some table S in result violates BCNF due to non-trivial FD (X -> Y) in S:
    // X+ intersected with S gives all columns determined by X inside S
    replace S with:
        S1 = X union Y
        S2 = S - (Y - X)
return result
```

Note that the order in which you pick violating FDs can yield different valid BCNF schemas—one may preserve more dependencies than another, so check which FDs survive in each candidate split.

> [!pause] Pause and check
> Suppose a table `R(A, B, C)` has FDs `A -> B` and `B -> C`. What happens if you decompose along `A -> B` first vs `B -> C` first?
> <details class="answer">
> <summary>Reveal answer</summary>
> Decomposing along `B -> C` first gives `R1(B, C)` and `R2(A, B)`—**both** in BCNF, lossless, and preserving both FDs! Decomposing along `A -> B` first gives `R1(A, B)` and `R2(A, C)`—which is lossless and in BCNF, but loses `B -> C` (not dependency-preserving). Always inspect the surviving FDs!
> </details>
