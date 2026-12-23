#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, c;
    scanf("%d %d", &n, &c);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    int best = -1;
    for (int l = 0; l < n; ++l)
        for (int r = l; r < n; ++r) {
            set<int> seen(a.begin() + l, a.begin() + r + 1);       // collect the flavours of this stretch
            if ((int)seen.size() == c && (best < 0 || r - l + 1 < best)) best = r - l + 1;
        }
    printf("%d\n", best);
}
