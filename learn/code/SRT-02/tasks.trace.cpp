#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Tasks A(3, 9), B(1, 4), C(2, 12), D(4, 6) as (duration, deadline). Each earns deadline - finishing time. Compare shortest-first with every order.
int main() {
    vector<pair<ll, ll>> t = {{3, 9}, {1, 4}, {2, 12}, {4, 6}};
    vector<int> id = {0, 1, 2, 3};
    sort(id.begin(), id.end(), [&](int a, int b) { return t[a].first < t[b].first; });
    cout << "| order | task | duration | finishes at | deadline | earns | total so far |\n|---:|---|---:|---:|---:|---:|---:|\n";
    ll time = 0, total = 0;
    for (int k = 0; k < 4; ++k) {
        int i = id[k];
        time += t[i].first;
        ll earn = t[i].second - time;
        total += earn;
        cout << "| " << k + 1 << " | " << char('A' + i) << " | " << t[i].first << " | " << time << " | " << t[i].second << " | " << earn << " | " << total << " |\n";
    }
    vector<int> p = {0, 1, 2, 3};
    ll best = LLONG_MIN, worst = LLONG_MAX;
    do {
        ll tm = 0, s = 0;
        for (int i : p) { tm += t[i].first; s += t[i].second - tm; }
        best = max(best, s);
        worst = min(worst, s);
    } while (next_permutation(p.begin(), p.end()));
    cout << "\nOut of all 24 orders the best total is " << best << " and the worst is " << worst << ".\n";
}
