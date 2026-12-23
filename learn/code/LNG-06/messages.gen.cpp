// LNG-06 inputs for messages: 0, 1, 2 often, and anything up to 10^9.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    cout << (rng() % 2 ? rng() % 4 : rng() % 1000000001) << "\n";
}
