// LNG-04.02 Example 1: a water plant doubles its area every day. After how many days is the pond covered?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region pond]
    long long area, pond;
    cin >> area >> pond;
    int days = 0;
    while (area < pond) {
        area = area * 2;
        days++;
    }
    cout << days << "\n";
    // [endregion]
}
