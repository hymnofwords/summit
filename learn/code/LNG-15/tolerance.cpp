#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int main() {
    vector<int> a{7, 4, 1, 6, 3, 0, 5, 2};
    for (int tol : {0, 2, 3}) {
        auto b = a;
        sort(b.begin(), b.end(), [tol](int x, int y) { return x + tol < y; });
        cout << "tolerance " << tol << ":"; for (int x : b) cout << ' ' << x; cout << "\n";
    }
}
