// LNG-06.02 Example 1, contest version: the same tree, flattened into one chain with &&.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region museum]
    int age, student, day;
    cin >> age >> student >> day;
    bool weekend = day >= 6;
    int price;
    if (age < 6) price = 0;
    else if (age < 18) price = 4;
    else if (student && weekend) price = 7;
    else if (student) price = 5;
    else if (age >= 65) price = 7;
    else if (weekend) price = 13;
    else price = 10;
    cout << price << "\n";
    // [endregion]
}
