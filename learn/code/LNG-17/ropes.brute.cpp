#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long total = 0;
    while (a.size() > 1) {
        sort(a.begin(), a.end());
        long long s = a[0] + a[1];
        total += s;
        a.erase(a.begin(), a.begin() + 2);
        a.push_back(s);
    }
    cout << total << "\n";
}
