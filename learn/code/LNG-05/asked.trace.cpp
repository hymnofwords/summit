// LNG-05.07 Trace: which questions are asked at all.
#include <bits/stdc++.h>
using namespace std;

string asked;
bool ask(string name, bool answer) {
    asked += (asked.empty() ? "" : ", ") + name;
    return answer;
}

int main() {
    cout << "| Condition | Asked | Result |\n|---|---|---|\n" << boolalpha;
    auto row = [&](string text, bool result) { cout << "| " << text << " | " << asked << " | " << result << " |\n"; asked = ""; };
    row("no `&&` yes", ask("first", false) && ask("second", true));
    row("yes `&&` no", ask("first", true) && ask("second", false));
    row("yes `\\|\\|` no", ask("first", true) || ask("second", false));
    row("no `\\|\\|` yes", ask("first", false) || ask("second", true));
    row("no `&&` yes `\\|\\|` yes", (ask("first", false) && ask("second", true)) || ask("third", true));
}
