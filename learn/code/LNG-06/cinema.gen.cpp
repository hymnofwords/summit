// LNG-06 inputs for cinema: ages near 12 and 65 and anywhere from 1 to 120.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int near[] = {12, 65};
    int age = rng() % 2 ? near[rng() % 2] + (int)(rng() % 3) - 1 : (int)(rng() % 120 + 1);
    cout << age << " " << rng() % 2 << "\n";
}
