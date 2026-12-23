// flow: n jobs go through two machines. Job i needs a_i on machine A and then b_i on machine B (it may wait). Every job visits A first, and the jobs
// go through both machines in the same order. A machine does one job at a time. Print the smallest possible time at which the last job leaves B.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// Johnson's rule: jobs with a <= b first, by a ascending; then the jobs with a > b, by b descending.
ll smallestFinishTime(vector<pair<ll, ll>> jobs) {           // pair = (a, b)
    vector<pair<ll, ll>> front, back;
    for (auto j : jobs) (j.first <= j.second ? front : back).push_back(j);
    sort(front.begin(), front.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
    sort(back.begin(), back.end(), [](const auto& x, const auto& y) { return x.second > y.second; });
    ll endA = 0, endB = 0;
    for (auto* group : {&front, &back})
        for (auto [a, b] : *group) {
            endA += a;                                       // machine A never waits
            endB = max(endB, endA) + b;                      // machine B starts when both the job and the machine are ready
        }
    return endB;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<ll, ll>> jobs(n);
    for (auto& [a, b] : jobs) scanf("%lld %lld", &a, &b);
    printf("%lld\n", smallestFinishTime(jobs));
}
