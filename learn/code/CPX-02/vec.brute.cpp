#include <bits/stdc++.h>
using namespace std;
int main() {
    string ops;
    cin >> ops;
    int* data = new int[1];
    long long size = 0, cap = 1, copies = 0;
    auto move = [&](long long c) {
        int* next = new int[c];
        for (long long i = 0; i < size; ++i) next[i] = data[i], ++copies;
        delete[] data; data = next; cap = c;
    };
    for (char op : ops) {
        if (op == '+') { if (size + 1 > cap) move(cap * 2); data[size++] = 1; }
        else if (size > 0) { --size; if (cap >= 2 && size * 4 <= cap) move(cap / 2); }
    }
    cout << copies << " " << size << " " << cap << "\n";
}
