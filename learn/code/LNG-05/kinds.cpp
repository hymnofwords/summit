// LNG-05.05 In-place changes and types.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region kinds]
    int price = 10;
    price *= 1.15;                 // 11.5, cut to 11
    char letter = 'a';
    letter += 2;                   // the box stays a char
    string word = "sun";
    word += "set";
    cout << price << " " << letter << " " << word << "\n";
    // [endregion]
}
