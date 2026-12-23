// Numbers on a ring, teaching version.
// Input: n. Seat the numbers 1..n around a circle so that any two neighbours (including the last and the first)
// differ by at most 2. Among all such circles read from the seat holding 1 and written as a list starting with 1, print
// the lexicographically smallest list.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
vector<int> smallestRing(int n) {
    vector<int> ring = {1};
    for (int v = 2; v <= n; v += 2) ring.push_back(v);        // climb through the even numbers
    int top = (n % 2 == 1) ? n : n - 1;                        // the largest odd number
    for (int v = top; v >= 3; v -= 2) ring.push_back(v);       // come back down through the odd numbers
    return ring;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> r = smallestRing(n);
    for (size_t i = 0; i < r.size(); ++i) cout << r[i] << (i + 1 < r.size() ? ' ' : '\n');
}
