// Backtracking: cover the first free cell with a domino going right or down.
#include <bits/stdc++.h>
using namespace std;
int R, C;
bool fill(vector<bool>& used, int from) {
    while (from < R * C && used[from]) ++from;
    if (from == R * C) return true;
    for (int to : {(from % C + 1 < C) ? from + 1 : -1, from + C < R * C ? from + C : -1}) {
        if (to < 0 || used[to]) continue;
        used[from] = used[to] = true;
        bool ok = fill(used, from + 1);
        used[from] = used[to] = false;
        if (ok) return true;
    }
    return false;
}
int main() {
    int r1, c1, r2, c2;
    cin >> R >> C >> r1 >> c1 >> r2 >> c2;
    vector<bool> used(R * C);
    int a = (r1 - 1) * C + c1 - 1, b = (r2 - 1) * C + c2 - 1;
    used[a] = used[b] = true;
    puts(a != b && fill(used, 0) ? "YES" : "NO");
}
