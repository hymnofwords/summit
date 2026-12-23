#include <bits/stdc++.h>
using namespace std;

long long go(int n) { return n <= 1 ? 1 : go(n - 1) + go(n - 2); }

int main() {
    int n;
    while (cin >> n) cout << go(n) << "\n";
}
