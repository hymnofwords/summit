#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h);
    char buffer[64];
    for (auto& row : g) { scanf("%s", buffer); row = buffer; }
    int best = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            for (int s = 1; r + s <= h && c + s <= w; ++s) {
                bool ok = true;
                for (int i = r; i < r + s; ++i) for (int j = c; j < c + s; ++j) if (g[i][j] == '#') ok = false;
                if (ok) best = max(best, s);
            }
    printf("%d\n", best);
}
