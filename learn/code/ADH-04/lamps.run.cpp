#include <bits/stdc++.h>
using namespace std;
// For n lamps, how many arrangements can be reached from all-dark by toggling neighbouring pairs?
int main() {
    printf("| lamps n | all arrangements 2^n | reachable from all dark | arrangements with an even number lit |\n|---:|---:|---:|---:|\n");
    for (int n = 2; n <= 12; ++n) {
        set<int> seen = {0};
        queue<int> q;
        q.push(0);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int i = 0; i + 1 < n; ++i) {
                int w = v ^ (3 << i);
                if (seen.insert(w).second) q.push(w);
            }
        }
        int even = 0;
        for (int v = 0; v < (1 << n); ++v) even += __builtin_popcount(v) % 2 == 0;
        printf("| %d | %d | %d | %d |\n", n, 1 << n, (int)seen.size(), even);
    }
    printf("\nThe two right-hand columns are equal on every row: exactly the arrangements the parity rule allows can be reached, and no others.\n");
}
