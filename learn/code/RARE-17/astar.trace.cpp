#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> grid{"1911", "11#1", "9111"};
    int rows = 3, cols = 4;
    auto h = [&](int cell) { return rows - 1 - cell / cols + cols - 1 - cell % cols; };
    vector<int> best(rows * cols, 1000);
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> open;
    best[0] = 0;
    open.push({h(0), 0, 0});
    int step = 0;
    cout << "Grid rows 1911, 11#1, 9111. Cells are (row, column).\n\n| step | cell | g | h | f |\n|:---:|:---:|:---:|:---:|:---:|\n";
    while (!open.empty()) {
        auto [f, g, cell] = open.top();
        open.pop();
        if (g > best[cell]) continue;
        int r = cell / cols, c = cell % cols;
        cout << "| " << ++step << " | (" << r << ", " << c << ") | " << g << " | " << h(cell) << " | " << f << " |\n";
        if (cell == rows * cols - 1) break;
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == '#') continue;
            int to = nr * cols + nc, next = g + grid[nr][nc] - '0';
            if (next < best[to]) best[to] = next, open.push({next + h(to), next, to});
        }
    }
}
