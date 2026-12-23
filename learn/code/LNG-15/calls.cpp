#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;

int main() {
    mt19937 rng(1);
    for (int n : {1000, 100'000, 1'000'000}) {
        vector<int> a(n);
        iota(a.begin(), a.end(), 0);
        shuffle(a.begin(), a.end(), rng);
        long long calls = 0;
        sort(a.begin(), a.end(), [&](int x, int y) { ++calls; return x < y; });
        cout << n << " elements: " << calls << " comparisons\n";
    }
}
