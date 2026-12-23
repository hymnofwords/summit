#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 200, p = 1 + rng() % 9;
    string s;
    for (int i = 0; i < n; ++i) s += (int)(rng() % 10) < p ? '+' : '-';
    printf("%s\n", s.c_str());
}
