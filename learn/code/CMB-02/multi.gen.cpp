#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int len = 1 + rng() % 9, a = 1 + rng() % 5;
    string s;
    for (int i = 0; i < len; ++i) s += char('A' + rng() % a);
    printf("%s\n", s.c_str());
}
