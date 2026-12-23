#include <algorithm>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

int main() {
    mt19937 rng(5);
    vector<int> a(50);
    for (int& x : a) x = (int)(rng() % 3);          // many equal values
    cout << "sorting 50 values with the rule x <= y" << endl;
    sort(a.begin(), a.end(), [](int x, int y) { return x <= y; });
    cout << "done" << endl;
}
