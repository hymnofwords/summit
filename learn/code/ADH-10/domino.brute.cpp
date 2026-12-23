#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int h, w;
vector<int> used;
bool fill() {
    int p = 0;
    while (p < h * w && used[p]) ++p;
    if (p == h * w) return true;
    used[p] = 1;
    for (int q : {p % w + 1 < w ? p + 1 : -1, p + w < h * w ? p + w : -1})
        if (q >= 0 && !used[q]) {
            used[q] = 1;
            bool r = fill();
            used[q] = 0;
            if (r) { used[p] = 0; return true; }
        }
    used[p] = 0;
    return false;
}
int main() {
    int a, b;
    cin >> h >> w >> a >> b;
    used.assign(h * w, 0);
    used[a] = used[b] = 1;
    cout << (fill() ? "YES" : "NO") << "\n";
}
