#include <bits/stdc++.h>
#include "meet.hpp"
using namespace std;
int main(){int n;I64 t;cin>>n>>t;vector<I64>a(n);for(auto&x:a)cin>>x;cout<<(subset_exists(a,t)?"YES":"NO")<<'\n';}