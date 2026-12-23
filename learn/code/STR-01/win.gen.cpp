#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 5);
    int n = 1 + rng() % 14, m = 1 + rng() % 5, k = 1 + rng() % 3;
    string s(n, 'a'), p(m, 'a');
    for (char& c : s) c = 'a' + rng() % k;
    for (char& c : p) c = 'a' + rng() % k;
    printf("%s\n%s\n", s.c_str(), p.c_str());
}
