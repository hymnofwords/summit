#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8753 + 67);
    int n = 1 + rng() % 12, maxLen = 1 + rng() % 6;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        int len = 1 + rng() % maxLen;
        string s;
        for (int j = 0; j < len; ++j) s += (char)('a' + rng() % 3);
        printf("%s\n", s.c_str());
    }
}
