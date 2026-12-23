// DS-03.04: processing in order. A queue is the right tool whenever "who is next?" means "who has waited longest?".
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region single-till]
// One till, customers served in the order they arrive. arrive[] is non-decreasing, need[] is the time each one takes.
// Returns the time each customer finishes. The queue holds the customers who have arrived and are waiting.
vector<ll> serveInOrder(const vector<ll>& arrive, const vector<ll>& need) {
    int n = arrive.size(), next = 0;
    vector<ll> finish(n);
    queue<int> waiting;
    ll now = 0;
    for (int served = 0; served < n; ++served) {
        if (waiting.empty()) now = max(now, arrive[next]);               // the till sits idle until someone comes
        while (next < n && arrive[next] <= now) waiting.push(next++);    // everyone who has arrived joins the line
        int who = waiting.front();
        waiting.pop();
        now += need[who];
        finish[who] = now;
    }
    return finish;
}
// [endregion]

// [region round-robin]
// Round robin: each job gets at most `slice` units of time, then goes to the back of the line if it is not done.
// Returns the time each job finishes.
vector<ll> roundRobin(vector<ll> left, ll slice) {
    int n = left.size();
    vector<ll> finish(n, 0);
    queue<int> line;
    for (int i = 0; i < n; ++i) line.push(i);
    ll now = 0;
    while (!line.empty()) {
        int j = line.front();
        line.pop();
        ll run = min(slice, left[j]);
        now += run;
        left[j] -= run;
        if (left[j] > 0) line.push(j);          // not finished: back of the line
        else finish[j] = now;
    }
    return finish;
}
// [endregion]

// [region by-layers]
// Fewest steps to turn 1 into target with "add 1" and "double". The queue hands out values in order of
// the number of steps used, so the first time a value is reached is the cheapest time.
int fewestSteps(int target) {
    vector<int> steps(target + 1, -1);
    queue<int> q;
    steps[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (v == target) return steps[v];
        for (int w : {v + 1, 2 * v})
            if (w <= target && steps[w] < 0) { steps[w] = steps[v] + 1; q.push(w); }
    }
    return -1;
}
// [endregion]

// [region both-ends]
// A train that grows at both ends. 'F' puts a car at the front, 'B' at the back. A deque does both in O(1).
vector<int> buildTrain(const string& ends, const vector<int>& cars) {
    deque<int> train;
    for (size_t i = 0; i < ends.size(); ++i) {
        if (ends[i] == 'F') train.push_front(cars[i]); else train.push_back(cars[i]);
    }
    return vector<int>(train.begin(), train.end());
}
// [endregion]

int main() {
    vector<ll> arrive = {0, 1, 2, 10, 11}, need = {4, 2, 3, 1, 5};
    auto fin = serveInOrder(arrive, need);
    cout << "One till, customers in order of arrival:\n\n| customer | arrives | takes | finishes | waited |\n|---:|---:|---:|---:|---:|\n";
    for (int i = 0; i < 5; ++i)
        cout << "| " << i + 1 << " | " << arrive[i] << " | " << need[i] << " | " << fin[i] << " | " << fin[i] - need[i] - arrive[i] << " |\n";
    assert((fin == vector<ll>{4, 6, 9, 11, 16}));

    vector<ll> jobs = {5, 3, 8, 2};
    auto rr = roundRobin(jobs, 3);
    cout << "\nRound robin with slice 3 on jobs needing 5 3 8 2 units:\n\n| job | needs | finishes at |\n|---:|---:|---:|\n";
    for (int i = 0; i < 4; ++i) cout << "| " << i + 1 << " | " << jobs[i] << " | " << rr[i] << " |\n";
    assert((rr == vector<ll>{13, 6, 18, 11}));

    cout << "\nFewest steps from 1 with \"add 1\" and \"double\":\n\n| target | steps |\n|---:|---:|\n";
    for (int t : {1, 2, 3, 7, 10, 100}) cout << "| " << t << " | " << fewestSteps(t) << " |\n";
    assert(fewestSteps(7) == 4 && fewestSteps(100) == 8);

    vector<int> train = buildTrain("BBFFB", {1, 2, 3, 4, 5});
    cout << "\nTrain built with B B F F B and cars 1 2 3 4 5:";
    for (int c : train) cout << " " << c;
    cout << "\n";
    assert((train == vector<int>{4, 3, 1, 2, 5}));

    mt19937 rng(20270105);
    long long cases = 0;
    for (int it = 0; it < 4000; ++it, ++cases) {
        int n = 1 + rng() % 8;
        vector<ll> a(n), d(n);
        ll t = rng() % 4;
        for (int i = 0; i < n; ++i) { t += rng() % 5; a[i] = t; d[i] = 1 + rng() % 6; }
        auto f = serveInOrder(a, d);
        ll prev = 0;                                       // closed form: start = max(arrival, previous finish)
        for (int i = 0; i < n; ++i) { prev = max(a[i], prev) + d[i]; assert(f[i] == prev); }
        vector<ll> need2(n);
        for (auto& x : need2) x = 1 + rng() % 9;
        ll slice = 1 + rng() % 5;
        auto g = roundRobin(need2, slice);
        vector<ll> left = need2, h(n, 0);                  // second opinion: sweep over the jobs again and again
        ll now = 0;
        for (bool any = true; any;) {
            any = false;
            for (int i = 0; i < n; ++i) if (left[i] > 0) {
                ll run = min(slice, left[i]);
                now += run; left[i] -= run; any = true;
                if (left[i] == 0) h[i] = now;
            }
        }
        assert(g == h);
        int tgt = 1 + rng() % 3000;
        int bits = 31 - __builtin_clz(tgt);               // closed form: (bits) doublings plus one add per extra set bit
        assert(fewestSteps(tgt) == bits + __builtin_popcount(tgt) - 1);
        int m = rng() % 10;
        string ends;
        vector<int> cars;
        for (int i = 0; i < m; ++i) { ends += "FB"[rng() % 2]; cars.push_back(i); }
        vector<int> slow;
        for (int i = 0; i < m; ++i) slow.insert(ends[i] == 'F' ? slow.begin() : slow.end(), cars[i]);
        assert(buildTrain(ends, cars) == slow);
    }
    cout << "\nAll four helpers matched an independent method on " << cases << " random cases each.\n";
}
