// jobs: n jobs, each takes exactly one time unit. Job i must finish by the end of slot d_i (slots are numbered 1, 2, 3, ...) and pays p_i.
// Each slot holds one job. Print the largest total pay.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// Walk through the jobs by due slot. Keep the chosen jobs' pay in a min-heap. Every chosen job is due by the current slot,
// so the heap may hold at most d jobs; when it holds more, throw out the smallest pay.
ll bestPay(vector<pair<ll, ll>> jobs) {                      // pair = (due slot, pay)
    sort(jobs.begin(), jobs.end());
    priority_queue<ll, vector<ll>, greater<ll>> chosen;
    for (auto [d, p] : jobs) {
        chosen.push(p);
        if ((ll)chosen.size() > d) chosen.pop();             // one job too many for the first d slots: drop the cheapest
    }
    ll total = 0;
    for (; !chosen.empty(); chosen.pop()) total += chosen.top();
    return total;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<ll, ll>> jobs(n);
    for (auto& [d, p] : jobs) scanf("%lld %lld", &d, &p);
    printf("%lld\n", bestPay(jobs));
}
