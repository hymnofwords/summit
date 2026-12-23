#include <bits/stdc++.h>
using namespace std;
// Builds the whole list of prices first, then adjusts it one rule at a time.
int main() {
    int n;
    cin >> n;
    vector<int> zone(n), hour(n);
    for (int i = 0; i < n; ++i) cin >> zone[i] >> hour[i];
    vector<long long> price(n);
    for (int i = 0; i < n; ++i) price[i] = 2 + zone[i];
    for (int i = 0; i < n; ++i) {
        bool peak = false;
        for (int h : {7, 8, 9, 16, 17, 18}) if (hour[i] == h) peak = true;
        if (peak) price[i] = price[i] + price[i] / 2;
    }
    for (int i = 3; i < n; ++i) price[i] = price[i] / 2;
    long long sum = 0;
    for (long long p : price) sum += p;
    cout << (sum > 25 ? 25 : sum) << "\n";
}
