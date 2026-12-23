#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<string> nm(n);
    vector<int> s(n);
    vector<long long> p(n);
    for (int i = 0; i < n; ++i) {
        char buf[64];
        scanf("%63s %d %lld", buf, &s[i], &p[i]);
        nm[i] = buf;
    }
    auto better = [&](int i, int j) {                  // is team i strictly ahead of team j?
        if (s[i] != s[j]) return s[i] > s[j];
        if (p[i] != p[j]) return p[i] < p[j];
        return nm[i] < nm[j];
    };
    vector<bool> done(n, false);
    for (int step = 0; step < n; ++step) {
        int best = -1;
        for (int i = 0; i < n; ++i)
            if (!done[i] && (best < 0 || better(i, best))) best = i;
        done[best] = true;
        int rank = 1;
        for (int j = 0; j < n; ++j)
            if (s[j] > s[best] || (s[j] == s[best] && p[j] < p[best])) ++rank;
        printf("%d %s %d %lld\n", rank, nm[best].c_str(), s[best], p[best]);
    }
}
