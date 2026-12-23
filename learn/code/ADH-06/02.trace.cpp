#define NO_MAIN
#include "02.teach.cpp"
int main() {
    vector<Cell> p = tour(4, 4);
    Cell a{0, 0}, b{2, 1};
    cout << "Board 4 by 4, holes at row 1 column 1 and row 3 column 2.\n\n";
    cout << "| Tour step | Cell (row, column) | Colour | Role |\n|---|---|---|---|\n";
    vector<Domino> out;
    solve(4, 4, a, b, out);
    for (int i = 0; i < 16; ++i) {
        Cell c = p[i];
        string role = c == a ? "hole" : c == b ? "hole" : "";
        for (int k = 0; k < static_cast<int>(out.size()); ++k)
            if (out[k].first == c || out[k].second == c) role = "domino " + to_string(k + 1);
        cout << "| " << i + 1 << " | (" << c.first + 1 << ", " << c.second + 1 << ") | "
             << ((c.first + c.second) % 2 ? "dark" : "light") << " | " << role << " |\n";
    }
}
