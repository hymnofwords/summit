#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Card { int value, pos; };

int main() {
    vector<Card> a;
    for (int i = 0; i < 40; ++i) a.push_back({i % 2, i});      // 0 1 0 1 ..., pos = original position
    auto less = [](const Card& x, const Card& y) { return x.value < y.value; };
    vector<Card> b = a;
    sort(a.begin(), a.end(), less);
    stable_sort(b.begin(), b.end(), less);
    cout << "sort:       ";
    for (int i = 0; i < 10; ++i) cout << " " << a[i].pos;
    cout << "\nstable_sort:";
    for (int i = 0; i < 10; ++i) cout << " " << b[i].pos;
    cout << "\n";
}
