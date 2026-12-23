#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000093 + 212);
    int w = 1 + rng() % 3, total = 1;
    for (int i = 0; i < w; ++i) total *= 10;
    int f = rng() % (rng() % 2 ? 12 : total / 2 + 1);
    auto word = [&](int x) { string s(w, '0'); for (int i = w - 1; i >= 0; --i) { s[i] = '0' + x % 10; x /= 10; } return s; };
    printf("%d %s %d\n", w, word(rng() % total).c_str(), f);
    for (int i = 0; i < f; ++i) printf("%s\n", word(rng() % total).c_str());
}
