#include <bits/stdc++.h>
using namespace std;

long long sumTo(int n) {
    if (n == 0) return 0;
    return n + sumTo(n - 1);
}

int main() {
    int n;
    cin >> n;
    cout << sumTo(n) << endl;
}
