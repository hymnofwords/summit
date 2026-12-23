#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        long long n; cin >> n;
        long long count = 0;
        for (long long i = n; i >= 1; i = i / 2)
            for (long long j = 1; j <= i; j = j + 1) count = count + 1;
        cout << count << "\n";
    }
}
