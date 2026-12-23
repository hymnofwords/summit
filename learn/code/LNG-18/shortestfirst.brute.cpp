#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> arr(n), dur(n);
    vector<char> done(n, 0);
    for (int i = 0; i < n; ++i) scanf("%d %d", &arr[i], &dur[i]);
    ll now = 0;
    for (int step = 0; step < n; ++step) {
        int best = -1;
        for (int i = 0; i < n; ++i) {
            if (done[i] || arr[i] > now) continue;
            if (best < 0 || make_tuple(dur[i], arr[i], i) < make_tuple(dur[best], arr[best], best)) best = i;
        }
        if (best < 0) {                              // idle until the next arrival
            int t = INT_MAX;
            for (int i = 0; i < n; ++i) if (!done[i]) t = min(t, arr[i]);
            now = t;
            --step;
            continue;
        }
        done[best] = 1;
        now += dur[best];
        printf("%d %lld\n", best + 1, now);
    }
}
