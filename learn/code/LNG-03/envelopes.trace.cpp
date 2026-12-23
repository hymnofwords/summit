// LNG-03.03 Trace: which tokens each round of the test-case loop takes.
#include <bits/stdc++.h>
using namespace std;

int main() {
    const string text = "3\n4\n50 -20 -45 30\n1\n-5\n2\n10 10\n";
    istringstream in(text);
    auto rest = [&] {
        string out;
        for (size_t i = size_t(in.tellg()); i < text.size(); i++) out += text[i] == '\n' ? "⏎" : string(1, text[i]);
        return "`" + out + "`";
    };
    int t; in >> t;
    cout << "| Round | Reads n | Reads the n changes | Balance after each change | Prints | Left for later rounds |\n|---|---:|---|---|---|---|\n";
    cout << "| before the loop | | t = " << t << " | | | " << rest() << " |\n";
    for (int tc = 1; tc <= t; tc++) {
        int n; in >> n;
        string took, balances; int balance = 0, lowest = 0;
        for (int i = 0; i < n; i++) {
            int x; in >> x;
            balance += x; lowest = min(lowest, balance);
            took += (i ? " " : "") + to_string(x);
            balances += (i ? ", " : "") + to_string(balance);
        }
        cout << "| " << tc << " | " << n << " | " << took << " | " << balances << " | " << balance << " " << lowest << " | " << rest() << " |\n";
    }
}
