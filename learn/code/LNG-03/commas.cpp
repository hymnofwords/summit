// LNG-03.05 Cutting at commas, and text to numbers and back.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region commas]
    stringstream line("Oslo,12,-3");
    string city, part;
    getline(line, city, ',');            // up to the first comma; the comma is thrown away
    cout << city;
    while (getline(line, part, ',')) cout << " | " << stoi(part) + 1;
    cout << "\n";

    stringstream both;
    both << 5 << ":" << 30;              // write numbers into text
    cout << both.str() << " has " << both.str().size() << " characters\n";
    cout << to_string(5) + to_string(30) << "\n";
    // [endregion]
}
