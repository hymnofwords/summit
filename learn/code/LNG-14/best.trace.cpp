#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a{3, 9, 2, 9};
    pair<int, int> best{a[0], 0};
    cout << "| i | candidate (a[i], -i) | best after this step |\n|---:|---|---|\n| 0 | (3, 0) | (3, 0) |\n";
    for (int i = 1; i < (int)a.size(); ++i) {
        best = max(best, {a[i], -i});
        cout << "| " << i << " | (" << a[i] << ", " << -i << ") | (" << best.first << ", " << best.second << ") |\n";
    }
}
