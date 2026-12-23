#include <iostream>
#include <numeric>
#include <string>
using namespace std;

int ds(long long x) {
    string s = to_string(x);
    int total = 0;
    for (char c : s) if (c >= '0' && c <= '9') total += (c - '0');
    return total;
}

int main() {
    int q; cin >> q;
    while (q--) {
        long long a, b; cin >> a >> b;
        cout << ds(a) << ' ' << ds(b) << ' ' << std::gcd(a, b) << '\n';
    }
}
