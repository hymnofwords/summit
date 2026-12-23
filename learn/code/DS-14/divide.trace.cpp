#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Edges e0..e3: which are present while solving each half.\n\n| call | already united | then solves |\n|:---:|:---:|:---:|\n");
    printf("| [0,3] | nothing | [0,1] with e2, e3 added |\n| [0,1] | e2, e3 | [0,0] with e1 added |\n| [0,0] | e1, e2, e3 | answer without e0 |\n");
}
