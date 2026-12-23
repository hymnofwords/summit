## The 60-second version

**Berlekamp–Massey reads the shortest linear recurrence out of the first terms of a sequence.** Feed it terms modulo a prime. It returns the weights. A second routine then jumps straight to a far term.

The lesson is [[RARE-08.01]]. It covers the repair step, the proof that the result is shortest, the jump by polynomial powering, three examples and the checks that stop a false rule reaching a submission.

The practical recipe has three lines. Compute a few dozen answers with a slow, trusted program. Find the recurrence. Jump to the index you were asked for.

## Use this when

**The index is enormous** but the number of states is small. Lengths like 10^12 or 10^18 beside a width of 3, 4 or 8 are the classic sign.

**You can produce small answers easily** but deriving the recurrence by hand is slow or error prone.

**The quantity comes from a fixed linear process**: walks in a graph, column-by-column tilings, strings avoiding a pattern, or a chain with a few states.

**The answer is required modulo a prime.** Exact arithmetic with division is what makes the method work.

**Not this article:**
- Transform-based multiplication of long polynomials: [[ALG-04]].
- Problems where transitions change with the step number. No constant rule exists then.
- Composite moduli, where the required inverses may be missing.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the slow solution.** A dynamic program for small indices is enough.
2. **Count the states.** That number bounds the length of the recurrence.
3. **Print the terms.** Look for zeros at alternate positions or an irregular start.
4. **Run the method on twice the bound, plus a few.**
5. **Look at the length.** If it is about half the number of terms, you have too few terms or no recurrence.
6. **Test new terms.** Predict values the method never saw.
7. **Jump.** Use polynomial powering for the far index.
8. **If the length is huge,** switch to transform multiplication or rethink the state.

## Cheat card

| You see | Think |
|---|---|
| small width, huge length | column states, find recurrence |
| walks of length k | rule length at most the vertex count |
| prime modulus and a brute force | read the rule from output |
| sum of first k terms | run on running totals |
| large sparse matrix | random projections and minimal polynomial |
| rule length near half the data | do not trust it |

**Numbers to remember.** Give at least 2L terms for length L. A jump costs about 2 L squared per bit of the index. A length of 1000 with a 60-bit index fits comfortably.

**Before you submit.** Test k equal to 0, k below the number of known terms, a sequence of all zeros, and a sequence with an irregular first term.

**The three most common bugs.** Too few terms. Negative input left unreduced. Weights applied in the wrong order.

### Book shelf

The mapped reading is SHP pages 504 to 518. The explanation, examples, programs and tasks here are original. The programs were compared with exhaustive solvers on random inputs, so their behaviour does not rest on any citation.

### Choosing a reliable check

The best test of this method is brute force of a different kind. For the recurrence itself, solve the linear equations for every length in turn and keep the first length that has a solution. That is slow and plainly independent of the repair logic. For the jump, step through the sequence one term at a time. For graph walks, power the adjacency matrix. Random small cases of all three cover the empty rule, rules longer than half the data, and indices below the number of known terms.

When two programs disagree, shorten the sequence until the disagreement is readable, then print the gap, length and polynomial after every term and compare with the hand rules above.

### Worked recognition examples

**A corridor three tiles wide.** The statement asks for the number of ways to tile it with length up to 10^18. The width is tiny and the length huge, so the column pattern is the state. There are at most eight patterns. Twenty terms from a column-by-column program are plenty.

**Strings that avoid a word.** Count strings of length k over a small alphabet that never contain a given word of length m. The state is how much of the word currently matches, so there are m states. Build the terms with the matching automaton and jump.

**A dice game on a short cycle.** The probability of standing on a given square after k rolls follows a recurrence no longer than the number of squares. Work with modular fractions, and the same code applies.

**A sum over powers of k.** The values of k squared times two to the k satisfy a recurrence of length three, because each factor of the root two can be matched with one degree of the polynomial. The method finds it from six terms, and a few more confirm it.

### What can go wrong with the input

A sequence may begin with a few terms that do not follow the later pattern, for example when a board of length zero or one is a special case. The method still returns a correct rule for the whole list, only longer than you expected. That is harmless while you supply enough terms. It becomes a problem if you computed the number of terms from the state count alone, so add a margin of ten or twenty.

A sequence may also be zero at every odd position. The rule then skips in steps of two, which the method handles without help. Halving the index by hand saves time but invites an off-by-one mistake, so do it only when the length is too large.

Finally, the terms must be the true values modulo the prime. A count that overflowed before reduction breaks the pattern and the reported length jumps to about half the number of terms. When you see that, suspect the generator before you suspect the finder.

### Before practice

Make sure you can answer these without looking. What is the gap? When does the saved polynomial change? Why are about 2L terms needed? Which weight multiplies the newest term? If any answer is shaky, reread the repair and the length bound in the lesson.

Type the finding routine and the jump from memory once. Together they are under sixty lines, and contests reward having them ready. Keep them as one snippet with the modulus at the top. Then write a small driver that prints the length for a sequence you understand, such as powers or squares, and confirm it matches what you expect.

The tasks below build in order. The first asks only for the rule's length and weights. The second jumps far along a sequence. The third makes you produce the terms yourself from a graph, which is how the method is used in practice.

### Practice assignment

The folder holds three original tasks with a starter file each and a local checker. All values are modulo 1000000007.

```text
node check.mjs 01
```

#### 1. The forecaster's formula

Given a sequence, print the length of its shortest linear recurrence. If twice the length is at most the number of terms, also print the weights, newest term first. Input: `n`, then n terms.

```input
6
1 1 2 3 5 8

```

```output
2 1 1
```

#### 2. The distant reading

The terms given are enough to fix their recurrence. Print term number k, counting from 0. Input: `n k`, then n terms.

```input
4 10
1 1 2 3

```

```output
89
```

#### 3. The long stroll

Count walks with exactly k one-way roads from vertex 0 to vertex n−1. Input: `n m k`, then m roads `a b`.

```input
3 4 8
0 1
1 2
2 0
0 0

```

```output
6
```

### Where to return if you get stuck

- Task 01: the repair step in [[RARE-08.01]].
- Task 02: reducing powers of x in [[RARE-08.01]].
- Task 03: example E1 in [[RARE-08.01]].
