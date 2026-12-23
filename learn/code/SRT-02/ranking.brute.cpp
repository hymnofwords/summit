#include <bits/stdc++.h>
using namespace std;
struct T { string name; int s, p; bool used = false; };
bool better(const T& a, const T& b) { return a.s > b.s || (a.s == b.s && a.p < b.p); }       // strictly better on (score, penalty)
int main() {
    int n;
    cin >> n;
    vector<T> t(n);
    for (auto& x : t) cin >> x.name >> x.s >> x.p;
    for (int step = 0; step < n; ++step) {                       // pick the best unused team, n times
        int best = -1;
        for (int i = 0; i < n; ++i) {
            if (t[i].used) continue;
            if (best == -1) { best = i; continue; }
            bool first = better(t[i], t[best]);
            bool tie = !better(t[best], t[i]) && !better(t[i], t[best]);
            if (first || (tie && t[i].name < t[best].name)) best = i;
        }
        t[best].used = true;
        int rank = 1;
        for (int j = 0; j < n; ++j) rank += better(t[j], t[best]);
        cout << rank << ' ' << t[best].name << ' ' << t[best].s << ' ' << t[best].p << '\n';
    }
}
