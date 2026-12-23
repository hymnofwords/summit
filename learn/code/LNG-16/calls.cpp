#include <bits/stdc++.h>
using namespace std;

long long calls = 0;

long long fibNaive(int n) {
    ++calls;
    return n < 2 ? n : fibNaive(n - 1) + fibNaive(n - 2);
}

long long fibMemo(int n, vector<long long>& memo) {
    ++calls;
    if (n < 2) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

int main() {
    cout << "| n | F(n) | calls, plain recursion | calls, with memory |\n|---:|---:|---:|---:|\n";
    for (int n : {10, 20, 30, 40}) {
        calls = 0;
        long long f = fibNaive(n);
        long long plain = calls;
        calls = 0;
        vector<long long> memo(n + 1, -1);
        fibMemo(n, memo);
        cout << "| " << n << " | " << f << " | " << plain << " | " << calls << " |\n";
    }
}
