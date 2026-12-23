#include <bits/stdc++.h>
using namespace std;
string str(const multiset<int>& m) {
    string r = "{";
    for (int v : m) r += (r.size() > 1 ? " " : "") + to_string(v);
    return r + "}";
}
int main() {
    multiset<int> m;
    cout << "| step | call | contents afterwards | size | returned |\n|---:|---|---|---:|---|\n";
    int step = 0;
    auto row = [&](const string& call, const string& ret) {
        cout << "| " << ++step << " | `" << call << "` | " << str(m) << " | " << m.size() << " | " << ret << " |\n";
    };
    m.insert(5); row("insert(5)", "-");
    m.insert(7); row("insert(7)", "-");
    m.insert(5); row("insert(5)", "-");
    m.insert(5); row("insert(5)", "-");
    m.erase(m.find(5)); row("erase(find(5))", "-");
    size_t k = m.erase(5); row("erase(5)", to_string(k) + " removed");
    m.insert(9); m.insert(9); row("insert(9) twice", "-");
    cout << "\n";
}
