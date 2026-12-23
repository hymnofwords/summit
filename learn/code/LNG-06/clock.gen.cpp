// LNG-06 inputs for clock: any time of day, often 0, 12 or a minute below 10.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int h = rng() % 3 == 0 ? (rng() % 2 ? 0 : 12) : (int)(rng() % 24);
    int m = rng() % 2 ? (int)(rng() % 10) : (int)(rng() % 60);
    cout << h << " " << m << "\n";
}
