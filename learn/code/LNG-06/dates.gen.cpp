// LNG-06 inputs for dates: valid dates, often with the same year or the same month.
#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto valid = [&](int y, int m) {
        for (;;) { int d = rng() % 31 + 1; if ((year{y} / month(m) / day(d)).ok()) return d; }
    };
    int y1 = rng() % 9999 + 1, m1 = rng() % 12 + 1;
    int y2 = rng() % 3 ? y1 : (int)(rng() % 9999 + 1);
    int m2 = y2 == y1 && rng() % 2 ? m1 : (int)(rng() % 12 + 1);
    int d1 = valid(y1, m1), d2 = y2 == y1 && m2 == m1 && rng() % 3 == 0 ? d1 : valid(y2, m2);
    cout << d1 << " " << m1 << " " << y1 << "\n" << d2 << " " << m2 << " " << y2 << "\n";
}
