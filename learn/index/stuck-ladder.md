## The 8-Step Stuck Ladder & Polya's Four Phases

Use this structured diagnostic routine whenever you are stuck on a problem. It is general and **never** uses a problem's hidden tags.

### Polya's Four Phases ([[book:POLYA:OPS/xhtml/fm4.html|Polya — How to Solve It List]])
1. **Understand the problem** — What is the input, output, constraint, and exact condition? Work every sample by hand.
2. **Devise a plan** — Connect to a known pattern, simplify the problem, try small $n$, look for an invariant or monotonicity.
3. **Carry out the plan** — Check every step of the reasoning and hunt for a counterexample *before* coding.
4. **Look back** — Verify edge cases ($n = 1$, all equal, overflow, zero), check complexity, and record the lesson.

### The 8-Step Stuck Method (see [[ADH-01]] & [[REF-09]])
1. **Re-read the statement slowly** — Check if you misread a constraint, indexing rule, or tie-breaker.
2. **Trace small cases by hand ($n = 1, 2, 3, 4$)** — Write the brute-force answer and inspect the pattern.
3. **Read the constraints as clues** — Open [[IDX-constraints|Constraint → Technique Table]] to narrow down target complexity.
4. **Match the symptom** — Open [[IDX-symptoms|Symptom & Pattern Index]] for what the problem *feels* like.
5. **Simplify a dimension** — Fix one variable, assume the array is sorted, or solve on a line/tree first.
6. **Flip the viewpoint** — Work backwards from the end, count the complement, swap roles of index and value, or sum by contribution.
7. **Look for structure** — Is it monotone ([[SRC-05]])? Does an invariant hold ([[MTH-02]], [[MTH-04]])? Can it be modelled as a graph or flow ([[GR-03]], [[GR-10]])?
8. **Time-box and escalate honestly** — After your time box expires, use Tier-2 concept hints (recorded as Hint 1) or upsolve carefully ([[CON-02]]).

### Supporting Method Books
- [[book:POLYA:OPS/xhtml/part1.html|Polya — Part I: In the Classroom]]
- [[book:POLYA:OPS/xhtml/part3.html|Polya — Part III: Short Dictionary of Heuristic]]
- [[book:ZTZ:28|Zeitz — Strategies for Investigating Problems (pp. 28–52)]]
- [[book:ENG:387|Engel — Further Problem-Solving Strategies (p. 387)]]
- [[book:ADM:442|Skiena — How to Design Algorithms (pp. 442–447)]]
