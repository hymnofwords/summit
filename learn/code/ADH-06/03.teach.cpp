#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// [region solve]
struct Crate { long long weight, strength; };

// Smallest possible value of the worst strain (load above minus strength).
long long worstStrain(vector<Crate> crates) {
    // Top of the stack first: smaller weight + strength goes higher.
    sort(crates.begin(), crates.end(), [](const Crate& a, const Crate& b) {
        return a.weight + a.strength < b.weight + b.strength;
    });
    long long above = 0;                              // weight already stacked on top
    long long worst = -(1LL << 62);                   // below every possible strain
    for (const Crate& crate : crates) {
        worst = max(worst, above - crate.strength);
        above += crate.weight;
    }
    return worst;
}
// [endregion]

// [region main]
int main() {
    int n;
    cin >> n;
    vector<Crate> crates(n);
    for (Crate& crate : crates) cin >> crate.weight >> crate.strength;
    cout << worstStrain(crates) << '\n';
}
// [endregion]
