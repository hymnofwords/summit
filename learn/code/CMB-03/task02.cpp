#include <bits/stdc++.h>
#include "generation.hpp"
using namespace std;
int main(){int n;cin>>n;vector<int>p(n);for(int&x:p)cin>>x;cout<<rank_permutation(p)<<'\n';}