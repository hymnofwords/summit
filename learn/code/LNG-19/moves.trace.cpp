#include <bits/stdc++.h>
using namespace std;
struct Heavy {
    static inline int copies = 0, moves = 0;
    vector<int> data;
    Heavy() : data(100, 1) {}
    Heavy(const Heavy& o) : data(o.data) { ++copies; }
    Heavy(Heavy&& o) noexcept : data(std::move(o.data)) { ++moves; }
    Heavy& operator=(const Heavy& o) { data = o.data; ++copies; return *this; }
    Heavy& operator=(Heavy&& o) noexcept { data = std::move(o.data); ++moves; return *this; }
};
struct SlowMove {                                    // the same, but the move constructor is not marked noexcept
    static inline int copies = 0, moves = 0;
    vector<int> data;
    SlowMove() : data(100, 1) {}
    SlowMove(const SlowMove& o) : data(o.data) { ++copies; }
    SlowMove(SlowMove&& o) : data(std::move(o.data)) { ++moves; }
};
Heavy makeOne() { Heavy h; return h; }
int main() {
    cout << "| operation | copies | moves |\n|---|---:|---:|\n";
    auto row = [&](const char* what) { cout << "| `" << what << "` | " << Heavy::copies << " | " << Heavy::moves << " |\n"; Heavy::copies = Heavy::moves = 0; };
    { Heavy a; Heavy::copies = Heavy::moves = 0; Heavy b = a;              row("Heavy b = a;"); }
    { Heavy a; Heavy::copies = Heavy::moves = 0; Heavy b = std::move(a);   row("Heavy b = std::move(a);"); }
    { Heavy a, b; Heavy::copies = Heavy::moves = 0; swap(a, b);            row("swap(a, b);"); }
    { Heavy::copies = Heavy::moves = 0; Heavy h = makeOne();               row("Heavy h = makeOne();  // return by value"); }
    { vector<Heavy> v; v.reserve(8); Heavy a; Heavy::copies = Heavy::moves = 0; v.push_back(a);  row("v.push_back(a);"); }
    { vector<Heavy> v; v.reserve(8); Heavy a; Heavy::copies = Heavy::moves = 0; v.push_back(std::move(a)); row("v.push_back(std::move(a));"); }
    { vector<Heavy> v; for (int i = 0; i < 4; ++i) v.emplace_back(); row("4 x v.emplace_back()  (the vector grows 1, 2, 4)"); }
    { vector<SlowMove> v; for (int i = 0; i < 4; ++i) v.emplace_back(); cout << "| `4 x emplace_back()`, move not noexcept | " << SlowMove::copies << " | " << SlowMove::moves << " |\n"; }
    { vector<Heavy> v(5); Heavy::copies = Heavy::moves = 0; vector<Heavy> w = v; row("vector<Heavy> w = v;  // 5 elements"); }
    { vector<Heavy> v(5); Heavy::copies = Heavy::moves = 0; vector<Heavy> w = std::move(v); row("vector<Heavy> w = std::move(v);"); }
}
