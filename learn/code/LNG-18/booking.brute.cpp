#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    vector<pair<int, int>> v;
    while (q--) {
        char op;
        scanf(" %c", &op);
        if (op == 'B') {
            int l, r;
            scanf("%d %d", &l, &r);
            bool ok = true;
            for (auto& p : v) if (p.first < r && l < p.second) ok = false;
            if (ok) v.push_back({l, r});
            printf("%d\n", ok);
        } else if (op == 'C') {
            int l;
            scanf("%d", &l);
            int found = 0;
            for (size_t i = 0; i < v.size(); ++i) if (v[i].first == l) { v.erase(v.begin() + i); found = 1; break; }
            printf("%d\n", found);
        } else {
            int t;
            scanf("%d", &t);
            bool f = false;
            for (auto& p : v) if (p.first <= t && t < p.second) { printf("%d %d\n", p.first, p.second); f = true; break; }
            if (!f) puts("-1");
        }
    }
}
