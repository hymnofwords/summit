#include <bits/stdc++.h>
#include "hunter.hpp"
using namespace std;
int main() {
    auto show = [](unsigned long long s, int n) {
        string out;
        for (int r = 1; r <= n; ++r) if (s >> (r - 1) & 1) out += (out.empty() ? "" : " ") + to_string(r);
        return out.empty() ? string("none") : out;
    };
    const int n = 5;
    unsigned long long rooms = 31;
    cout << "| night | door | rooms possible before | rooms possible after the guest moves |\n|---|---|---|---|\n";
    int night = 0;
    for (int door : nightlyChecks(n)) {
        const unsigned long long next = after(rooms, door, n);
        cout << "| " << ++night << " | " << door << " | " << show(rooms, n) << " | " << show(next, n) << " |\n";
        rooms = next;
    }
    // Every start and every sequence is covered by the set. Now search for the shortest winning schedule.
    cout << "\n| rooms | our schedule | shortest possible (exhaustive search) |\n|---|---|---|\n";
    for (int size = 1; size <= 14; ++size) {
        unsigned long long s = (1ULL << size) - 1;
        for (int door : nightlyChecks(size)) s = after(s, door, size);
        if (s != 0) return 1;                                // the schedule must empty the set
        vector<int> dist(1 << size, -1);
        queue<int> todo;
        dist[(1 << size) - 1] = 0;
        todo.push((1 << size) - 1);
        while (!todo.empty()) {
            const int cur = todo.front(); todo.pop();
            for (int door = 1; door <= size; ++door) {
                const int nxt = static_cast<int>(after(cur, door, size));
                if (dist[nxt] < 0) { dist[nxt] = dist[cur] + 1; todo.push(nxt); }
            }
        }
        cout << "| " << size << " | " << nightlyChecks(size).size() << " | " << dist[0] << " |\n";
    }
}
