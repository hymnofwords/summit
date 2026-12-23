#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    long long s = 0;
    while (n--) {
        unsigned long long x;
        cin >> x;
        for (int b = 0; b < 64; ++b) s += (x >> b) & 1;
    }
    cout << s << "\n";
}
