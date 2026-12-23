#include <bits/stdc++.h>
using namespace std;

int digitSum(long long n) {
    if (n < 10) return (int)n;
    return (int)(n % 10) + digitSum(n / 10);
}

int main() {
    long long n;
    while (cin >> n) cout << digitSum(n) << "\n";
}
