#include <bits/stdc++.h>
#include "mono.hpp"
using namespace std;
int main(){int n,k;cin>>n>>k;vector<I64>a(n);for(auto&x:a)cin>>x;cout<<max_jump_score(a,k)<<'\n';}