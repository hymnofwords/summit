// Brute force: breadth-first search over all numbers from n down to 1.
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    cin >> n;
    vector<int> dist(n + 1, -1);
    queue<long long> q;
    dist[n] = 0;
    q.push(n);
    while (!q.empty()) {
        long long x = q.front();
        q.pop();
        vector<long long> next = {x - 1};
        if (x % 2 == 0) next.push_back(x / 2);
        if (x % 3 == 0) next.push_back(x / 3);
        for (long long y : next)
            if (y >= 1 && dist[y] < 0) dist[y] = dist[x] + 1, q.push(y);
    }
    cout << dist[1] << "\n";
}
