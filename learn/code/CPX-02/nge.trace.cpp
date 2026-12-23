#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Next greater element for 4 1 2 6 3 5 (positions from 1).\n\n| i | a[i] | positions popped and answered | waiting stack after (values) |\n|:---:|:---:|:---:|:---|\n");
    int a[6] = {4, 1, 2, 6, 3, 5}; vector<int> st;
    for (int i = 0; i < 6; ++i) {
        string popped, stack;
        while (!st.empty() && a[st.back()] < a[i]) popped += (popped.empty() ? "" : ", ") + to_string(st.back() + 1), st.pop_back();
        st.push_back(i);
        for (int p : st) stack += to_string(a[p]) + " ";
        stack.pop_back();
        printf("| %d | %d | %s | %s |\n", i + 1, a[i], popped.empty() ? "none" : popped.c_str(), stack.c_str());
    }
    printf("\nSix pushes and four pops in total.\n");
}
