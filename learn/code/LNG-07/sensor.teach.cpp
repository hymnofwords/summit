#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long total = 0;
    int safeCount = 0, low = 0, high = 0;
    bool anyZero = false, allSafe = true;
    for (int i = 0; i < n; ++i) {
        int value;
        cin >> value;  // Always consume one reading.
        total += value;
        if (i == 0 || value < low) low = value;
        if (i == 0 || value > high) high = value;
        bool safe = 0 <= value && value <= 10;
        if (safe) ++safeCount;
        anyZero = anyZero || value == 0;
        allSafe = allSafe && safe;
    }
    cout << safeCount << ' ' << total << ' ';
    if (n == 0) cout << "EMPTY";
    else cout << low << ' ' << high;
    cout << ' ' << anyZero << ' ' << allSafe << '\n';
}
