#include <iostream>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x;
        cin >> x;
        if (x % 2 != 0) cout << x << " is odd\n";   // != 0 works for both signs
        else cout << x << " is even\n";
    }
    return 0;
}
