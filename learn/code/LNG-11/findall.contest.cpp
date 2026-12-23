#include <iostream>
#include <string>
using namespace std;

int main() {
    string t, p;
    cin >> t >> p;
    bool any = false;
    for (size_t pos = t.find(p); pos != string::npos; pos = t.find(p, pos + 1)) {
        if (any) cout << ' ';
        cout << pos;
        any = true;
    }
    if (!any) cout << -1;
    cout << '\n';
}
