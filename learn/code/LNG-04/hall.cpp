// LNG-04.03: the result goes into a long long, and it is wrong before it arrives.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region hall]
    int rows, seats;
    cin >> rows >> seats;
    long long total = rows * seats;
    cout << total << "\n";
    // [endregion]
}
