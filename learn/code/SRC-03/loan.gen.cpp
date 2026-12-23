#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = 1 + rng() % 5;
    cout << t << "\n";
    for (int i = 0; i < t; i++) {
        long long v = 1 + rng() % (rng() % 2 ? 100 : 1000000);
        int pc = rng() % 4 == 0 ? 0 : (int)(rng() % 501);        // 0.00% to 5.00% a month
        int m = 1 + rng() % (rng() % 2 ? 12 : 360);
        cout << v << ' ' << pc / 100 << '.' << setw(2) << setfill('0') << pc % 100 << ' ' << m << "\n";
    }
}
