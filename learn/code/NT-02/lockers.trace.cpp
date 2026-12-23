#include <bits/stdc++.h>
using namespace std;
// Sixteen lockers: how many times each is toggled, and which end up open.
int main() {
    int n = 16;
    vector<int> times(n + 1, 0);
    for (int s = 1; s <= n; ++s) for (int k = s; k <= n; k += s) ++times[k];
    printf("| locker | toggled by students | times | state |\n|---:|---|---:|---|\n");
    int open = 0;
    for (int k = 1; k <= n; ++k) {
        string who;
        for (int s = 1; s <= k; ++s) if (k % s == 0) who += (who.empty() ? "" : ", ") + to_string(s);
        printf("| %d | %s | %d | %s |\n", k, who.c_str(), times[k], times[k] % 2 ? "open" : "closed");
        open += times[k] % 2;
    }
    printf("\nOpen lockers: %d.\n", open);
}
