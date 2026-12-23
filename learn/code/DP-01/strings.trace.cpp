#include <bits/stdc++.h>
using namespace std;
// Binary strings with no three equal bits in a row: how many end in a run of 1 and a run of 2, for lengths 1..7.
int main() {
    printf("A state is (last bit, length of the final run). By symmetry the two bits give equal counts, so the table shows one bit.\n\n");
    printf("| length | strings ending ...0 with run 1 | ... with run 2 | all valid strings of this length |\n|---:|---:|---:|---:|\n");
    long long one = 1, two = 0;                               // per bit: run 1 and run 2 at length 1
    for (int length = 1; length <= 7; ++length) {
        printf("| %d | %lld | %lld | %lld |\n", length, one, two, 2 * (one + two));
        long long nextOne = one + two;                        // switch bit: start from any string ending in the other bit
        long long nextTwo = one;                              // repeat: a run of 1 grows
        one = nextOne; two = nextTwo;
    }
    printf("\nRule: the strings that end with a new run of 1 come from the other bit's strings of any run (one + two); those that end with a run of 2 come from this bit's strings with a run of 1.\n");
    printf("Check by listing length 4: ");
    int count = 0;
    for (int mask = 0; mask < 16; ++mask) {
        bool ok = true;
        for (int i = 0; i < 2; ++i) { int a = mask >> i & 1, b = mask >> (i + 1) & 1, c = mask >> (i + 2) & 1; if (a == b && b == c) ok = false; }
        if (!ok) continue;
        ++count;
        for (int i = 3; i >= 0; --i) printf("%d", mask >> i & 1);
        printf(" ");
    }
    printf("(%d strings).\n", count);
}
