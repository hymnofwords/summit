// smith: n jobs on one machine, job i takes t[i] minutes and has weight w[i]. The jobs run one after another in a chosen order.
// The cost of an order is the sum over all jobs of w[i] * (finishing time of job i). Print the smallest possible cost.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
struct Job {
    ll t, w;
};

// Exchange argument: two neighbours x then y cost  w_x*(T + t_x) + w_y*(T + t_x + t_y).  Swapped they cost  w_y*(T + t_y) + w_x*(T + t_y + t_x).
// The difference is t_x*w_y - t_y*w_x, so x goes first exactly when t_x * w_y < t_y * w_x, which is t_x / w_x < t_y / w_y without any division.
bool goesFirst(const Job& x, const Job& y) { return x.t * y.w < y.t * x.w; }

ll bestCost(vector<Job> jobs) {
    sort(jobs.begin(), jobs.end(), goesFirst);
    ll time = 0, cost = 0;
    for (const Job& j : jobs) {
        time += j.t;                                          // finishing time of this job
        cost += j.w * time;
    }
    return cost;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<Job> jobs(n);
    for (auto& j : jobs) scanf("%lld %lld", &j.t, &j.w);
    printf("%lld\n", bestCost(jobs));
}
