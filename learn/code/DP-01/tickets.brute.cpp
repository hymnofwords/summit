#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> day(n);
    set<long long> travel;
    for (auto& d : day) { scanf("%lld", &d); travel.insert(d); }
    long long c1, c7, c30;
    scanf("%lld %lld %lld", &c1, &c7, &c30);
    int last = (int)day.back();
    // f[d] = cheapest way to cover all travel days from day d on, when we are standing on day d with nothing bought yet
    vector<long long> f(last + 31, 0);
    for (int d = last; d >= 1; --d) {
        if (!travel.count(d)) { f[d] = f[d + 1]; continue; }
        f[d] = min({c1 + f[d + 1], c7 + f[d + 7], c30 + f[d + 30]});   // a pass starts on the first uncovered travel day
    }
    printf("%lld\n", f[1]);
}
