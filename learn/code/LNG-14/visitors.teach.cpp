#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<tuple<int, int>> events;
    while (n--) {
        int enter, leave;
        cin >> enter >> leave;
        events.push_back({enter, +1});
        events.push_back({leave, -1});
    }
    sort(events.begin(), events.end());
    int now = 0, best = 0;
    for (auto [time, change] : events) { now += change; best = max(best, now); }
    cout << best << "\n";
}
