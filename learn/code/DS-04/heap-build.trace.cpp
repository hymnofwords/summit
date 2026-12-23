#include <bits/stdc++.h>
using namespace std;
// Build a min-heap from 9 6 8 2 4 1 7 3 5, sinking the non-leaves from place 4 back to place 1. Print the array after each sink.
int swaps = 0;
void siftDown(vector<int>& h, int i, int n) {
    while (2 * i <= n) {
        int c = 2 * i;
        if (c + 1 <= n && h[c + 1] < h[c]) ++c;
        if (h[i] <= h[c]) break;
        swap(h[i], h[c]);
        ++swaps;
        i = c;
    }
}
string show(const vector<int>& h) {
    string s;
    for (size_t i = 1; i < h.size(); ++i) s += to_string(h[i]) + (i + 1 < h.size() ? " " : "");
    return s;
}
int main() {
    vector<int> h = {0, 9, 6, 8, 2, 4, 1, 7, 3, 5};
    int n = 9;
    cout << "| step | sink place | array after the sink | swaps so far |\n|---:|---:|---|---:|\n";
    cout << "| 0 | start | " << show(h) << " | 0 |\n";
    int step = 0;
    for (int i = n / 2; i >= 1; --i) {
        siftDown(h, i, n);
        cout << "| " << ++step << " | " << i << " | " << show(h) << " | " << swaps << " |\n";
    }
}
