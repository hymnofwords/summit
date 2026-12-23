#include <bits/stdc++.h>
using namespace std;

struct Ratio {
    long long num, den;
    weak_ordering operator<=>(const Ratio& o) const { return num * o.den <=> o.num * den; }
    bool operator==(const Ratio& o) const { return num * o.den == o.num * den; }
};

int main() {
    int n;
    cin >> n;
    vector<Ratio> f(n);
    for (auto& [a, b] : f) { cin >> a >> b; if (b < 0) { a = -a; b = -b; } }
    cout << min_element(f.begin(), f.end()) - f.begin() + 1 << "\n";
}
