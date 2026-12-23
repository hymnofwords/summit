// LNG-06.02 Check: counts days since 1970 with std::chrono and compares the counts.
#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;
int main() {
    int d1, m1, y1, d2, m2, y2; cin >> d1 >> m1 >> y1 >> d2 >> m2 >> y2;
    auto t1 = sys_days{year{y1} / month(m1) / day(d1)}, t2 = sys_days{year{y2} / month(m2) / day(d2)};
    cout << (t1 < t2 ? "earlier" : t1 > t2 ? "later" : "same") << "\n";
}
