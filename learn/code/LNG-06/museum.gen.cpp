// LNG-06 inputs for museum: ages near 6, 18 and 65 and anywhere from 0 to 120.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int near[] = {6, 18, 65};
    int age = rng() % 2 ? near[rng() % 3] + (int)(rng() % 3) - 1 : (int)(rng() % 121);
    cout << age << " " << rng() % 2 << " " << rng() % 7 + 1 << "\n";
}
