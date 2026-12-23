#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4001 + 3);
    int n = 1 + rng() % 6, k = 1 + rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        string s(1 + rng() % 4, 'a');
        for (char& c : s) c = 'a' + rng() % k;
        printf("%s%c", s.c_str(), i + 1 < n ? ' ' : '\n');
    }
}
