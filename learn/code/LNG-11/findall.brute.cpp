#include <iostream>
#include <string>
using namespace std;

int main() {
    string t, p; cin >> t >> p;
    int n = (int)t.size(), m = (int)p.size();
    bool any = false;
    for (int i = 0; i + m <= n; i++) {
        if (t.substr(i, m) == p) {
            if (any) cout << ' ';
            cout << i;
            any = true;
        }
    }
    if (!any) cout << -1;
    cout << '\n';
}
