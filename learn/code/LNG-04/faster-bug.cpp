// LNG-04.06: the same comparison with decimals.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        double m1, s1, m2, s2;
        cin >> m1 >> s1 >> m2 >> s2;
        double first = m1 / s1, second = m2 / s2;
        cout << (first > second ? "FIRST" : first < second ? "SECOND" : "SAME") << "\n";
    }
}
