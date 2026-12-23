#include <iostream>
using namespace std;

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long x;
        cin >> x;
        long long y = x < 0 ? -x : x;      // parity of -x equals parity of x
        bool odd = false;
        while (y > 0) { y -= 1; odd = !odd; }
        cout << (odd ? "odd" : "even") << "\n";
    }
    return 0;
}
