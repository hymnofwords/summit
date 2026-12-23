// A run-time error that depends on the container checks being on.
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> v = {4, 8, 15};
    int i;
    cin >> i;                            // the judge's test asks for index 3
    cout << "about to read v[" << i << "]\n";
    cout << v[i] << "\n";
}
