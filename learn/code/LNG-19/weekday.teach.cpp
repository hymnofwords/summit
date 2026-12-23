// weekday: q dates "y m d" (years 1900..2100, all valid). For each print the weekday name and the day of the year.
// 1 January 1900 was a Monday.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
constexpr bool isLeap(int y) { return y % 4 == 0 && (y % 100 != 0 || y % 400 == 0); }

constexpr int daysIn(int y, int m) {                   // m from 1 to 12
    constexpr int len[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return len[m - 1] + (m == 2 && isLeap(y) ? 1 : 0);
}

constexpr int FIRST = 1900, LAST = 2100;
// Days from 1 January 1900 to 1 January of each year, built once, while the program is compiled.
constexpr auto yearStart = [] {
    array<int, LAST - FIRST + 2> t{};
    for (int y = FIRST; y <= LAST; ++y) t[y - FIRST + 1] = t[y - FIRST] + (isLeap(y) ? 366 : 365);
    return t;
}();
static_assert(yearStart[1] == 365, "1900 is not a leap year");
static_assert(yearStart[4] == 4 * 365 && yearStart[5] == 4 * 365 + 366, "1904 is the first leap year");

constexpr int dayOfYear(int y, int m, int d) {
    int doy = d;
    for (int i = 1; i < m; ++i) doy += daysIn(y, i);
    return doy;
}
constexpr int weekdayOf(int y, int m, int d) {          // 0 = Monday
    return (yearStart[y - FIRST] + dayOfYear(y, m, d) - 1) % 7;
}
static_assert(weekdayOf(1900, 1, 1) == 0, "Monday");
static_assert(weekdayOf(2000, 2, 29) == 1, "a Tuesday");
static_assert(dayOfYear(2000, 12, 31) == 366, "leap year");
// [endregion]

int main() {
    static const char* names[7] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    int q;
    scanf("%d", &q);
    while (q--) {
        int y, m, d;
        scanf("%d %d %d", &y, &m, &d);
        printf("%s %d\n", names[weekdayOf(y, m, d)], dayOfYear(y, m, d));
    }
}
