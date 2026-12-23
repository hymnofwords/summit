#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 1);
    int n = 1 + rng() % 12, k = 1 + rng() % 5;
    string s(n, 'a');
    for (char& c : s) c = 'a' + rng() % k;
    if (rng() % 3 == 0) for (char& c : s) if (rng() % 2) c = 'z' - rng() % 2;
    puts(s.c_str());
}
