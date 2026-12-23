#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// roll a die with f faces up to t times; after each roll keep the value or throw it away. Best expected value
double bestExpected(int faces, int rolls) {
    double value = 0;                                  // worth of having no roll left
    for (int r = 0; r < rolls; ++r) {
        double sum = 0;
        for (int x = 1; x <= faces; ++x) sum += max<double>(x, value);   // keep x only if it beats going on
        value = sum / faces;
    }
    return value;
}
// [endregion]
int main() {
    int f, t;
    cin >> f >> t;
    cout << fixed << setprecision(9) << bestExpected(f, t) << "\n";
}
