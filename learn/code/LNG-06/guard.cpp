// LNG-06.04 Only the side that is chosen is calculated, so ? : can guard a division.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region guard]
    long long total = 120, people = 0;
    long long each = people == 0 ? 0 : total / people;   // no division when people is 0
    cout << each << "\n";
    // [endregion]
}
