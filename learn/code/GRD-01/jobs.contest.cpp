#include <bits/stdc++.h>
using namespace std;
struct Job { long long t, w; int id; };
int main() {
    int n;
    scanf("%d", &n);
    vector<Job> jobs(n);
    for (int i = 0; i < n; ++i) { scanf("%lld %lld", &jobs[i].t, &jobs[i].w); jobs[i].id = i + 1; }
    stable_sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.t * b.w < b.t * a.w; });
    long long clock = 0, cost = 0;
    for (const Job& j : jobs) { clock += j.t; cost += j.w * clock; }
    printf("%lld\n", cost);
    for (int k = 0; k < n; ++k) printf("%d%c", jobs[k].id, k + 1 < n ? ' ' : '\n');
}
