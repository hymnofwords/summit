#include <bits/stdc++.h>
using namespace std;
// Flood fill on a 5 by 6 grid: scan the cells, and every unfilled water cell starts a new lake.
int main() {
    vector<string> g = {"..#...", "..#.#.", "###.#.", ".#..#.", ".##..."};
    int h = 5, w = 6; const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    printf("the grid ('.' is water, '#' is rock):\n\n");
    for (auto& row : g) printf("    %s\n", row.c_str());
    printf("\n| lake | first cell found by the scan (row, column) | cells | area |\n|:---:|:---:|:---|---:|\n");
    vector<string> out = g; char letter = 'A'; int total = 0, biggest = 0;
    for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) if (g[r][c] == '.') {
        vector<pair<int, int>> st = {{r, c}}, cells; g[r][c] = '*';
        while (!st.empty()) { auto [cr, cc] = st.back(); st.pop_back(); cells.push_back({cr, cc}); out[cr][cc] = letter;
            for (int d = 0; d < 4; ++d) { int nr = cr + DR[d], nc = cc + DC[d]; if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] != '.') continue; g[nr][nc] = '*'; st.push_back({nr, nc}); } }
        sort(cells.begin(), cells.end()); string txt;
        for (auto [a, b] : cells) txt += (txt.empty() ? "" : " ") + string("(") + to_string(a) + "," + to_string(b) + ")";
        printf("| %c | (%d, %d) | %s | %d |\n", letter, r, c, txt.c_str(), (int)cells.size()); total += (int)cells.size(); biggest = max(biggest, (int)cells.size()); ++letter;
    }
    printf("\nThe grid with every lake marked by its letter:\n\n"); for (auto& row : out) printf("    %s\n", row.c_str());
    printf("\n%d water cells in %d lakes. The largest has area %d.\n", total, letter - 'A', biggest);
}
