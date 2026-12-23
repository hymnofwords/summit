#include <bits/stdc++.h>
using namespace std;

int countSubsets(const vector<int>& item, int i, long long left) {
    if (i == (int)item.size()) return left == 0;
    return countSubsets(item, i + 1, left) + countSubsets(item, i + 1, left - item[i]);
}

int main() {
    int n;
    long long s;
    cin >> n >> s;
    vector<int> item(n);
    for (int& x : item) cin >> x;
    cout << countSubsets(item, 0, s) << "\n";
}
