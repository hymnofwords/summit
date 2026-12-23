#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int y, m, d;
        scanf("%d %d %d", &y, &m, &d);
        int cy = 1900, cm = 1, cd = 1, wd = 0, doy = 1;   // walk the calendar one day at a time
        while (!(cy == y && cm == m && cd == d)) {
            int dim = 31;
            if (cm == 4 || cm == 6 || cm == 9 || cm == 11) dim = 30;
            if (cm == 2) dim = (cy % 400 == 0 || (cy % 4 == 0 && cy % 100 != 0)) ? 29 : 28;
            ++cd, ++doy;
            if (cd > dim) { cd = 1; ++cm; }
            if (cm > 12) { cm = 1; ++cy; doy = 1; }
            wd = (wd + 1) % 7;
        }
        const char* nm[7] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
        printf("%s %d\n", nm[wd], doy);
    }
}
