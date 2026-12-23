#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    // [region snippet]
    long long cnt = 0;
    vector<int> cur, res;
    int usedMask = 0;
    function<void()> go = [&]() {                      // std::function can call itself through its own name
        if ((int)cur.size() == n) { if (++cnt == k) res = cur; return; }
        for (int v = 1; v <= n; ++v) {
            if ((usedMask >> v & 1) || (!cur.empty() && abs(cur.back() - v) == 1)) continue;
            usedMask |= 1 << v; cur.push_back(v);
            go();
            cur.pop_back(); usedMask &= ~(1 << v);
        }
    };
    go();
    printf("%lld\n", cnt);
    if (res.empty()) puts("none");
    else for (size_t i = 0; i < res.size(); ++i) printf("%d%c", res[i], i + 1 == res.size() ? '\n' : ' ');
    // [endregion]
}
