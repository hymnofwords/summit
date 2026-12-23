#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    vector<long long> small, big;
    for (long long i = 1; i * i <= n; ++i) {
        if (n % i != 0) continue;
        small.push_back(i);
        if (i != n / i) big.push_back(n / i);
    }
    reverse(big.begin(), big.end());
    small.insert(small.end(), big.begin(), big.end());
    long long sum = 0;
    for (size_t k = 0; k < small.size(); ++k) {
        cout << small[k] << (k + 1 < small.size() ? ' ' : '\n');
        sum += small[k];
    }
    cout << small.size() << " " << sum << "\n";
    return 0;
}
