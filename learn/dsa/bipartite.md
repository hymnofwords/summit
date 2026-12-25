# Bipartite Graphs
icon: bipartite
tier: 3
order: 9
needs: bfs-ii, dfs-ii
line: Split a graph into two sides so that every edge crosses from one to the other.
---
A graph is bipartite if you can color its nodes with two colors so that every edge joins two **different** colors. In other words, the nodes fall into two sides, and no edge stays within one side. Workers and tasks are an example, or the black and white squares of a chessboard when a knight jumps.

You do not have to try colors out. Give any node the color 0. Then all its neighbours must have 1, their neighbours 0 again, and so on. Everything follows from the first choice. If at some point a node would need both colors, there is no solution.

When does that happen? Exactly when the graph contains a **circle with an odd number of edges**. Going around such a circle, the color changes an odd number of times, so you come back with the wrong one.

| Kind | What an edge says | What you find out |
| --- | --- | --- |
| Test | the two ends are different | is it possible? |
| Conflicts in disguise | these two must not be together | can everything be split into two groups? |
| Equal or different | the ends are equal, or they are different | how many colorings are there? |

A graph can have several parts without a connection between them. Start a new search in each part. For each part the first color is free, so every part doubles the number of colorings.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all colorings | $O(2^n \cdot m)$ | $O(n)$ |
| Color by breadth-first or depth-first search | $O(n + m)$ | $O(n)$ |
| Union-find that also stores "equal or different" | $O((n + m)\,\alpha(n))$ | $O(n)$ |

Think of it when something has to be divided into **two** groups and there are pairs that must not be together. With three groups or more the problem becomes very hard, and this method no longer works.

First you test a given graph. Then you recognize the same question in a text about groups. In the last problem edges can also mean "equal", and you count all solutions.

=== two-colorable-graph | silver | core
An undirected graph has `n` nodes with the numbers 0 to `n - 1`. `graph[u]` lists the neighbours of `u`. The graph may consist of several parts. Return `true` if you can give every node one of two colors so that no edge joins two nodes of the same color.
@sig bool twoColors(vector<vector<int>>& graph)
@ex graph = [[1,3],[0,2],[1,3],[0,2]] => true :: A circle with four nodes.
@ex graph = [[1,2],[0,2],[0,1]] => false :: A triangle.
@ex graph = [[]] => true
@lim
- 1 to 100 nodes, without loops and double edges
@lesson
## Idea

Color the first node of each part with 0 and give every neighbour the opposite color. If a neighbour already has a color, check it. The same color on both ends means no.

```cpp
bool twoColors(vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> color(n, -1);
    for (int s = 0; s < n; s++) {
        if (color[s] >= 0) continue;
        color[s] = 0;
        vector<int> stack{s};
        while (!stack.empty()) {
            int u = stack.back(); stack.pop_back();
            for (int v : graph[u]) {
                if (color[v] < 0) { color[v] = 1 - color[u]; stack.push_back(v); }
                else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}
```

Each edge is looked at twice: $O(n + m)$.

## Could another first color help?

No. If you begin with 1 instead of 0, all colors in this part are swapped, and an edge with two equal ends stays an edge with two equal ends. So there is nothing to try out. One contradiction is enough for a final no.

## Why it is always an odd circle

Both ends of the bad edge were reached from the same start, with the same color. So the two ways to them are both even or both odd. Together with the bad edge they form a closed walk with an odd number of edges, and it contains an odd circle.

## Mistakes to avoid

Do not search only from node 0. The other parts would never be tested.

## Try next

Return the two groups. If the answer is no, return an odd circle as proof.

=== possible-two-group-split | silver
There are `n` people with the numbers 1 to `n`. Each pair `[a, b]` in `conflicts` says that `a` and `b` do not get on and must not be in the same group. Return `true` if everybody can be divided into two groups. The groups may have different sizes, and one may be empty.
@sig bool splitInTwo(int n, vector<vector<int>>& conflicts)
@ex n = 4, conflicts = [[1,2],[2,3],[3,4]] => true :: 1 and 3 against 2 and 4.
@ex n = 5, conflicts = [[1,2],[2,3],[3,4],[4,5],[1,5]] => false :: A circle of five.
@lim
- `n` is between 1 and 2,000, with up to 10,000 different conflicts
@lesson
## Idea

The word "graph" does not appear, but it is one. People are nodes, conflicts are edges, and the two groups are the two colors. So this is [[two-colorable-graph]]. You only have to build the lists of neighbours first.

```cpp
bool splitInTwo(int n, vector<vector<int>>& conflicts) {
    vector<vector<int>> enemies(n + 1);
    for (auto& c : conflicts) { enemies[c[0]].push_back(c[1]); enemies[c[1]].push_back(c[0]); }
    vector<int> group(n + 1, -1);
    for (int s = 1; s <= n; s++) {
        if (group[s] >= 0) continue;
        group[s] = 0;
        vector<int> stack{s};
        while (!stack.empty()) {
            int u = stack.back(); stack.pop_back();
            for (int v : enemies[u]) {
                if (group[v] < 0) { group[v] = 1 - group[u]; stack.push_back(v); }
                else if (group[v] == group[u]) return false;
            }
        }
    }
    return true;
}
```

Time $O(n + m)$.

## Turning a story into a graph

Ask two questions:

1. What are the **things** to be decided? They become nodes.
2. What does a **rule** connect? It becomes an edge.

Here an edge means "must be apart", not "belong together". If you mix that up, you are solving a different problem.

A conflict works in both directions, so enter it on both sides.

## Good to know

People without conflicts are nodes without edges. They fit in anywhere. The outer loop visits them too, and that does no harm.

## Try next

The two groups should be as equal in size as possible. Each part may be turned round. Which topic from the DP section helps you choose?

=== count-two-color-assignments | gold
There are `n` nodes with the numbers 1 to `n`, and each gets one of two colors. An entry `[t, a, b]` is a rule: if `t` is 0, `a` and `b` must have the **same** color. If `t` is 1, they must have **different** ones. Count the colorings that obey all rules. Return the number written in binary as a string, or `"0"` if there is none.
@sig string coloringsInBinary(int n, vector<vector<int>>& constraints)
@ex n = 4, constraints = [[1,1,2],[0,3,4]] => "100" :: Two parts with two colorings each make 4.
@ex n = 2, constraints = [[0,1,2],[1,1,2]] => "0" :: Same and different at once.
@ex n = 3, constraints = [[1,1,2]] => "100" :: Node 3 is free and is a part of its own.
@lim
- `n` is between 2 and 100,000, with 1 to 100,000 rules
@lesson
## Idea

Both kinds of rules determine the color of the neighbour completely. "Same" means `color[v] = color[u]`, "different" means the opposite. With XOR both fit into one line: `color[v] = color[u] ^ t`.

So color every part as before. If a contradiction appears, the answer is `"0"`. If not, the first color of each part is free, and nothing else is. With `p` parts there are $2^p$ colorings. In binary this is a 1 followed by `p` zeros.

```cpp
string coloringsInBinary(int n, vector<vector<int>>& constraints) {
    vector<vector<pair<int, int>>> rules(n + 1);
    for (auto& c : constraints) { rules[c[1]].push_back({c[2], c[0]}); rules[c[2]].push_back({c[1], c[0]}); }
    vector<int> color(n + 1, -1);
    int parts = 0;
    for (int s = 1; s <= n; s++) {
        if (color[s] >= 0) continue;
        parts++;
        color[s] = 0;
        vector<int> stack{s};
        while (!stack.empty()) {
            int u = stack.back(); stack.pop_back();
            for (auto [v, t] : rules[u]) {
                int want = color[u] ^ t;
                if (color[v] < 0) { color[v] = want; stack.push_back(v); }
                else if (color[v] != want) return "0";
            }
        }
    }
    return "1" + string(parts, '0');
}
```

Time $O(n + m)$.

## Why the answer is asked for in binary

$2^{100000}$ has about 30,000 decimal digits and fits into no number type. In binary you only have to write zeros. A strange output format is often a hint at what the answer looks like.

## Seen as equations

Each rule is an equation: the XOR of two unknown bits is `t`. A part with `k` nodes has `k` unknowns. All of them follow from one, so one stays free. That is why every part gives exactly a factor of 2.

## Mistakes to avoid

- Nodes without any rule are parts too, and each doubles the number.
- A rule "different" from a node to itself can never be obeyed. The code notices this by itself.

## Looking back at this topic

| Problem | An edge means | Answer |
| --- | --- | --- |
| [[two-colorable-graph]] | different | yes or no |
| [[possible-two-group-split]] | different, hidden in a story | yes or no |
| this one | same or different | how many |

## Try next

A third kind of rule says "node `a` has color 0". When does a part lose its factor of 2?
