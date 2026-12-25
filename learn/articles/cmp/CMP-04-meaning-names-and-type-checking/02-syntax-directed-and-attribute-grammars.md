---
id: CMP-04.02
title: "Syntax-directed translation and attribute grammars"
level: L3
hard: false
prereqs: ["CMP-03.01"]
cues: ["syntax-directed translation", "attribute grammar", "synthesized attribute", "inherited attribute", "S-attributed", "L-attributed", "AST visitor pattern"]
---

> [!story] Passing notes up and down a family tree
> Some facts about an AST node bubble **upward** from its children: the type of `a + b` depends on the types of `a` and `b`. Other facts trickle **downward** from parents and older siblings: the expected return type of `return e;` comes from the enclosing function signature, and the declaration type in `int a, b, c;` flows sideways from `int` into `a`, `b`, and `c`. Attribute grammars formalise both directions cleanly.

Donald Knuth (1968) introduced **attribute grammars** to attach semantic rules directly to CFG productions (or AST node classes). Every node holds named **attributes** computed by semantic equations.

### Synthesized vs inherited attributes

| Kind | Data flows from | Classic compiler examples |
|---|---|---|
| **Synthesized** | **Children → Parent** (bottom-up) | Expression value (const eval), inferred type, code size, emitted IR string, free variables |
| **Inherited** | **Parent or left siblings → Child** (top-down) | Expected type (in bidirectional typing), current symbol scope, loop break/continue target label, indentation level |

Consider computing the decimal value of a binary number `101.1`:
- For integer digits, `val` flows **up** (synthesized), or `place` flows **down** (inherited) while `val` adds up.
- For type checking `let x: Float = 0;`: the annotation `Float` flows **down** (inherited expected type) so `0` can be checked as a float literal, while a synthesized `type` flows back **up** for verification!

### S-attributed vs L-attributed grammars

Two restricted classes guarantee single-pass evaluation during parsing:
1. **S-attributed:** uses *only* **synthesized** attributes. Can be evaluated trivially on the fly during **bottom-up LR** parsing (each `reduce` computes the parent's attribute from popped children on the value stack!).
2. **L-attributed:** allows synthesized attributes *plus* inherited attributes that depend **only** on the parent or siblings strictly to the **left** (never to the right!). Can be evaluated in a single **top-down recursive-descent (LL)** pass—just pass inherited attributes as function parameters and return synthesized attributes as return values!

```pseudo
// Classic L-attributed pattern in a recursive-descent / AST visitor:
//   `env` and `expectedRetType` are INHERITED (passed down as arguments)
//   returned `Type` is SYNTHESIZED (passed back up!)
fun checkExpr(node, env, expectedRetType) -> Type:
    match node:
        IntLit(_)       -> return INT
        Var(name)       -> return lookup(env, name)
        Add(lhs, rhs)   ->
            tL = checkExpr(lhs, env, expectedRetType)
            tR = checkExpr(rhs, env, expectedRetType)
            return unifyAdd(tL, tR)
```

### Dependency DAGs and cycles

In general (multi-pass) attribute grammars, semantic equations define a **dependency graph** across AST nodes. As long as that graph is a **DAG** (acyclic), there exists a valid topological evaluation order—which is how modern query-based incremental compilers (**Salsa** in `rustc`, **Adapton**) evaluate attributes on demand and memoise every result! A cycle (e.g. `A`'s width depends on `B`'s width which depends on `A`'s width) is a **circularity error** requiring either a fixed-point solver or explicit user annotation.

> [!pause] Pause and check
> In `return expr;`, classify (a) the enclosing function's declared return type as seen by `expr`, and (b) the computed type of `expr` itself, as synthesized or inherited.

<details class="answer">
<summary>Answer</summary>

(a) The enclosing function's return type flows *downward* from parent to child, so it is **inherited**. (b) The computed type of `expr` bubbles *upward* from `expr`'s sub-expressions, so it is **synthesized**.
</details>
