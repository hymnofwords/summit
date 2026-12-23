// GRD-01.05: choose the sort key, and break ties without floating point.
#include <bits/stdc++.h>
using namespace std;

struct Job { long long time, weight; };

// [region total-waiting]
// Jobs run one after another. Each job's waiting cost is the moment it finishes.
// Total of all finishing times is smallest when the shortest job goes first.
long long totalFinishTimes(const vector<long long>& durations) {
    vector<long long> d = durations;
    sort(d.begin(), d.end());
    long long clock = 0, total = 0;
    for (long long t : d) {
        clock += t;                                  // this job finishes now
        total += clock;
    }
    return total;
}
// [endregion]

// [region weighted-completion]
// Each job also has a weight (how much a minute of its waiting costs). Minimise the sum of weight * finish time.
// Order by time / weight, smallest first. To avoid fractions compare a.time * b.weight < b.time * a.weight.
long long weightedCost(vector<Job> jobs) {
    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.time * b.weight < b.time * a.weight; });
    long long clock = 0, cost = 0;
    for (const Job& j : jobs) {
        clock += j.time;
        cost += j.weight * clock;
    }
    return cost;
}
// [endregion]

// [region earliest-deadline]
// Jobs with deadlines. The lateness of a job is how long after its deadline it finishes (0 if on time).
// The largest lateness is smallest when jobs are done in order of deadline.
long long smallestWorstLateness(vector<pair<long long, long long>> jobs) {    // (time, deadline)
    sort(jobs.begin(), jobs.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
    long long clock = 0, worst = 0;
    for (auto [time, deadline] : jobs) {
        clock += time;
        worst = max(worst, clock - deadline);
    }
    return max(worst, 0LL);
}
// [endregion]

static long long costOfOrder(const vector<Job>& jobs, const vector<int>& order) {
    long long clock = 0, cost = 0;
    for (int i : order) { clock += jobs[i].time; cost += jobs[i].weight * clock; }
    return cost;
}

int main() {
    vector<long long> durations = {8, 3, 5, 2};
    cout << "durations 8 3 5 2\n\n| order | finishing times | total |\n|---|---|---:|\n";
    vector<int> idx = {0, 1, 2, 3};
    vector<pair<long long, string>> rows;
    vector<int> shortest = {3, 1, 2, 0}, given = {0, 1, 2, 3}, longest = {0, 2, 1, 3};
    for (auto [name, ord] : vector<pair<string, vector<int>>>{{"shortest first", shortest}, {"as given", given}, {"longest first", {0, 2, 1, 3}}}) {
        long long clock = 0, total = 0;
        string finish;
        for (int i : ord) { clock += durations[i]; total += clock; finish += to_string(clock) + " "; }
        cout << "| " << name << " | " << finish << "| " << total << " |\n";
    }
    assert(totalFinishTimes(durations) == 2 + 5 + 10 + 18);
    long long bestBrute = LLONG_MAX;
    sort(idx.begin(), idx.end());
    do {
        long long clock = 0, total = 0;
        for (int i : idx) { clock += durations[i]; total += clock; }
        bestBrute = min(bestBrute, total);
    } while (next_permutation(idx.begin(), idx.end()));
    cout << "\nbest over all 24 orders: " << bestBrute << "\n\n";
    assert(bestBrute == totalFinishTimes(durations));

    vector<Job> jobs = {{4, 1}, {2, 3}, {6, 2}, {3, 3}};
    cout << "jobs (time, weight): (4,1) (2,3) (6,2) (3,3)\n\n| job | time / weight |\n|---|---:|\n";
    for (auto& j : jobs) cout << "| (" << j.time << "," << j.weight << ") | " << fixed << setprecision(2) << (double)j.time / j.weight << " |\n";
    cout << "\ncost by time / weight: " << weightedCost(jobs);
    vector<Job> byTime = jobs;
    sort(byTime.begin(), byTime.end(), [](const Job& a, const Job& b) { return a.time < b.time; });
    long long clock = 0, costTime = 0;
    for (auto& j : byTime) { clock += j.time; costTime += j.weight * clock; }
    cout << ", cost by time alone: " << costTime << "\n\n";

    mt19937 rng(5);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 6;
        vector<Job> v(n);
        for (auto& j : v) j = {(long long)(1 + rng() % 9), (long long)(1 + rng() % 9)};
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        long long best = LLONG_MAX;
        do best = min(best, costOfOrder(v, order)); while (next_permutation(order.begin(), order.end()));
        assert(weightedCost(v) == best);
    }
    cout << "time/weight order equals the best of all orders on 300 random cases\n\n";

    vector<pair<long long, long long>> withDeadline = {{4, 9}, {2, 3}, {3, 5}, {5, 14}};
    cout << "jobs (time, deadline): (4,9) (2,3) (3,5) (5,14)\n\n| order by deadline | finishes at | lateness |\n|---|---:|---:|\n";
    auto sortedByDeadline = withDeadline;
    sort(sortedByDeadline.begin(), sortedByDeadline.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
    clock = 0;
    for (auto [time, deadline] : sortedByDeadline) {
        clock += time;
        cout << "| (" << time << "," << deadline << ") | " << clock << " | " << max(0LL, clock - deadline) << " |\n";
    }
    assert(smallestWorstLateness(withDeadline) == 0);
    assert(smallestWorstLateness({{5, 3}, {2, 4}}) == 3);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 6;
        vector<pair<long long, long long>> v(n);
        for (auto& p : v) p = {1 + rng() % 6, 1 + rng() % 20};
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        long long best = LLONG_MAX;
        do {
            long long c = 0, worst = 0;
            for (int i : order) { c += v[i].first; worst = max(worst, c - v[i].second); }
            best = min(best, max(worst, 0LL));
        } while (next_permutation(order.begin(), order.end()));
        assert(smallestWorstLateness(v) == best);
    }
    cout << "\nearliest deadline first equals the best of all orders on 300 random cases\n";
}
