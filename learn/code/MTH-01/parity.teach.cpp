#include <iostream>
using namespace std;

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long x;
        cin >> x;
        cout << (x % 2 != 0 ? "odd" : "even") << "\n";
    }
    return 0;
}
