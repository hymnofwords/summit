#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Four jobs (duration, due): A (3, 6), B (2, 8), C (1, 9), D (4, 9). Earliest due date first, then every order for comparison.
int main() {
    vector<pair<ll, ll>> jobs = {{3, 6}, {2, 8}, {1, 9}, {4, 9}};
    string names = "ABCD";
    vector<int> order = {0, 1, 2, 3};
    stable_sort(order.begin(), order.end(), [&](int x, int y) { return jobs[x].second < jobs[y].second; });
    cout << "| job | duration | due | starts | finishes | lateness |\n|---|---:|---:|---:|---:|---:|\n";
    ll clock = 0, worst = 0;
    for (int i : order) {
        ll start = clock;
        clock += jobs[i].first;
        ll late = max(0LL, clock - jobs[i].second);
        worst = max(worst, late);
        cout << "| " << names[i] << " | " << jobs[i].first << " | " << jobs[i].second << " | " << start << " | " << clock << " | " << late << " |\n";
    }
    cout << "\nLargest lateness with the earliest due date first: " << worst << ".\n";
    vector<int> p = {0, 1, 2, 3};
    ll best = LLONG_MAX, bad = 0;
    do {
        ll c = 0, w = 0;
        for (int i : p) { c += jobs[i].first; w = max(w, max(0LL, c - jobs[i].second)); }
        best = min(best, w);
        bad = max(bad, w);
    } while (next_permutation(p.begin(), p.end()));
    cout << "Over all 24 orders the smallest largest-lateness is " << best << " and the biggest is " << bad << ".\n";
}
