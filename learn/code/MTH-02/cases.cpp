// Proof by cases, checked by machine: every residue class, and every group of six people.
#include <bits/stdc++.h>
using namespace std;

// [region residue-cases]
// Claim: 6 divides n*n*n - n. Every n has one of six remainders mod 6, and only the remainder matters.
void residueTable() {
    cout << "| n mod 6 | n*n*n mod 6 | n*n*n - n mod 6 |\n|---:|---:|---:|\n";
    for (int r = 0; r < 6; ++r) {
        int cube = r * r * r % 6;
        cout << "| " << r << " | " << cube << " | " << ((cube - r) % 6 + 6) % 6 << " |\n";
    }
}
// [endregion]

// [region six-people]
// Does the graph on `people` vertices (edge bits in `mask`) hold three mutual acquaintances or three strangers?
bool hasTriple(int people, int mask) {
    auto met = [&](int a, int b) {                         // bit number of the pair a < b
        int index = 0;
        for (int i = 0; i < a; ++i) index += people - 1 - i;
        index += b - a - 1;
        return (mask >> index) & 1;
    };
    for (int a = 0; a < people; ++a)
        for (int b = a + 1; b < people; ++b)
            for (int c = b + 1; c < people; ++c) {
                int s = met(a, b) + met(b, c) + met(a, c);
                if (s == 0 || s == 3) return true;
            }
    return false;
}
// [endregion]

int main() {
    residueTable();
    bool all = true;
    for (long long n = 0; n <= 1000000; ++n)
        if ((n * n * n - n) % 6 != 0) all = false;
    cout << "\nChecked n = 0 to 1000000 directly: " << (all ? "6 always divides n*n*n - n" : "a counterexample exists") << ".\n\n";
    cout << "| people | groupings tried | groupings with no club and no strangers |\n|---:|---:|---:|\n";
    for (int people : {3, 4, 5, 6}) {
        int pairs = people * (people - 1) / 2, bad = 0;
        for (int mask = 0; mask < (1 << pairs); ++mask)
            if (!hasTriple(people, mask)) ++bad;
        cout << "| " << people << " | " << (1 << pairs) << " | " << bad << " |\n";
    }
}
