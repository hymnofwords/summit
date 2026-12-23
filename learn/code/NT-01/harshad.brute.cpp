#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    cin >> n;
    long long count = 0;
    for (long long x = 1; x <= n; ++x) {
        string s = to_string(x);
        int sum = 0;
        for (char c : s) sum += c - '0';
        if (x % sum == 0) ++count;
    }
    cout << count << "\n";
}
