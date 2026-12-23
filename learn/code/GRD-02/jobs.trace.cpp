#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Unit jobs (due slot, pay): the heap holds the pay of the jobs we keep so far; it may hold at most d jobs when we reach due slot d.
int main() {
    vector<pair<ll, ll>> jobs = {{2, 40}, {1, 15}, {2, 10}, {3, 30}, {1, 20}, {3, 5}};
    sort(jobs.begin(), jobs.end());
    multiset<ll> heap;
    cout << "| job (due, pay) | heap after adding it | allowed size | too many? | removed | heap after |\n|---|---|---:|---|---:|---|\n";
    auto show = [&]() { string s = "{"; bool f = true; for (ll x : heap) { s += (f ? "" : ", ") + to_string(x); f = false; } return s + "}"; };
    for (auto [d, p] : jobs) {
        heap.insert(p);
        string added = show();
        string removed = "-";
        bool many = (ll)heap.size() > d;
        if (many) { removed = to_string(*heap.begin()); heap.erase(heap.begin()); }
        cout << "| (" << d << ", " << p << ") | " << added << " | " << d << " | " << (many ? "yes" : "no") << " | " << removed << " | " << show() << " |\n";
    }
    ll total = 0;
    for (ll x : heap) total += x;
    cout << "\nTotal pay of the kept jobs: " << total << ".\n";
}
