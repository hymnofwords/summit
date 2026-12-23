// Different method: push the probability forward step by step and add up P(still inside).
#include <cstdio>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> out(n);
    for (auto& doors : out) {
        int d;
        std::cin >> d;
        doors.resize(d);
        for (int& t : doors) std::cin >> t;
    }
    std::vector<double> now(n, 0), next(n, 0);
    now[0] = 1;
    double total = 0, inside = n == 1 ? 0 : 1;
    int steps = 0;
    while (inside > 1e-13 && steps < 200000) {
        total += inside;  // P(T > steps)
        next.assign(n, 0);
        double still = 0;
        for (int s = 0; s + 1 < n; ++s) {
            if (now[s] == 0) continue;
            if (out[s].empty()) {  // stuck for ever
                next[s] += now[s];
                still += now[s];
                continue;
            }
            for (int t : out[s]) {
                double share = now[s] / static_cast<double>(out[s].size());
                next[t] += share;
                if (t != n - 1) still += share;
            }
        }
        now = next;
        inside = still;
        ++steps;
    }
    std::printf("%.9f\n", inside > 1e-9 ? -1.0 : total);
}
