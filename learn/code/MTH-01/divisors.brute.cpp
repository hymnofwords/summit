#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    vector<long long> d;
    for (long long i = 1; i <= n; ++i)
        if (n % i == 0) d.push_back(i);
    long long sum = 0;
    for (size_t k = 0; k < d.size(); ++k) {
        cout << d[k] << (k + 1 < d.size() ? ' ' : '\n');
        sum += d[k];
    }
    cout << d.size() << " " << sum << "\n";
    return 0;
}
