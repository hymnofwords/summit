#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    getline(cin, s);
    int d = 0, v = 0, c = 0;
    for (unsigned char ch : s) {
        if (isdigit(ch)) d++;
        else if (isalpha(ch)) {
            char lo = (char)tolower(ch);
            if (string("aeiou").find(lo) != string::npos) v++;
            else c++;
        }
    }
    cout << d << ' ' << v << ' ' << c << '\n';
}
