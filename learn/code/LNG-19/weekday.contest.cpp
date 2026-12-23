#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    // [region snippet]
    auto leap = [](int y) { return y % 4 == 0 && (y % 100 != 0 || y % 400 == 0); };
    static const char* names[7] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    int len[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    while (q--) {
        int y, m, d;
        scanf("%d %d %d", &y, &m, &d);
        int days = 0;
        for (int i = 1900; i < y; ++i) days += leap(i) ? 366 : 365;
        int doy = d;
        for (int i = 1; i < m; ++i) doy += len[i - 1] + (i == 2 && leap(y));
        printf("%s %d\n", names[(days + doy - 1) % 7], doy);
    }
    // [endregion]
}
