#include <bits/stdc++.h>
using namespace std;

long long ways(int n, vector<long long>& memo) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = ways(n - 1, memo) + ways(n - 2, memo);
}

int main() {
    int n;
    while (cin >> n) {
        vector<long long> memo(n + 2, -1);
        cout << ways(n, memo) << "\n";
    }
}
