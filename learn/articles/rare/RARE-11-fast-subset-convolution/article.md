## The 60-second version

**Subset convolution combines two tables over subsets, using only disjoint splits.**

The answer at `S` is the sum of `f[T] * g[S without T]` over all `T` inside `S`. A direct loop over submasks costs `O(3^n)`. Ranking by set size, applying the zeta transform, multiplying layers whose sizes add up, and inverting with the Möbius transform costs `O(2^n n^2)`. Read the full lesson in [[RARE-11.01]].

## Use this when

**A table is given for every subset** and `n` is about 17 to 21.

**Two or more parts must be disjoint** and together make up the set, as in partitions, colourings and merges of subtrees.

**The values can be added and subtracted,** for example counts modulo a prime.

**Not this article:**
- Parts may overlap: the covering product is enough, one transform per table.
- `n` is at most about 15: the submask loop is shorter and fast enough.
- Values are minima with large costs: keep the `O(3^n)` loop.
- Convolution over integer indices: [[ALG-04]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write down the recurrence over subsets.** Which table is being combined with which?
2. **Must the parts be disjoint?** If not, use a single OR or AND transform.
3. **Is one side special,** such as sets of size one or two? Loop over it directly.
4. **Is one element forced to be somewhere?** Fix its block to count unordered partitions once.
5. **Is the number of parts fixed?** Convolve repeatedly in transformed form.
6. **Is every number of parts allowed?** Take the exponential, adding elements one at a time.
7. **Does the operation need subtraction you do not have?** Change the representation or keep the slow loop.

## Cheat card

| You see | Think |
|---|---|
| split into two disjoint teams | subset convolution |
| split into any number of valid groups | exponential of a set function |
| fewest independent groups | repeated convolution or inclusion-exclusion |
| union of choices equals S | covering product |
| n at most 14 | submask loop |
| n about 20 and counts modulo p | ranked transform |

**Costs.** Zeta or Möbius: `n * 2^(n-1)` steps. Subset convolution: about `n^2 * 2^(n-1)` multiply-adds. Memory: two families of `n + 1` tables.

**Order of operations.** Rank, zeta, multiply and add, Möbius, keep the matching size.

**The three most common bugs.** Missing the top layer. Copying every mask after inversion. A negative residue after subtraction.

### Book shelf

The mapped required reading is ARN, pages 504 to 508, available from the book panel.

### Choosing a reliable check

The submask loop is the reference. It is five lines: start with the whole set, step to the next submask by subtracting one and masking with the set, and stop after the empty set. Compare the two on random tables for every small size, including size zero. Test zeta followed by Möbius on its own first, because a mistake there is the easiest to make and the hardest to see inside a convolution. Use values close to the modulus in some runs to catch overflow and negative remainders.

### Before practice

Be able to answer these without looking. Why does the product of two zeta transforms count pairs by their union? Why does a size filter remove exactly the overlapping pairs? How many tables of size `2^n` does the method keep? When is the plain loop the better choice? If any answer is unclear, work through the two-element example on paper again: four sets, three layers, and the two overlapping pairs that are thrown away.

Also write the zeta transform from memory once. It is a double loop, over bits outside and masks inside, and it returns in many other problems under the name of sum over subsets.

### How the pieces connect

The covering product is the engine, and ranking is the filter added on top of it. The clique problem shows the next step: once two tables can be convolved, a structure made of many disjoint pieces can be built one element at a time, each step being one convolution of a smaller size. Colouring, packing and partitioning problems all have this shape, and they differ only in the table that says which single piece is allowed.

When a problem asks for the best rather than the number of ways, stop and check whether subtraction can be avoided. Counting feasibility, meaning whether the number is non-zero, keeps the method usable, at the small risk that a true count is divisible by the modulus.

### Worked readings of problem statements

**Teams with two roles.** A statement gives a skill score count for each group of players as attackers and another as defenders, and asks, for every squad, how many ways to divide it into both roles. Nobody holds two roles, so the parts are disjoint and this is subset convolution exactly as taught.

**Buying bundles.** Each shop offers some bundles of items, and the question counts pairs of purchases that together give you a wanted collection, where buying an item twice is harmless. Overlap is allowed, so the covering product answers it with far less work.

**Delivering parcels in trips.** Each set of parcels is either loadable into one truck or not, and every parcel must go on exactly one trip. Counting the ways is an exponential of the loadable table. Asking for the fewest trips is often easier with a dynamic program that fixes the trip holding the lowest remaining parcel, which is the same idea without any transform when the limit is small.

**Covering a graph with stars or paths.** First build the table of which vertex sets form one valid piece, using a smaller subset dynamic program, then combine pieces with convolution. The two stages are independent, and testing them separately finds errors quickly.

### Estimating the running time

Count multiply-adds, not the notation. At twenty elements the layer step performs about two hundred and thirty products for each of a million masks, which is roughly a quarter of a billion. The transforms add a little under half a billion additions. With one time limit of a few seconds this fits, provided the data for one mask is close together in memory. Repeating a full convolution twenty times does not fit, which is why the repeated form keeps its operands transformed and reads only one entry at the end.

### What to remember a month later

The whole method fits in one sentence: split by size, transform, multiply where the sizes add up, transform back and keep the matching size. If you remember why the sizes must add up, you can rebuild the code from nothing. The transform itself is worth keeping in your library with a test beside it, because it is used far more often than the full convolution, both on its own for sums over subsets and as the core of the covering and intersection products.

It also helps to remember the warning signs. A limit near twenty, a value for every subset and the word disjoint point here. A limit near fifteen points to the plain loop, and a request for a minimum cost points away from any transform at all.

### Practice assignment

Three tasks. Each folder file states the problem; run `node check.mjs 01` to test your solution.

#### Task 01 — The two work crews

Print the subset convolution of two tables.

```input
2
1 2 3 4
5 6 7 8

```

```output
5 16 22 60
```

#### Task 02 — The study groups

Count the splits of a graph into cliques.

```input
3 2
0 1
1 2

```

```output
3
```

#### Task 03 — The two machines

Print the covering product of two tables.

```input
1
1 2
3 4

```

```output
3 18
```

### Where to return if you get stuck

- Task 01: the five steps in [[RARE-11.01]].
- Task 02: example E1 in [[RARE-11.01]].
- Task 03: example E2 in [[RARE-11.01]].
