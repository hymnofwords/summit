#include <bits/stdc++.h>
using namespace std;
template <class T> T largest(const vector<T>& v) { T b = v[0]; for (const T& x : v) if (b < x) b = x; return b; }
template <class T, class U> auto addMixed(T a, U b) { return a + b; }
int main() {
    cout << "| call | value | T deduced as |\n|---|---|---|\n";
    cout << "| `largest(vector<int>{3, 9, 2})` | " << largest(vector<int>{3, 9, 2}) << " | " << string("int") << " |\n";
    cout << "| `largest(vector<double>{0.5, 2.5})` | " << largest(vector<double>{0.5, 2.5}) << " | " << string("double") << " |\n";
    cout << "| `largest(vector<string>{\"b\", \"z\", \"a\"})` | " << largest(vector<string>{"b", "z", "a"}) << " | std::string |\n";
    cout << "| `addMixed(1, 2.5)` | " << addMixed(1, 2.5) << " | int + double gives double |\n";
    cout << "| `addMixed(1, 2LL)` | " << addMixed(1, 2LL) << " | int + long long gives long long |\n";
    cout << "| `addMixed('a', 1)` | " << addMixed('a', 1) << " | char + int gives int |\n";
}
