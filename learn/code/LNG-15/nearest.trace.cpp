#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a{10, 3, 7, 5}, order{0, 1, 2, 3};
    int target = 6;
    auto d = [&](int i) { return abs(a[i] - target); };
    sort(order.begin(), order.end(), [&](int i, int j) { return d(i) != d(j) ? d(i) < d(j) : i < j; });
    cout << "| place | position | value | distance to 6 |\n|---:|---:|---:|---:|\n";
    int place = 0;
    for (int i : order) cout << "| " << ++place << " | " << i << " | " << a[i] << " | " << d(i) << " |\n";
}
