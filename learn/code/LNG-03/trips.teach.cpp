// LNG-03.04 Example 1: bike trips until the input ends: how many, how far in total, the longest.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region trips]
    long long count = 0, total = 0, longest = 0;
    long long metres;
    while (cin >> metres) {          // try to read; go in only if it worked
        count++;
        total += metres;
        if (metres > longest) longest = metres;
    }
    cout << count << " " << total << " " << longest << "\n";
    // [endregion]
}
