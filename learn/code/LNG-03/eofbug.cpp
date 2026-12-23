// LNG-03.04 Wrong on purpose: asks "is it over?" before trying to read.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region eofbug]
    int count = 0;
    long long total = 0, metres;
    while (!cin.eof()) {
        cin >> metres;               // the last time round, this read fails
        count++;
        total += metres;             // and the old value is added again
    }
    cout << count << " trips, " << total << " metres\n";
    // [endregion]
}
