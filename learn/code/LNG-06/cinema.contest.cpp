// LNG-06.06 Example 1, contest version: start at the full price and lower it rule by rule.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region cinema]
    int age, student;
    cin >> age >> student;
    int price = 900;
    if (student) price = min(price, 700);
    if (age < 12) price = min(price, 600);
    if (age >= 65) price = min(price, 500);
    cout << price << "\n";
    // [endregion]
}
