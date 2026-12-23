// LNG-06.02 Example 1: a museum ticket, as a tree of questions.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region museum]
    int age, student, day;
    cin >> age >> student >> day;
    bool weekend = day >= 6;           // 6 is Saturday, 7 is Sunday
    int price;
    if (age < 6) {
        price = 0;
    } else if (age < 18) {
        price = 4;
    } else {                           // adults: three kinds
        if (student == 1) {
            if (weekend) {
                price = 7;
            } else {
                price = 5;
            }
        } else if (age >= 65) {
            price = 7;
        } else {
            if (weekend) {
                price = 13;
            } else {
                price = 10;
            }
        }
    }
    cout << price << "\n";
    // [endregion]
}
