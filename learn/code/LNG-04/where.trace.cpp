// LNG-04.03 Trace: the type of the multiplication decides. The wrapped value is calculated with unsigned, which may wrap.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int rows = 50000, seats = 50000;
    int wrapped = int(unsigned(rows) * unsigned(seats));
    cout << "| Expression | Type of the multiplication | Result |\n|---|---|---:|\n";
    auto row = [](const string& e, const string& t, long long v) { cout << "| `" << e << "` | " << t << " | " << v << " |\n"; };
    static_assert(is_same_v<decltype(rows * seats), int>);
    static_assert(is_same_v<decltype((long long)rows * seats), long long>);
    static_assert(is_same_v<decltype(1LL * rows * seats), long long>);
    row("rows * seats", "`int`", wrapped);
    row("(long long)(rows * seats)", "`int`, converted too late", wrapped);
    row("(long long)rows * seats", "`long long`", (long long)rows * seats);
    row("1LL * rows * seats", "`long long`", 1LL * rows * seats);
    int half = int(unsigned(rows) * unsigned(seats));
    row("rows * seats * 1LL", "`int` first, then `long long`", half * 1LL);
}
