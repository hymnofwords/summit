// LNG-06 inputs for rps: two random signs.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    const char s[] = "RPS";
    cout << s[rng() % 3] << " " << s[rng() % 3] << "\n";
}
