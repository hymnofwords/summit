#include <iostream>
#include <string>
#include <string_view>
using namespace std;
using namespace std::literals::string_view_literals;

// [region view]
int countVowels(string_view sv) {
    int cnt = 0;
    for (char c : sv) {
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') cnt++;
    }
    return cnt;
}
// [endregion]

int main() {
    string owner = "algorithm";
    string_view slice = string_view(owner).substr(2, 4);  // "gori", zero copy
    cout << slice << ' ' << countVowels(slice) << ' ' << countVowels("summit"sv) << '\n';
}
