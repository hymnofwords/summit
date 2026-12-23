// LNG-06.03 A switch needs a whole number or a character, not a string. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string day = "sat";
    switch (day) {
        case "sat": cout << "weekend\n"; break;
    }
}
