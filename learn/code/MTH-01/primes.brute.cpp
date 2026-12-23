#include <iostream>
using namespace std;

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long n;
        cin >> n;
        if (n < 2) { cout << "none\n"; continue; }
        long long found = 0;
        for (long long d = 2; d < n; ++d)
            if (n % d == 0) { found = d; break; }
        if (found == 0) cout << "prime\n";
        else cout << "factor " << found << "\n";
    }
    return 0;
}
