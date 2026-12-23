#include <iostream>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x;
        cin >> x;
        // Looks right, but x % 2 is -1 for negative odd x.
        if (x % 2 == 1) cout << x << " is odd\n";
        else cout << x << " is even\n";
    }
    return 0;
}
