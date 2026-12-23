// LNG-06 inputs for month: every month, years that are and are not leap years.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int special[] = {1900, 2000, 2024, 2100, 2400, 4};
    int y = rng() % 2 ? special[rng() % 6] : (int)(rng() % 9999 + 1);
    cout << rng() % 12 + 1 << " " << y << "\n";
}
