#include <bits/stdc++.h>
using namespace std;
int main() {
    long long x;
    int n;
    cin >> x >> n;
    vector<pair<long long, long long>> jar(n);
    for (auto& [a, b] : jar) cin >> a >> b;
    // p before q when q(p(x)) >= p(q(x)), that is b_p (a_q - 1) >= b_q (a_p - 1).
    ranges::sort(jar, [](auto& p, auto& q) { return p.second * (q.first - 1) > q.second * (p.first - 1); });
    for (auto [a, b] : jar) x = a * x + b;
    cout << x << '\n';
}
