// LNG-06.03 Check: asks std::chrono for the last day of the month.
#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;
int main() {
    int m, y; cin >> m >> y;
    cout << unsigned((year{y} / month(m) / last).day()) << "\n";
}
