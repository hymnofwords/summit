#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<array<int, 3>> j(n);                     // {arrive, dur, id}
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &j[i][0], &j[i][1]);
        j[i][2] = i + 1;
    }
    sort(j.begin(), j.end());
    // [region snippet]
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;   // (dur, arrive, id), smallest on top
    ll now = 0;
    size_t nx = 0;
    for (int done = 0; done < n; ++done) {
        if (pq.empty() && now < j[nx][0]) now = j[nx][0];
        while (nx < j.size() && j[nx][0] <= now) { pq.push({j[nx][1], j[nx][0], j[nx][2]}); ++nx; }
        auto [d, a, id] = pq.top();
        pq.pop();
        (void)a;
        now += d;
        printf("%d %lld\n", id, now);
    }
    // [endregion]
}
