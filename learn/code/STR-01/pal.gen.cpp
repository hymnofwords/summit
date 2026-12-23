#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5009 + 9);
    int n = 1 + rng() % 9, k = 1 + rng() % 4;
    string s(n, 'a');
    for (char& c : s) c = 'a' + rng() % k;
    puts(s.c_str());
}
