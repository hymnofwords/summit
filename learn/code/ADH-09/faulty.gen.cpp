#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 19);
    int n = 1 + rng() % (rng() % 5 == 0 ? 500 : 30), pct = rng() % 3 == 0 ? 90 : rng() % 2 ? 40 : 5;
    string s(n, '0');
    for (char& c : s) if ((int)(rng() % 100) < pct) c = '1';
    printf("%d %s\n", n, s.c_str());
}
