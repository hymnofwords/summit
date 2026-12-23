#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Compare p/q with (p+1)/(q+1) for large p and q. Exactly one of them is smaller (unless p == q). Count the wrong answers of each method.
int main() {
    mt19937_64 rng(2027);
    int trials = 1000000, wrongDouble = 0, wrongLongDouble = 0, wrongCross = 0;
    for (int i = 0; i < trials; ++i) {
        ll q = 900000000 + (ll)(rng() % 100000000);
        ll p = q - 1 - (ll)(rng() % 4);                           // p just below q, so the two fractions differ by about 10^-18
        bool truth = p * (q + 1) < (p + 1) * q;                 // exact, products stay below 10^18
        bool viaDouble = (double)p / q < (double)(p + 1) / (q + 1);
        bool viaLong = (long double)p / q < (long double)(p + 1) / (q + 1);
        wrongDouble += viaDouble != truth;
        wrongLongDouble += viaLong != truth;
        wrongCross += (p * (q + 1) < (p + 1) * q) != truth;
    }
    printf("pairs tested: %d\n", trials);
    printf("wrong with double division:      %d\n", wrongDouble);
    printf("wrong with long double division: %d\n", wrongLongDouble);
    printf("wrong with cross-multiplication: %d\n", wrongCross);
}
