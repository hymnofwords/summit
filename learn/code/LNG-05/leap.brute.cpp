// LNG-05.07 Check: lets the C++ calendar decide; the pattern repeats every 400 years.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long y; cin >> y;
    cout << (chrono::year{int(y % 400) + 2000}.is_leap() ? 366 : 365) << "\n";
}
