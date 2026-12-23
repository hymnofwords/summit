#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> original(n), claimed(n);
    for (auto& x : original) cin >> x;
    for (auto& x : claimed) cin >> x;
    for (int i = 1; i < n; ++i)
        if (claimed[i] < claimed[i - 1]) { cout << "NOT SORTED " << i + 1 << "\n"; return 0; }
    for (long long v : original) {                    // count each value in both lists
        int inA = 0, inB = 0;
        for (long long x : original) inA += x == v;
        for (long long x : claimed) inB += x == v;
        if (inA != inB) { cout << "DIFFERENT NUMBERS\n"; return 0; }
    }
    for (long long v : claimed) {
        int inA = 0, inB = 0;
        for (long long x : original) inA += x == v;
        for (long long x : claimed) inB += x == v;
        if (inA != inB) { cout << "DIFFERENT NUMBERS\n"; return 0; }
    }
    cout << "OK\n";
}
