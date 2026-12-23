#include <cctype>
#include <iostream>
#include <string>
using namespace std;

// [region classify]
bool isVowel(char c) {
    char lo = (char)tolower((unsigned char)c);
    return lo == 'a' || lo == 'e' || lo == 'i' || lo == 'o' || lo == 'u';
}
// [endregion]

int main() {
    string line;
    getline(cin, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    int digits = 0, vowels = 0, consonants = 0;
    for (char c : line) {
        unsigned char uc = (unsigned char)c;
        if (isdigit(uc)) digits++;
        else if (isalpha(uc)) {
            if (isVowel(c)) vowels++;
            else consonants++;
        }
    }
    cout << digits << ' ' << vowels << ' ' << consonants << '\n';
}
