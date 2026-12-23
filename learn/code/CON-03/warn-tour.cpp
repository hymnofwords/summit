// Eight small mistakes. Each one compiles, and each one earns a warning with the right flags.
#include <bits/stdc++.h>
using namespace std;

int average(const vector<int>& a) {
    int total = 0;
    for (int i = 0; i < a.size(); ++i)         // 1: signed against unsigned
        total += a[i];
    if (total = 0)                             // 2: assignment instead of ==
        return 0;
    return total / a.size();                   // 3: int divided by an unsigned size
}

int pick(int k) {
    int result;                                // 4: maybe never set
    if (k > 0) result = k * 2;
    return result;
}

int sign(int x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
}                                              // 5: no return on the path x == 0

int main() {
    vector<int> a = {3, 4, 5};
    int unused = 7;                            // 6: never used
    int n = a.size();
    for (int n = 0; n < 2; ++n)                // 7: hides the n above
        cout << n << " ";
    long long big = 3000000000LL;
    int small = big;                           // 8: loses digits
    cout << average(a) << " " << pick(1) << " " << sign(5) << " " << small << " " << n << "\n";
}
