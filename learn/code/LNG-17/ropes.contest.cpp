#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    priority_queue<long long, vector<long long>, greater<>> pq(a.begin(), a.end());
    long long total = 0;
    while (pq.size() > 1) {
        long long x = pq.top(); pq.pop();
        long long y = pq.top(); pq.pop();
        total += x + y;
        pq.push(x + y);
    }
    cout << total << "\n";
}
