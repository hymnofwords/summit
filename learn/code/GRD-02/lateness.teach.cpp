// lateness: n jobs, job i needs t_i time units and is due at d_i. They run one after another from time 0 with no breaks, in an order we choose.
// Lateness of a job = max(0, finish - due). Print the smallest possible value of the largest lateness.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// Earliest due date first. Two neighbours in the order "later due, then earlier due" can be swapped without raising the worst lateness.
ll smallestWorstLateness(vector<pair<ll, ll>> jobs) {        // pair = (duration, due)
    sort(jobs.begin(), jobs.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) { return a.second < b.second; });
    ll clock = 0, worst = 0;
    for (auto [t, d] : jobs) {
        clock += t;
        worst = max(worst, clock - d);                       // negative means early; worst starts at 0, so early jobs count as 0
    }
    return worst;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<ll, ll>> jobs(n);
    for (auto& [t, d] : jobs) scanf("%lld %lld", &t, &d);
    printf("%lld\n", smallestWorstLateness(jobs));
}
