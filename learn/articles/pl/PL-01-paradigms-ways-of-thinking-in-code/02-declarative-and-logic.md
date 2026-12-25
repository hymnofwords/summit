---
id: PL-01.02
title: "Declarative and logic programming"
level: L2
hard: false
prereqs: []
cues: ["declarative programming", "logic programming", "Prolog", "Datalog", "unification", "backtracking", "relational algebra", "SQL declarative", "constraint solving", "SLD resolution"]
---

> [!story] Describing the painting instead of the brushstrokes
> Telling a carpenter "hammer a nail at 4 cm, saw along line B, glue edge C" is imperative. Telling an architect "I want a staircase that clears 2.8 m with 14 equal risers and passes fire code" is declarative. The architect's specification says what properties the answer must satisfy and leaves the construction plan to a specialist.

Declarative languages invert the normal contract of programming: you state **what** result or relationship you want, and a runtime engine (a query optimiser, constraint solver, or resolution prover) decides **how** to compute it. Because execution order is decoupled from the specification, the engine is free to reorder operations, use indexes, parallelise work, or prune impossible branches automatically.

### Relational programming: SQL and relational algebra

The most commercially successful declarative language is SQL. When you write a query joining `orders` and `customers`, you never write a `for` loop or choose whether to probe a hash table or binary-search a B+tree:

```sql
SELECT c.name, SUM(o.amount) AS total
FROM customers c
JOIN orders o ON o.customer_id = c.id
WHERE o.status = 'paid'
GROUP BY c.name
HAVING SUM(o.amount) > 1000;
```

Underneath, the database translates SQL into **relational algebra**—selection ($\sigma$), projection ($\pi$), join (⋈), union ($\cup$), difference ($-$), and aggregation ($\gamma$). Because relational operators satisfy algebraic laws (for instance, pushing selections down below joins when they only reference one side), a cost-based optimiser rewrites your logical query into a fast physical execution plan (see [[DB-01]]).

You specify the invariant; the planner picks nested loops, hash joins, or merge joins based on table sizes and histograms.

### Logic programming: facts, rules, unification and backtracking

Logic programming pushes the declarative idea further: a program *is* a collection of logical statements (specifically **Horn clauses**, rules with at most one positive conclusion). Computation is automated proof search.

Consider a family-tree knowledge base written in Prolog-like notation:

```pseudo
% Facts (ground assertions)
parent(alice, bob).
parent(bob, carol).
parent(bob, dave).
parent(carol, eve).

% Rules: head :- body  (head holds if every goal in body holds)
grandparent(X, Z) :- parent(X, Y), parent(Y, Z).
ancestor(X, Z)    :- parent(X, Z).
ancestor(X, Z)    :- parent(X, Y), ancestor(Y, Z).
```

Notice that `ancestor` has no explicit loop counter or visited array—it is simply the transitive closure of `parent`. When you query `?- grandparent(alice, Who).`, the engine relies on two core mechanisms:

1. **Unification.** Unlike one-way assignment (`x = 5`), unification is two-way structural matching. It searches for the most general substitution $\theta$ making two terms identical. Unifying `parent(alice, Y)` with `parent(alice, bob)` binds `Y = bob`.
2. **Backtracking search (SLD resolution).** The engine tries matching rules top-to-bottom and subgoals left-to-right (depth-first search). When a subgoal succeeds, it moves to the next goal; when a subgoal fails, it rewinds to the most recent choice point, undoes variable bindings created since then, and tries the next matching clause.

For `grandparent(alice, Who)`:
- `parent(alice, Y)` matches `parent(alice, bob)`, binding `Y = bob`.
- `parent(bob, Z)` matches `parent(bob, carol)` → yields `Who = carol`.
- Asking for another answer backtracks into `parent(bob, Z)` → matches `parent(bob, dave)` → yields `Who = dave`.
- No more matches remain → fails and terminates.

> [!watch] Watch out: logic programming is not magic search
> Standard Prolog uses depth-first search without cycle detection and evaluates clauses in written order. Reversing the two recursive goals in `ancestor(X, Z) :- ancestor(X, Y), parent(Y, Z).` causes infinite left recursion! Pure **Datalog** solves this by forbidding nested function symbols and guaranteeing polynomial-time bottom-up evaluation with termination—making it popular for static analysis, build dependencies, and security policies.

### Constraint solving and other declarative families

Declarative thinking shows up far beyond SQL and Prolog:

- **Constraint satisfaction / SAT / SMT solvers** accept formulas over booleans, bit-vectors, or integers and find satisfying assignments using techniques like CDCL or simplex.
- **Regular expressions and grammars** ([[CMP-02]], [[CMP-03]]) declare sets of strings; finite automata or parsers execute them.
- **Build systems and spreadsheets** (Make, Nix, Excel) declare dependency graphs; the runtime schedules recomputation when inputs change.

The trade-off of declarative code is **loss of direct performance control**. When the optimiser chooses poorly—a full table scan instead of an index, or exponential backtracking in Prolog—you must understand the execution model underneath to reshape the specification or add hints (like indexes in SQL or cuts in Prolog).

> [!pause] Pause and check
> Why can a Prolog rule like `append([], Ys, Ys). append([X|Xs], Ys, [X|Zs]) :- append(Xs, Ys, Zs).` run *both* forwards (concatenating two lists) and backwards (finding all ways to split one list)?

<details class="answer">
<summary>Answer</summary>

Because unification treats arguments symmetrically as constraints rather than separating inputs from outputs. Binding the third argument and leaving the first two unbound simply asks the prover to find substitutions that satisfy the same structural equation.
</details>
