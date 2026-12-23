---
id: GR-09.03
title: "De Bruijn sequences"
level: L5
hard: false
prereqs: [GR-09.02]
cues: ["De Bruijn sequences"]
---

> [!story]
> A lock accepts a sequence of n digits taken from a fixed alphabet of k symbols. A tester wants to check every possible n-digit code using one long string, sliding a window of length n along it. Listing each code separately would repeat many symbols. A De Bruijn sequence contains each possible code exactly once in its cyclic windows, achieving the shortest possible length.

### The picture

> [!picture]
> Imagine tiles that represent words of length n. Every tile has a prefix tab of length n-1 and a suffix tab of length n-1. Tiles can be joined when the suffix of one agrees with the prefix of the next. Using every tile once creates a sequence of windows covering every possible word.
>
> | In the situation | In the method |
> |---|---|
> | Tile | One word of length n |
> | Prefix and suffix tabs | Vertices representing words of length n-1 |
> | Tile connection | Directed edge from prefix to suffix |
> | Use every tile once | Euler circuit in the overlap graph |

![Each length-n word becomes an edge between its length-(n-1) prefix and suffix.](img/03.svg)

### The idea in plain words

Suppose the alphabet contains k different symbols. There are k^n possible strings of length n. A circular string of length L gives L cyclic starting positions, so it has at most L distinct windows of length n. To contain all k^n words, its length must be at least k^n.

A De Bruijn cycle has exactly that length and contains each possible word exactly once. A linear string achieving the same window coverage has length k^n+n-1, obtained by appending the first n-1 symbols of the cycle. In a linear string of length L, there are L-n+1 windows of length n, which explains this minimum length.

We can construct such a string by representing each length-(n-1) word as a vertex. For every possible appended symbol, draw an edge to the resulting suffix of length n-1. Each edge now corresponds to exactly one length-n word.

An Euler circuit uses every edge once. Starting with the initial vertex's word and then writing the appended symbol from each traversed edge gives the required linear sequence.

### A tiny example by hand

Use alphabet {0,1} and word length n=2. The graph vertices are the one-symbol words 0 and 1. Every two-symbol word specifies one edge.

| Word | Prefix vertex | Suffix vertex | Appended symbol |
|---|---|---|---|
| 00 | 0 | 0 | 0 |
| 01 | 0 | 1 | 1 |
| 10 | 1 | 0 | 0 |
| 11 | 1 | 1 | 1 |

Each vertex has two outgoing and two incoming edges. The graph is strongly connected because 0 can reach 1 and 1 can reach 0.

One Euler circuit goes 0->0->1->1->0. Its edge words are 00,01,11,10, so its appended symbols are 0,1,1,0. Start with the initial vertex's symbol 0 and append them. The linear string is 00110.

Its windows of length two are 00,01,11,10. Each occurs exactly once. The length is 2^2+2-1=5.

The corresponding circular string can be obtained by taking the appended symbols alone, 0110. Its wrap-around window contributes the missing transition from final 0 to initial 0. Equivalently, remove the final n-1 symbols from the linear representation, giving 0011, which is a rotation of the same cycle.

> [!pause] When n=1, what are the graph vertices?

There is one vertex representing the empty string. There are k distinct self-loops, one for each alphabet symbol. The output is a permutation of the k symbols.

### The precise version

Assume 1<=k<=10, with alphabet characters '0' through '0'+k-1, and n>=1. Let V=k^(n-1) be the number of vertices and E=k^n the number of directed edges. The implementation assumes E fits its explicitly stated memory and integer limits.

Represent each word of length n-1 as a base-k integer from zero through V-1. Keep leading zero symbols when interpreting the word, even though the integer representation does not store them.

For each vertex u and symbol b in [0,k), create one directed edge from u to (u*k+b) mod V. The destination removes the leading base-k digit and appends b. The full word associated with the edge is the n-1 digits of u followed by b.

Assign edge IDs in nested-loop order over u and b. Then edge ID equals u*k+b and the appended digit equals ID mod k.

Build an Euler circuit using the algorithm from [[GR-09.02]]. The code's valid balanced start is vertex zero, whose word consists of n-1 zeros. Construct the linear result as n-1 zero characters followed by the symbol associated with each edge ID in traversal order.

### Why an Euler circuit exists

Each length-(n-1) word has exactly k outgoing edges, one for each possible appended symbol. It also has exactly k incoming edges: prepend each possible alphabet symbol to all but the final symbol of the destination word, then append that final symbol to arrive at the desired vertex.

For n=1 there is just the empty-word vertex with k loops; it also has indegree and outdegree k.

For n>1, from any initial word, we can reach any desired target word by appending the target's n-1 symbols in order. After those shifts, all previous symbols have been replaced. This gives a directed route between any pair of vertices. The graph is strongly connected.

Thus the complete graph of overlaps has equal indegree and outdegree at every vertex and connected edge support. The Euler circuit theorem guarantees a circuit using every edge exactly once.

### Why the windows contain every word exactly once

Every edge corresponds to one distinct word of length n: its prefix vertex followed by its appended symbol. Conversely, every length-n word uniquely determines that prefix and appended symbol, so the correspondence is a bijection.

Start the output with the initial vertex's word of length n-1. After appending the next traversed edge symbol, the last n symbols equal that edge's full word. The last n-1 symbols equal its suffix vertex, which is the next vertex of the Euler circuit.

Induction along the circuit shows that every appended symbol yields the next edge's full word as one new window. Because there are E distinct edge occurrences and every is traversed exactly once, the E windows are all distinct length-n words.

The linear output has n-1 initial symbols plus E appended symbols. Its length E+n-1 is the minimum required by counting windows. Since the Euler circuit returns to its initial vertex, its final n-1 symbols match the first n-1. The linear word therefore corresponds to a circular cycle of length E.

### What it costs

The explicit overlap graph has V=k^(n-1) vertices and E=k^n edges. Constructing it costs O(V+E) time and memory. Hierholzer also takes O(V+E). Writing the output costs O(E+n). For k>=2, V<=E and the graph work is O(k^n). For k=1, the graph has one vertex and one edge but the output still contains n symbols, so account for the output length.

The exponential quantity k^n is unavoidable for an explicitly printed De Bruijn sequence: that many distinct cyclic windows are required. This is output-sensitive work rather than a hidden exponential search.

If k^n is at most two million, the graph can still consume significant memory due to adjacency vectors, edge pairs, stacks, cursors and output arrays. Check the actual memory limit. The reference uses integer vertex and edge IDs, so it requires the vertex count, edge count and u*k+b expression to fit int. Compute these powers with guarded multiplication when receiving unrestricted input.

The graph edges can also be generated implicitly. Each vertex needs only a cursor tracking its next appended symbol. That avoids storing explicit adjacency and edge lists and can reduce memory overhead. The current implementation reuses the tested explicit Euler routine for clarity.

### C++20 code

{{code: GR-09/routes.hpp region=debruijn}}

First compute V by multiplying k exactly n-1 times. The nested loop visits every vertex and appended symbol, pushing one directed edge. The edges are ordered so ID mod k recovers the label.

Call euler_trail on the constructed directed graph. The existence proof ensures a result. Vertex zero is the initial vertex chosen for the balanced graph because edge number zero starts there. Initialise the output with n-1 zero symbols and then append the label for each returned edge ID.

When n=1, V=1. Every destination is zero, and n-1=0 so the initial prefix is empty. Distinct self-loop edge IDs still distinguish the appended symbols.

{{code: GR-09/routes.hpp region=hierholzer}}

The shared routine keeps an edge sequence alongside the vertex sequence. In a De Bruijn graph, knowing the edge ID is a convenient way to recover the appended symbol. For n=1 all edges have the same endpoint pair, but their symbols are still different.

### Example problem E1

A password generator tests every binary password of length n using one long linear submission. It wants the shortest string that contains every password exactly once as a consecutive window.

Read n and call debruijn(2,n). For n=3, the graph has four vertices representing 00,01,10,11 and eight directed edges representing all three-bit words.

One valid sequence is 0001110100. Its eight length-three windows are 000,001,011,111,110,101,010,100. Each possible binary word occurs once. The length is ten, matching 2^3+3-1.

A verifier can check the length, ensure all characters belong to the alphabet, and examine every length-n window. For small n, insert windows into a set and check that its size is k^n. For larger outputs, encode each window as a base-k integer and maintain a Boolean seen array. Use a rolling encoding so each next window is computed by dropping the oldest digit and appending the new one.

This verification compares actual coverage rather than requiring a particular output string. Many different De Bruijn sequences are valid. If a statement specifically requires the lexicographically smallest sequence, the algorithm and traversal order must be selected and justified for that stronger requirement.

### Related constructions and counting

A second viewpoint uses a graph with length-n words as vertices. A Hamiltonian cycle visiting all those vertices would also give a De Bruijn cycle through overlaps. However, Hamiltonian cycle is a much harder general problem. The length-(n-1) edge representation gives a graph whose Euler circuit is guaranteed and constructible in linear time in its output size.

The mapped CP4 passage also gives an enumeration formula for distinct cycles up to rotation: for alphabet size k and order n, the count is (k!)^(k^(n-1))/k^n. This is a classical counting result, separate from the construction proof above. For binary order three it gives two distinct cycles up to rotation. We do not need the enumeration formula to generate a valid sequence.

For lexicographically smallest cycles there is also a construction based on concatenating particular Lyndon words, which are primitive words minimal among their rotations. The Arndt source introduces the connection with necklace representatives and primitive parts. For binary order three, the corresponding Lyndon words are 0,001,011,1, concatenated in lexical order to form 00010111. This is a valid De Bruijn cycle. The present algorithm teaches the Euler construction rather than deriving the separate Lyndon-word method.



### Where the picture breaks

The overlap tiles metaphor assumes every possible length-n word appears as a tile. If some words are forbidden or required multiple times, the overlap graph has different edges and may no longer satisfy the Euler circuit conditions. Existence then needs a fresh degree and connectivity analysis.

### Mistakes and misconceptions

> [!watch] Using length-n vertices for the Euler construction
> For all words of length 3 over two letters you need 8 edges. If the vertices are the words of length 3, there are 16 edges, and the result contains all words of length **4**. Each edge is one word, so the vertices have one letter less: here 4 vertices of length 2.

> [!watch] Forgetting the initial n-1 characters
> For words of length 2 over 0 and 1, the edges give `0011`. On a circle, all four words appear. In a straight line, `10` is missing: you find only `00`, `01` and `11`. Write the first `n − 1` characters once more at the end: `00110`.

> [!watch] Mixing up degree and word length
> For words of length 3 over two symbols the vertices are the four words of length 2. From `01` you can go on with 0 or with 1: two arcs. The degree is the number of **symbols**, not `n - 1`. With a wrong degree some words are never produced.

> [!watch] Merging the loops for `n = 1`
> For words of length 1 over 0 and 1 there is one vertex, the empty word, with two loops. If you store only "there is an arc from the empty word to itself", one loop is lost, and the result is `0` instead of `01`. Give each symbol its own arc.

> [!watch] Losing leading zeros in vertex interpretation
> Vertex 1 may represent 001 for fixed word length three. Preserve the specified length.

> [!watch] Computing k^n without overflow checks
> For `k = 10` and `n = 10` there are `10^10` words. In an `int` this becomes 1410065408, and the program reserves too little memory. Even the right number would be too long to print. Multiply step by step, and stop as soon as the limit from the statement is passed.

> [!watch] Checking only the length
> `0000` has the right length for `n = 2` and two symbols, but contains only the word `00`. Your checker must collect all windows, across the end as well, and count the different ones. There must be exactly `k^n`.

### Check yourself

How many words of length n over k symbols exist?

<details class="answer">
<summary>Independent symbol choices.</summary>

`k^n`: each of the `n` places has `k` choices.

</details>

How many graph vertices are used in the Euler construction?

<details class="answer">
<summary>Each is a prefix word of length n-1.</summary>

`k^(n-1)`, one for each word that is one symbol shorter.

</details>

What is each vertex's indegree and outdegree?

<details class="answer">
<summary>One option for every alphabet symbol.</summary>

`k` each. You can append any symbol at the end, and any symbol can have stood in front.

</details>

What is the linear sequence length?

<details class="answer">
<summary>Initial prefix plus all edge labels.</summary>

`k^n + n - 1`. The last windows need the first `n - 1` symbols once more.

</details>

Why is the overlap graph strongly connected?

<details class="answer">
<summary>Append a target word symbol by symbol.</summary>

From any vertex, you can append the letters of the target one after another. After `n-1` steps, none of the old letters is left.

</details>

What is special about n=1?

<details class="answer">
<summary>Words of length zero.</summary>

There is a single vertex, the empty word, and one loop for each symbol.

</details>

### Change one thing

For k=3 and n=1, the overlap graph has one vertex and three loops labelled 0,1,2. Any Euler order gives a valid length-three sequence containing each one-symbol word, such as 012.

### Variants and extensions

The Euler construction extends to larger alphabets by replacing the digit-character mapping with a suitable alphabet array. For circular output, emit the k^n edge labels alone. For lexicographic requirements or constrained word sets, use a construction whose ordering and existence are separately proved.

{{trace: GR-09/03.trace.md}}

### Quick recap

Represent every length-n word as an edge between length-(n-1) prefix and suffix vertices. The overlap graph is balanced and connected, so an Euler circuit exists. Read its edge labels, with the initial prefix for linear output, to obtain a shortest De Bruijn sequence.
