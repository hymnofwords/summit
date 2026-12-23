// LNG-03.05 Wrong on purpose: getline straight after cin >> n.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        string title;
        getline(cin, title);
        cout << "title " << i << ": [" << title << "]\n";
    }
}
