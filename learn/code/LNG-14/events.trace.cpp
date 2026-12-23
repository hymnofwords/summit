#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

int main() {
    vector<pair<int, int>> visits{{1, 5}, {5, 9}, {4, 6}};
    vector<tuple<int, int>> events;
    for (auto [enter, leave] : visits) { events.push_back({enter, +1}); events.push_back({leave, -1}); }
    sort(events.begin(), events.end());
    int now = 0, best = 0;
    cout << "| time | change | inside now | most so far |\n|---:|---:|---:|---:|\n";
    for (auto [time, change] : events) {
        now += change;
        best = max(best, now);
        cout << "| " << time << " | " << (change > 0 ? "+1" : "-1") << " | " << now << " | " << best << " |\n";
    }
}
