#include <bits/stdc++.h>
using namespace std;
// Heapsort of 4 10 3 5 1 8 7. After building the max-heap, print the array after each extraction; the sorted tail is shown after the slash.
void siftDownMax(vector<int>& a, int i, int n) {
    while (2 * i + 1 < n) {
        int c = 2 * i + 1;
        if (c + 1 < n && a[c + 1] > a[c]) ++c;
        if (a[i] >= a[c]) break;
        swap(a[i], a[c]);
        i = c;
    }
}
string show(const vector<int>& a, int heapSize) {
    string s;
    for (int i = 0; i < (int)a.size(); ++i) {
        if (i == heapSize) s += "/ ";
        s += to_string(a[i]) + " ";
    }
    if (heapSize == (int)a.size()) s += "/";
    return s;
}
int main() {
    vector<int> a = {4, 10, 3, 5, 1, 8, 7};
    int n = (int)a.size();
    cout << "| step | what happens | array (heap part / sorted part) |\n|---:|---|---|\n";
    cout << "| 0 | start | " << show(a, n) << " |\n";
    for (int i = n / 2 - 1; i >= 0; --i) siftDownMax(a, i, n);
    cout << "| 1 | build the max-heap | " << show(a, n) << " |\n";
    int step = 1;
    for (int end = n - 1; end > 0; --end) {
        swap(a[0], a[end]);
        siftDownMax(a, 0, end);
        cout << "| " << ++step << " | move the largest to place " << end << ", repair | " << show(a, end) << " |\n";
    }
}
