// Input: a string of + (push) and - (pop; ignored when empty). Output: elements copied, final size, final capacity.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
struct Array {
    vector<int> slot = vector<int>(1);             // capacity is slot.size()
    size_t size = 0;
    long long copies = 0;
    void resizeTo(size_t capacity) {
        vector<int> fresh(capacity);
        for (size_t i = 0; i < size; ++i) fresh[i] = slot[i], ++copies;
        slot.swap(fresh);
    }
    void push(int x) {
        if (size == slot.size()) resizeTo(2 * slot.size());
        slot[size++] = x;
    }
    void pop() {
        if (size == 0) return;
        --size;
        if (slot.size() > 1 && size <= slot.size() / 4) resizeTo(slot.size() / 2);
    }
};
// [endregion]
int main() {
    string ops;
    cin >> ops;
    Array a;
    for (char c : ops) c == '+' ? a.push(1) : a.pop();
    cout << a.copies << " " << a.size << " " << a.slot.size() << "\n";
}
