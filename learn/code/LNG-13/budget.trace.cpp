#include <iostream>
#include <string>
using namespace std;

int main() {
    const long long MB = 1024 * 1024;
    struct Plan { string name; long long count, each; };
    Plan plans[] = {{"10^6 int", 1'000'000, 4}, {"10^7 int", 10'000'000, 4}, {"10^7 long long", 10'000'000, 8},
                    {"5000 x 5000 int", 25'000'000, 4}, {"10^4 x 10^4 short", 100'000'000, 2},
                    {"10^4 x 10^4 int", 100'000'000, 4}, {"10^5 x 10^5 bit", 10'000'000'000LL / 8, 1}};
    cout << "| you declare | bytes | MB, rounded up | under 256 MB? |\n|---|---:|---:|---|\n";
    for (const Plan& p : plans) {
        long long bytes = p.count * p.each, mb = (bytes + MB - 1) / MB;
        cout << "| " << p.name << " | " << bytes << " | " << mb << " | " << (mb <= 256 ? "yes" : "no") << " |\n";
    }
}
