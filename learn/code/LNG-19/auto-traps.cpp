#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a, b = {1};
    auto wrong = a.size() - b.size();
    auto right = (long long)a.size() - (long long)b.size();
    cout << "a has 0 elements, b has 1\n";
    cout << "auto wrong = a.size() - b.size();      -> " << wrong << "\n";
    cout << "auto right = (long long)a.size() - (long long)b.size();  -> " << right << "\n\n";

    vector<int> big = {2000000000, 2000000000, 2000000000};
    auto total = 0;                                         // int
    bool overflowed = false;
    for (int x : big)
        if (__builtin_add_overflow(total, x, &total)) overflowed = true;
    auto safe = 0LL;
    for (int x : big) safe += x;
    cout << "three numbers of 2000000000\n";
    cout << "auto total = 0;   int sum overflowed: " << (overflowed ? "yes" : "no") << "\n";
    cout << "auto safe = 0LL;  sum = " << safe << "\n\n";

    vector<bool> flags = {false, true};
    auto proxy = flags[0];
    bool plain = flags[0];
    flags[0] = true;
    cout << "vector<bool>: sizeof(auto x = flags[0]) = " << sizeof(proxy) << ", sizeof(bool) = " << sizeof(bool) << "\n";
    cout << "after flags[0] = true: bool copy = " << plain << ", auto copy = " << (bool)proxy << "\n";
}
