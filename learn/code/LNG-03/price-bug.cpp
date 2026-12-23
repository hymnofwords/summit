// LNG-03.07 Wrong on purpose: cents turned into a double, and cents printed without padding.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long c;
    while (cin >> c) {
        ostringstream viaDouble;
        viaDouble << fixed << setprecision(2) << c / 100.0;
        cout << "double: " << viaDouble.str() << "   no padding: " << c / 100 << "." << c % 100 << "\n";
    }
}
