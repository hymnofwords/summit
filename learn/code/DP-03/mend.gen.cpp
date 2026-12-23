#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 11);
    int n = 1 + rng() % 7, k = 1 + rng() % 3;
    string s;
    for (int i = 0; i < n; ++i) s += char('a' + rng() % k);
    printf("%s\n", s.c_str());
}
