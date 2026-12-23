// Numbers on a ring, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<int> ring = {1};
    for (int v = 2; v <= n; v += 2) ring.push_back(v);
    for (int v = (n % 2 == 1 ? n : n - 1); v >= 3; v -= 2) ring.push_back(v);
    // [endregion]
    for (size_t i = 0; i < ring.size(); ++i) printf("%d%c", ring[i], i + 1 < ring.size() ? ' ' : '\n');
}
