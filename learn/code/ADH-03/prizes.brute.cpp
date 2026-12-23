#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll S, k, M;
vector<ll> cur;
bool go(ll next, ll sum) {
    if ((ll)cur.size() == k) return sum == S;
    for (ll v = next; v <= M; ++v) {
        cur.push_back(v);
        if (go(v + 1, sum + v)) return true;
        cur.pop_back();
    }
    return false;
}
int main() {
    scanf("%lld %lld %lld", &S, &k, &M);
    if (!go(1, 0)) { printf("-1\n"); return 0; }
    for (size_t i = 0; i < cur.size(); ++i) printf("%lld%c", cur[i], i + 1 < cur.size() ? ' ' : '\n');
}
