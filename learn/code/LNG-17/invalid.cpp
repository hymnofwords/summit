#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> v = {1, 2, 3};
    auto it = v.begin();                        // points at the first element
    for (int i = 0; i < 100; ++i) v.push_back(i);   // the buffer moves: it now points at freed memory
    cout << "using the old iterator\n" << flush;
    cout << *it << "\n";
}
