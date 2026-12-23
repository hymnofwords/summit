#include <bits/stdc++.h>
using namespace std;
int main() {
    string ops;
    cin >> ops;
    // [region snippet]
    long long size = 0, capacity = 1, copies = 0;
    for (char c : ops) {
        if (c == '+') {
            if (size == capacity) copies += size, capacity *= 2;
            ++size;
        } else if (size) {
            --size;
            if (capacity > 1 && size <= capacity / 4) copies += size, capacity /= 2;
        }
    }
    // [endregion]
    cout << copies << " " << size << " " << capacity << "\n";
}
