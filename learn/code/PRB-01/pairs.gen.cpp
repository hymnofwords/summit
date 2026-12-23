#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 7, a = 1 + rng() % 4;
    string s;
    for (int i = 0; i < n; ++i) s += char('A' + rng() % a);
    printf("%s\n", s.c_str());
}
