#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 31);
    int n = 1 + rng() % 9, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        string name;
        int len = 1 + rng() % 3;
        for (int k = 0; k < len; ++k) name += char('a' + rng() % (mode == 0 ? 2 : 6));
        int score = mode == 0 ? (int)(rng() % 3) : mode == 1 ? (int)(rng() % 6) : (int)(rng() % 1000001);
        int pen = mode == 2 ? (int)(rng() % 1000001) : (int)(rng() % 4);
        printf("%s %d %d\n", name.c_str(), score, pen);
    }
}
