// shortestfirst: one worker, n jobs. Job i arrives at time arrive[i] and needs dur[i] time units.
// When the worker is free, it starts the waiting job with the shortest duration (ties: earlier arrival, then smaller id).
// If nothing is waiting, the worker idles until the next job arrives. Print "id finish" in the order jobs are done.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
struct Job {
    int dur, arrive, id;
};

struct LongerFirst {                           // "a goes below b": a has lower priority than b
    bool operator()(const Job& a, const Job& b) const {
        if (a.dur != b.dur) return a.dur > b.dur;
        if (a.arrive != b.arrive) return a.arrive > b.arrive;
        return a.id > b.id;
    }
};

vector<pair<int, ll>> schedule(vector<Job> jobs) {            // returns (id, finish time)
    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.arrive < b.arrive; });
    priority_queue<Job, vector<Job>, LongerFirst> waiting;   // the top is the job the worker takes next
    vector<pair<int, ll>> done;
    ll now = 0;
    size_t next = 0;
    while (done.size() < jobs.size()) {
        if (waiting.empty() && now < jobs[next].arrive) now = jobs[next].arrive;   // idle: jump ahead
        while (next < jobs.size() && jobs[next].arrive <= now) waiting.push(jobs[next++]);
        Job j = waiting.top();
        waiting.pop();
        now += j.dur;
        done.push_back({j.id, now});
    }
    return done;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<Job> jobs(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &jobs[i].arrive, &jobs[i].dur);
        jobs[i].id = i + 1;
    }
    for (auto& p : schedule(jobs)) printf("%d %lld\n", p.first, p.second);
}
