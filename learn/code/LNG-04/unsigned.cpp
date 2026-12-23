// LNG-04.03: unsigned numbers have no minus, so they jump to the other end.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region unsigned]
    unsigned int three = 3, five = 5;
    cout << three - five << "\n";
    vector<int> empty;
    cout << empty.size() - 1 << "\n";
    cout << (-1 < 0u) << "\n";
    cout << ssize(empty) - 1 << "\n";
    // [endregion]
}
