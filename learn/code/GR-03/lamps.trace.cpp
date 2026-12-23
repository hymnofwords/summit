#include <bits/stdc++.h>
using namespace std;
// Two lamps in a 3 by 6 room with two wall cells: the light spreads one step per minute from both lamps at once.
int main() {
    vector<string> g = {"L..#..", ".#..#.", "...#.L"};
    int h = 3, w = 6;
    vector<int> dist(h * w, -1), q;
    for (int i = 0; i < h * w; ++i) if (g[i / w][i % w] == 'L') dist[i] = 0, q.push_back(i);
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    printf("The room (L lamp, # wall), rows 1 to 3 and columns 1 to 6:\n\n");
    for (auto& s : g) printf("    %s\n", s.c_str());
    printf("\n| minute | cells that light up at this minute (row,column) | cells lit so far |\n|:---:|:---|:---:|\n");
    size_t head = 0; int minute = 0; int lit = 0;
    while (head < q.size()) {
        string cells; int count = 0;
        size_t end = q.size();
        for (size_t i = head; i < end; ++i) { cells += (cells.empty() ? "" : " ") + string("(") + to_string(q[i] / w + 1) + "," + to_string(q[i] % w + 1) + ")"; ++count; }
        lit += count;
        printf("| %d | %s | %d |\n", minute, cells.c_str(), lit);
        for (; head < end; ++head) {
            int r = q[head] / w, c = q[head] % w;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || dist[nr * w + nc] != -1) continue;
                dist[nr * w + nc] = dist[q[head]] + 1; q.push_back(nr * w + nc);
            }
        }
        ++minute;
    }
    printf("\nDistance from the nearest lamp:\n\n");
    for (int r = 0; r < h; ++r) { printf("    "); for (int c = 0; c < w; ++c) { if (g[r][c] == '#') printf(" #"); else printf(" %d", dist[r * w + c]); } printf("\n"); }
    printf("\nBoth lamps were in the queue before the first step, so the wave from the left lamp and the wave from the right lamp advance together. Each open cell was queued once, by whichever wave reached it first, and the room is fully lit after %d minutes.\n", minute - 1);
}
