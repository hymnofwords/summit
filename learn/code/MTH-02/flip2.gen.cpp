#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9973 + 7);
    int t = rng() % 4 + 1;
    printf("%d\n", t);
    while (t--) {
        int n = rng() % 12 + 1;
        int mode = rng() % 3;
        string s(n, 'H');
        for (auto& c : s) c = (mode == 0 ? rng() % 2 : mode == 1 ? rng() % 4 == 0 : rng() % 4 != 0) ? 'T' : 'H';
        puts(s.c_str());
    }
}
