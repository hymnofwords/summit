#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a{30, 10, 20, 10};
    vector<pair<int, int>> order;
    for (int i = 0; i < (int)a.size(); ++i) order.push_back({a[i], i});
    vector<pair<int, int>> sorted = order;
    sort(sorted.begin(), sorted.end());
    cout << "| place | pairs as built | pairs after sorting |\n|---:|---|---|\n";
    for (size_t i = 0; i < a.size(); ++i)
        cout << "| " << i + 1 << " | (" << order[i].first << ", " << order[i].second << ") | (" << sorted[i].first << ", " << sorted[i].second << ") |\n";
}
