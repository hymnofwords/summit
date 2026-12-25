# Grid DP
icon: gridpath
tier: 3
order: 4
needs: linear-dp
line: Fill in a grid cell by cell, each one from neighbours that are already done.
---
Here the state is a cell of a grid instead of a position in a list. `dp[r][c]` could be the number of ways to this cell, the cheapest way to it, or the size of the largest shape that ends here. Each cell is computed from neighbours that are already finished, usually the one above, the one to the left and the one diagonally between them.

| Kind | What a cell holds | How it is made |
| --- | --- | --- |
| Ways to a cell | number of ways | above **plus** left |
| Best way to a cell | lowest cost | own cost plus the smaller of above and left |
| Shape that ends here | size of the shape | 1 plus the smallest of the three neighbours |
| Runs in one direction | how many 1s in a row up to here | the neighbour plus 1, or 0 |

The order matters: a cell may be computed only when the cells it needs are ready. If they lie above and to the left, simply go row by row. If a way may turn in **all** directions, there is no such order. Then you need breadth-first search or Dijkstra's algorithm.

Mind the edges. The first row and the first column have no neighbours on one side. An extra row and column of zeros often saves the special cases.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all ways | grows exponentially | $O(m + n)$ |
| Full table | $O(mn)$ | $O(mn)$ |
| Only the last row | $O(mn)$ | $O(n)$ |

Think of it when you move through a grid only to the right and down, or when you look for the largest square, plus or other shape made of equal cells.

You begin by counting ways. Then you measure the largest plus from four directions. At the end you place two equal squares that must not overlap.

=== count-grid-paths | silver | core
A grid has `m` rows and `n` columns. You start in the top left cell and want to reach the bottom right one. Each step goes one cell to the right or one cell down. Return the number of different ways.
@sig int waysToCorner(int m, int n)
@ex m = 2, n = 4 => 4
@ex m = 4, n = 4 => 20
@ex m = 1, n = 5 => 1
@lim
- `m` and `n` are between 1 and 100
- The answer is at most 2,000,000,000
@lesson
## Idea

The last step into a cell comes from above or from the left. So the number of ways to it is the sum of these two neighbours. In the first row and the first column there is only one way.

```cpp
int waysToCorner(int m, int n) {
    vector<int> dp(n, 1);                          // the first row
    for (int r = 1; r < m; r++)
        for (int c = 1; c < n; c++) dp[c] += dp[c - 1];
    return dp[n - 1];
}
```

Time $O(mn)$, memory $O(n)$.

## How one row can be enough

Before the change `dp[c]` is still the value from the row above. `dp[c - 1]` has already been renewed, so it is the left neighbour. Their sum is the new value. Older rows are never needed again.

## There is a formula

Every way has `m - 1` steps down and `n - 1` to the right. The only choice is which of the steps go down:

$$\binom{m + n - 2}{m - 1}$$

For 4 by 4 that is $\binom{6}{3} = 20$. The table is more useful all the same: it still works when some cells are blocked or have a cost, and then the formula fails.

## Why trying does not work

If you follow each way separately, you count to two billion in the largest case. The table needs at most 10,000 additions.

## Try next

Some cells are blocked. Which value do they get, and what changes in the first row? If certain cells must be visited, it becomes [[grid-paths-through-required-cells]].

=== largest-plus-of-ones | silver
A grid with `n` rows and `n` columns is full of 1s. Only the cells in the list `zeros`, given as `[row, column]`, contain 0. A plus of order `k` has a 1 in the middle and, in each of the four directions, `k - 1` more 1s in a row. A single 1 is a plus of order 1. Return the order of the largest plus, or 0 if there is no 1.
@sig int plusOrder(int n, vector<vector<int>>& zeros)
@ex n = 3, zeros = [[0,0]] => 2 :: The middle has a 1 on every side.
@ex n = 2, zeros = [[0,0]] => 1
@ex n = 1, zeros = [[0,0]] => 0
@lim
- `n` is between 1 and 500
- 1 to 5,000 different cells in `zeros`
@lesson
## Idea

A plus with a certain middle is as large as its shortest arm. So find out for each cell how many 1s in a row lead up to it, from the left, the right, above and below. The smallest of the four numbers is the order.

One pass per direction is enough, because the run length of a cell is the one of its neighbour plus 1, or 0 for a zero.

```cpp
int plusOrder(int n, vector<vector<int>>& zeros) {
    vector<vector<int>> order(n, vector<int>(n, n));
    for (auto& z : zeros) order[z[0]][z[1]] = 0;
    for (int i = 0; i < n; i++) {
        int left = 0, right = 0, up = 0, down = 0;
        for (int j = 0, k = n - 1; j < n; j++, k--) {
            order[i][j] = min(order[i][j], left = order[i][j] ? left + 1 : 0);
            order[i][k] = min(order[i][k], right = order[i][k] ? right + 1 : 0);
            order[j][i] = min(order[j][i], up = order[j][i] ? up + 1 : 0);
            order[k][i] = min(order[k][i], down = order[k][i] ? down + 1 : 0);
        }
    }
    int best = 0;
    for (auto& row : order) best = max(best, *max_element(row.begin(), row.end()));
    return best;
}
```

Four passes over the grid: $O(n^2)$. Measuring each arm anew for every cell would take $O(n^3)$.

## Why one table is enough

At first every free cell holds `n`, which is more than any arm. Each pass only makes it smaller, but never 0, because a free cell has an arm of at least 1. So "is it 0?" still tells you at any time where the zeros are.

## Divide and combine

A task in two dimensions has become four simple counting tasks in one dimension. This often works when a shape consists of straight lines.

## Try next

For squares this trick does not work. A square needs not only its edges, but everything inside. The next problem shows what helps.

=== largest-pair-of-squares | gold
You get a grid of 0 and 1. Place two squares of the same size on it. All cells below them must contain 1, and the two squares must not share a cell. A single cell is a square too. Return the largest possible side length, or 0 if there is no such pair.
@sig int twinSquares(vector<vector<int>>& grid)
@ex grid = [[1,1,1,1],[1,1,1,1]] => 2
@ex grid = [[1,1,0],[1,1,1],[0,1,1]] => 1 :: Both squares of side 2 need the middle cell.
@ex grid = [[1,0],[0,0]] => 0
@lim
- The grid has 1 to 700 rows and columns
@lesson
## Idea

**First part:** for each cell, how large is the largest square with its lower right corner here? If the cell is a 1, it depends on the three neighbours above, to the left and diagonally:

$$d = 1 + \min(\text{above}, \text{left}, \text{diagonal})$$

**Second part:** for a side length `s`, all cells with `d >= s` are possible corners. Two squares do not overlap if their corners are at least `s` rows or at least `s` columns apart. So you need only the outermost corners: the smallest and largest row, the smallest and largest column.

```cpp
int twinSquares(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), top = min(m, n);
    vector<vector<int>> d(m + 1, vector<int>(n + 1, 0));
    vector<int> minR(top + 2, m), maxR(top + 2, -1), minC(top + 2, n), maxC(top + 2, -1);
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (!grid[r][c]) continue;
            int s = d[r + 1][c + 1] = 1 + min({d[r][c + 1], d[r + 1][c], d[r][c]});
            minR[s] = min(minR[s], r); maxR[s] = max(maxR[s], r);
            minC[s] = min(minC[s], c); maxC[s] = max(maxC[s], c);
        }
    for (int s = top; s > 0; s--) {
        minR[s] = min(minR[s], minR[s + 1]); maxR[s] = max(maxR[s], maxR[s + 1]);
        minC[s] = min(minC[s], minC[s + 1]); maxC[s] = max(maxC[s], maxC[s + 1]);
        if (maxR[s] - minR[s] >= s || maxC[s] - minC[s] >= s) return s;
    }
    return 0;
}
```

Time $O(mn)$.

## Why the smallest neighbour decides

A square of side `d` consists of its corner and three overlapping squares of side `d - 1`, ending above, to the left and diagonally. If all three are there, the large one is complete. If one of them is smaller, something is missing exactly there.

## Why larger sides are carried down

A cell with `d = 5` is also a corner for side 4, 3, 2 and 1. So the outermost corners of side `s + 1` also count for side `s`. That is what the loop from large to small does. The first side that works is the largest.

## Why the outermost corners are enough

If any two corners are at least `s` rows apart, then so are the topmost and the lowest one. The same holds for columns. You never have to compare pairs.

## Looking back at this topic

| Problem | A cell holds | Combined by |
| --- | --- | --- |
| [[count-grid-paths]] | number of ways | sum |
| [[largest-plus-of-ones]] | shortest of four arms | minimum over directions |
| this one | side of the largest square | 1 plus the smallest neighbour |

## Try next

The two squares may have different sizes now, and the sum of their sides should be as large as possible. Think of a line that separates them.
