// LNG-06.06 Story: passes the three sample tests, wrong at two limits. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int age, student;
    cin >> age >> student;
    int price;
    if (age <= 12) {
        price = 600;
    } else if (age > 65) {
        price = 500;
    } else if (student == 1) {
        price = 700;
    } else {
        price = 900;
    }
    cout << price << "\n";
    // [endregion]
}
