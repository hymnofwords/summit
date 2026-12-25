# Topological Sort
icon: flow
tier: 2
order: 13
needs: bfs-ii, dfs-ii
line: Put tasks in an order in which everything needed comes first.
---
A topological order lists the nodes of a directed graph so that every edge points forwards: nobody comes before something they need. It exists exactly when the graph has no cycle.

Kahn's algorithm builds one. For each node count how many edges point at it. Nodes with the count 0 are ready and go into a queue. Take one out, write it down and lower the count of everyone it points to. Whoever reaches 0 becomes ready too. So a node gets its turn only when the last thing it needs is done.

| Kind | Who is ready | Good for |
| --- | --- | --- |
| Kahn with a queue | first come, first served | any order, finding cycles |
| Kahn with a heap | the smallest ready node first | smallest order |
| Depth-first, written backwards | the call stack | the same order, cycle found by a mark |

You find cycles for free. If fewer than `n` nodes came out of the queue, the others are waiting for each other in a circle, or for somebody in one.

The order is also the natural one for dynamic programming on such a graph. When a node comes out, all nodes before it are finished. So you can count paths or find the longest chain with one step per edge.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Search again for a ready node each time | $O(nm)$ | $O(n)$ |
| Kahn with a queue | $O(n + m)$ | $O(n + m)$ |
| Kahn with a heap | $O((n + m) \log n)$ | $O(n + m)$ |

Use it when some things must happen before others: courses, building steps, tasks. Typical questions are whether everything can be finished, in which order, in how many ways and how long it takes.

You start by counting incoming edges. Then come the test for cycles and the smallest order, counting paths and the longest chain. In the last problem you must first find the edges yourself.

=== unique-source-reaching-all-nodes | bronze
A directed graph has `n` nodes with the numbers 0 to `n - 1`. An edge `[u, v]` leads from `u` to `v`, and edges may appear more than once. Look for a node with no incoming edge from which all other nodes can be reached. Return its number if there is exactly one such node, and -1 otherwise.
@sig int soleSource(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[0,1],[0,2],[2,3]] => 0
@ex n = 3, edges = [[0,2],[1,2]] => -1 :: Neither 0 nor 1 reaches the other.
@ex n = 4, edges = [[0,1],[2,3],[3,2]] => -1 :: Only 0 has no incoming edge, but it never gets to 2 and 3.
@lim
- `n` is between 1 and 100,000, with up to 100,000 edges
@lesson
## Idea

Count for each node how many edges point at it. If two nodes have 0, neither can reach the other, and the answer is -1. If none has 0, it is -1 too. If exactly one has 0, it is the only **candidate**. Then check with a search whether it really reaches all.

```cpp
int soleSource(int n, vector<vector<int>>& edges) {
    vector<vector<int>> next(n);
    vector<int> incoming(n, 0);
    for (auto& e : edges) { next[e[0]].push_back(e[1]); incoming[e[1]]++; }
    if (count(incoming.begin(), incoming.end(), 0) != 1) return -1;
    int source = find(incoming.begin(), incoming.end(), 0) - incoming.begin();
    vector<char> seen(n, 0);
    vector<int> order{source};
    seen[source] = 1;
    for (size_t i = 0; i < order.size(); i++)
        for (int v : next[order[i]])
            if (!seen[v]) { seen[v] = 1; order.push_back(v); }
    return (int)order.size() == n ? source : -1;
}
```

Time $O(n + m)$.

## Why the search is needed

In the third example 0 is the only node without an incoming edge. But 2 and 3 point at each other and are cut off from the rest. A cycle hides from the count, because each of its nodes has an incoming edge.

If the graph had no cycles, the search would not be needed. Go backwards from any node, always along an incoming edge. Without cycles this must end, and it can end only at the one node with 0.

## Good to know

Edges that appear twice are harmless here. You only ask whether a count is 0.

## Try next

Remove the source together with its edges. Which nodes have 0 incoming edges now? This is the first step of [[can-complete-all-tasks]].

=== can-complete-all-tasks | silver | core
There are `n` tasks with the numbers 0 to `n - 1`. An entry `[a, b]` in `requirements` means: `b` must be finished before `a` can begin. Return `true` if all tasks can be finished.
@sig bool allDoable(int n, vector<vector<int>>& requirements)
@ex n = 3, requirements = [[1,0],[2,1]] => true
@ex n = 3, requirements = [[0,1],[1,2],[2,0]] => false :: Each one waits for another.
@ex n = 2, requirements = [] => true
@lim
- `n` is between 1 and 2,000, with up to 5,000 different entries
@lesson
## Idea

A task without open requirements can be done right now. Do it and cross it off everywhere. Some other tasks now have no open requirement left either. Repeat this until no task is ready. If all have been done by then, the answer is yes.

```cpp
bool allDoable(int n, vector<vector<int>>& requirements) {
    vector<vector<int>> unlocks(n);
    vector<int> open(n, 0);
    for (auto& r : requirements) { unlocks[r[1]].push_back(r[0]); open[r[0]]++; }
    vector<int> ready;
    for (int i = 0; i < n; i++) if (!open[i]) ready.push_back(i);
    int done = 0;
    while (!ready.empty()) {
        int task = ready.back(); ready.pop_back();
        done++;
        for (int other : unlocks[task])
            if (--open[other] == 0) ready.push_back(other);
    }
    return done == n;
}
```

Each task and each entry is handled once: $O(n + m)$.

## Why the rest is a cycle

Suppose some tasks are left, but none is ready. Then each of them waits for another one that is left too. Follow this from task to task. There are only finitely many, so sooner or later you come back to one you have seen. That is a circle, and nobody in it can begin.

## Compared with breadth-first search

The loop looks the same. The difference is the door: there a node may enter when it is reached for the **first** time, here only when the **last** requirement is met.

You can also find cycles with three states, as in [[nodes-that-cannot-reach-a-cycle]]. Both are fine.

## Mistakes to avoid

Watch the direction. `[a, b]` means that `b` comes first, so the edge leads from `b` to `a`.

## Try next

Often several tasks are ready at once. Which one do you take if the order has to be as small as possible?

=== smallest-task-order | silver
There are `n` tasks with the numbers 0 to `n - 1`. An entry `[a, b]` means: `b` must be finished before `a` can begin. Return an order for all tasks. If there are several, always do the ready task with the smallest number next. If it is impossible to finish everything, return an empty list. A task may even require itself, and then it is impossible.
@sig vector<int> leastOrder(int n, vector<vector<int>>& requirements)
@ex n = 4, requirements = [[0,3],[2,1]] => [1,2,3,0]
@ex n = 1, requirements = [[0,0]] => []
@lim
- `n` is between 1 and 2,000, with up to 5,000 different entries
@lesson
## Idea

This is the loop from [[can-complete-all-tasks]]. Only the place where ready tasks wait is different: a heap with the smallest number on top.

```cpp
vector<int> leastOrder(int n, vector<vector<int>>& requirements) {
    vector<vector<int>> unlocks(n);
    vector<int> open(n, 0), order;
    for (auto& r : requirements) { unlocks[r[1]].push_back(r[0]); open[r[0]]++; }
    priority_queue<int, vector<int>, greater<int>> ready;
    for (int i = 0; i < n; i++) if (!open[i]) ready.push(i);
    while (!ready.empty()) {
        int task = ready.top(); ready.pop();
        order.push_back(task);
        for (int other : unlocks[task])
            if (--open[other] == 0) ready.push(other);
    }
    if ((int)order.size() < n) order.clear();
    return order;
}
```

Time $O((n + m) \log n)$.

## Why the smallest ready one is right

Compare our order with any other valid one at the first place where they differ. Up to there the same tasks are done, so the same tasks are ready. We took the smallest of them, so the other order has a larger number at this place. In dictionary order the first difference decides.

## What does not work

- Sorting the finished order afterwards destroys the requirements.
- With a plain queue you get a valid order, but not the smallest. A small task that becomes ready late would wait at the end of the queue.

## Try next

Now the task with number 0 should come as **early as possible**, then task 1, and so on. That is a different question. Think about building the order from the back.

=== count-dag-paths | silver
A directed graph without cycles has `n` nodes with the numbers 1 to `n`. An edge `[a, b]` leads from `a` to `b`. Several edges between the same two nodes count as different ways. Return how many different paths lead from node 1 to node `n`, as the remainder after dividing by 1,000,000,007.
@sig int waysThrough(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[1,2],[1,2],[2,4],[1,3],[3,4]] => 3 :: Two ways over 2 and one over 3.
@ex n = 1, edges = [] => 1 :: You are already there.
@ex n = 3, edges = [[2,3]] => 0
@lim
- `n` is between 1 and 100,000, with up to 200,000 edges
@lesson
## Idea

Let `ways[v]` be the number of paths from 1 to `v`. The last step of each such path comes from a node before `v`. So `ways[v]` is the sum of the values of all these nodes. For this to work, they must be finished before `v`, and that is exactly what a topological order guarantees.

```cpp
int waysThrough(int n, vector<vector<int>>& edges) {
    const int MOD = 1'000'000'007;
    vector<vector<int>> next(n + 1);
    vector<int> open(n + 1, 0), ways(n + 1, 0), ready;
    for (auto& e : edges) { next[e[0]].push_back(e[1]); open[e[1]]++; }
    for (int v = 1; v <= n; v++) if (!open[v]) ready.push_back(v);
    ways[1] = 1;
    while (!ready.empty()) {
        int u = ready.back(); ready.pop_back();
        for (int v : next[u]) {
            ways[v] = (ways[v] + ways[u]) % MOD;
            if (--open[v] == 0) ready.push_back(v);
        }
    }
    return ways[n];
}
```

One step per edge: $O(n + m)$.

## Mistakes to avoid

- Start with **all** nodes that have no incoming edge, not only with node 1. The others have 0 paths, but they must still be taken off. Otherwise the nodes behind them never become ready.
- `ways[1]` is 1: the path without any step. This also gives the right answer for `n = 1`.
- Do not remove double edges. Here they count.

## Why there must be no cycle

With a cycle on the way you could go round as often as you like, and the number of paths would be infinite. Without cycles every number is finite, and there is an order in which to compute them.

## Try next

Replace the sum by a maximum plus 1. What does the table say now?

=== critical-path-duration | gold
There are `n` tasks with the numbers 1 to `n`. An entry `[before, after]` in `dependencies` means: `before` must be finished before `after` can begin. `duration[i]` is the time that task `i + 1` takes. Any number of tasks can run at the same time. Return the shortest time in which everything can be finished. There are no cycles.
@sig int projectTime(int n, vector<vector<int>>& dependencies, vector<int>& duration)
@ex n = 4, dependencies = [[1,2],[1,3],[2,4],[3,4]], duration = [2,6,3,1] => 9 :: The chain 1, 2, 4 takes 2 + 6 + 1.
@ex n = 2, dependencies = [], duration = [4,7] => 7 :: Both run at the same time.
@lim
- `n` is between 1 and 50,000, with up to 50,000 entries
- Durations are between 1 and 10,000
@lesson
## Idea

Start every task as early as possible, that is, as soon as the last thing it needs is finished. Then its end is that moment plus its own duration. Go through the tasks in topological order, and pass the end of each one on to those that wait for it. The latest end of all is the answer.

```cpp
int projectTime(int n, vector<vector<int>>& dependencies, vector<int>& duration) {
    vector<vector<int>> next(n);
    vector<int> open(n, 0), start(n, 0), ready;
    for (auto& d : dependencies) { next[d[0] - 1].push_back(d[1] - 1); open[d[1] - 1]++; }
    for (int i = 0; i < n; i++) if (!open[i]) ready.push_back(i);
    int finished = 0;
    while (!ready.empty()) {
        int u = ready.back(); ready.pop_back();
        int end = start[u] + duration[u];
        finished = max(finished, end);
        for (int v : next[u]) {
            start[v] = max(start[v], end);
            if (--open[v] == 0) ready.push_back(v);
        }
    }
    return finished;
}
```

Time $O(n + m)$.

## Why a maximum and not a sum

Tasks that do not depend on each other run side by side. So only the **longest chain** counts, the so-called critical path. If you want to finish earlier, you have to shorten a task on this chain. Speeding up any other task does not help.

## Compared with the last problem

[[count-dag-paths]] added up what came in, here you take the largest. The frame is the same, only the way of combining changes. Finding the longest path is very hard in general graphs. Without cycles it is as easy as this.

## Mistakes to avoid

Tasks are numbered from 1, the list `duration` from 0.

## Try next

For each task, find out how long you may delay it without delaying the whole project.

=== alphabet-order-from-sorted-words | gold
In a foreign language, the letters `a` to `z` are used, but the order of the alphabet is unknown. You get a list of words that is supposed to be sorted by this alphabet. As usual, a word comes before a longer word that begins with it. Return all letters that appear in the words in an order that fits this sorting. If several fit, return the one that comes first in our normal alphabet. If none fits, return an empty string.
@sig string hiddenAlphabet(vector<string>& words)
@ex words = ["ba","bc","ac"] => "bac" :: a comes before c, and b before a.
@ex words = ["zx","zy"] => "xyz" :: Nothing is known about z.
@ex words = ["ab","a"] => "" :: The shorter word would have to come first.
@lim
- 1 to 100 words of 1 to 100 lowercase letters
@lesson
## Idea

First collect what the list tells you. Compare each word with the next one. At the first place where they differ, the letter of the upper word comes before the letter of the lower one. That is an edge. Then find the smallest topological order, as in [[smallest-task-order]].

```cpp
string hiddenAlphabet(vector<string>& words) {
    vector<vector<char>> before(26, vector<char>(26, 0));
    vector<int> open(26, -1);                      // -1: letter does not appear
    for (string& w : words) for (char c : w) open[c - 'a'] = 0;
    for (size_t i = 0; i + 1 < words.size(); i++) {
        string &a = words[i], &b = words[i + 1];
        size_t p = 0;
        while (p < a.size() && p < b.size() && a[p] == b[p]) p++;
        if (p < a.size() && p == b.size()) return "";
        if (p == a.size()) continue;
        int u = a[p] - 'a', v = b[p] - 'a';
        if (!before[u][v]) { before[u][v] = 1; open[v]++; }
    }
    int letters = count_if(open.begin(), open.end(), [](int x) { return x >= 0; });
    string order;
    while ((int)order.size() < letters) {
        int u = find(open.begin(), open.end(), 0) - open.begin();
        if (u == 26) return "";                    // nobody is ready: a circle
        order += char('a' + u);
        open[u] = -1;
        for (int v = 0; v < 26; v++) if (before[u][v]) open[v]--;
    }
    return order;
}
```

Reading costs one step per letter. The rest is a small constant, since there are only 26 letters. That is why a simple search replaces the heap here.

## What a pair of words tells you

Only the **first** difference. In `bc` before `ac`, the first letters decide. The letters after them were never compared, so nothing follows from them. It is also enough to look at neighbours: everything else follows from them.

## Three things that are easy to forget

- **A word followed by its own beginning**, like `ab` before `a`. No alphabet allows this. There is no edge that shows the problem, so test it separately.
- **The same edge twice.** If you count it twice but remove it once, the letter never becomes ready. That is what `before` is for.
- **Letters without any edge.** They belong in the answer too.

## Looking back at this topic

| Problem | What waits | What is passed on |
| --- | --- | --- |
| [[unique-source-reaching-all-nodes]] | nothing, just counting | nothing |
| [[can-complete-all-tasks]] | any ready task | nothing |
| [[smallest-task-order]] | smallest first | nothing |
| [[count-dag-paths]] | any | a sum |
| [[critical-path-duration]] | any | a maximum |
| this one | smallest first | edges found by yourself |

## Try next

How do you find out whether there is exactly **one** alphabet that fits?
