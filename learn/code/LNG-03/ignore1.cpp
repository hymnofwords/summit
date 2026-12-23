// LNG-03.05 cin.ignore() drops one character only.
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    string way = argc > 1 ? argv[1] : "one";
    istringstream in("2 \nRed Moon\n");           // note the space after the 2
    int n;
    string title;
    in >> n;
    if (way == "one") in.ignore();                 // drops the space; the line end is still there
    if (way == "all") in.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(in, title);
    cout << way << ": [" << title << "]\n";
}
