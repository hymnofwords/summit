// LNG-06.07 Trace: the strict version and the <= version on ordinary and extreme inputs.
#include <bits/stdc++.h>
using namespace std;
int main() {
    auto strict = [](long long a, long long b, long long c) {
        if ((a < b && b < c) || (c < b && b < a)) return b;
        if ((b < a && a < c) || (c < a && a < b)) return a;
        return c;
    };
    auto right = [](long long a, long long b, long long c) {
        if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
        if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
        return c;
    };
    struct T { long long a, b, c; string kind; };
    vector<T> t = {{1, 2, 3, ""}, {3, 1, 2, ""}, {7, 5, 6, ""}, {4, 4, 9, ""}, {9, 4, 4, ""}, {4, 9, 4, ""}, {5, 5, 5, ""}, {0, 0, 0, ""}};
    for (auto& x : t) x.kind = (x.a == x.b || x.b == x.c || x.a == x.c) ? (x.a == x.b && x.b == x.c ? "all equal" : "two equal") : "all different";
    cout << "| Input | Kind | Strict `<` | With `<=` |\n|---|---|---:|---:|\n";
    for (auto& x : t) {
        long long s = strict(x.a, x.b, x.c), r = right(x.a, x.b, x.c);
        cout << "| `" << x.a << " " << x.b << " " << x.c << "` | " << x.kind << " | " << s << (s != r ? " **wrong**" : "") << " | " << r << " |\n";
    }
}
