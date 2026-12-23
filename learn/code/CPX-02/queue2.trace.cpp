#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A queue made of two stacks. Stacks are written bottom to top.\n\n| operation | in | out | moves so far |\n|:---|:---|:---|:---:|\n");
    vector<int> in, out; int moves = 0;
    auto show = [&](const vector<int>& v) { string s; for (int x : v) s += to_string(x) + " "; if (s.empty()) return string("-"); s.pop_back(); return s; };
    auto row = [&](const string& op) { printf("| %s | %s | %s | %d |\n", op.c_str(), show(in).c_str(), show(out).c_str(), moves); };
    auto add = [&](int x) { in.push_back(x); row("add " + to_string(x)); };
    auto rem = [&]() { if (out.empty()) while (!in.empty()) out.push_back(in.back()), in.pop_back(), ++moves; int x = out.back(); out.pop_back(); row("remove, gives " + to_string(x)); };
    add(1); add(2); add(3); rem(); add(4); rem(); rem(); rem();
    printf("\nFour elements, four moves: each element is carried across once.\n");
}
