#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long s;
    cin >> n >> s;
    vector<int> item(n);
    for (int& x : item) cin >> x;
    int count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sum = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) sum += item[i];
        count += sum == s;
    }
    cout << count << "\n";
}
