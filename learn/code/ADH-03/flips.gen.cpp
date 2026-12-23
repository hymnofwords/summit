#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 13);
    int n = 1 + rng() % 12, mode = rng() % 3;
    string s(n, '0');
    for (char& c : s) c = (rng() % (mode == 0 ? 2 : mode == 1 ? 4 : 3) == 0) ? '1' : '0';
    printf("%s\n", s.c_str());
}
