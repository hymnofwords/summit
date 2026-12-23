// LNG-06.06 Example 1: a cinema ticket. The cheapest rule is asked first, so the first match is the lowest price.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region cinema]
    int age, student;
    cin >> age >> student;
    int price;
    if (age >= 65) {
        price = 500;
    } else if (age < 12) {
        price = 600;
    } else if (student == 1) {
        price = 700;
    } else {
        price = 900;
    }
    cout << price << "\n";
    // [endregion]
}
