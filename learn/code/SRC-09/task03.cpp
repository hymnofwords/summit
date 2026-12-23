#include <bits/stdc++.h>
#include "meet.hpp"
using namespace std;
int main(){int n;I64 t;cin>>n>>t;vector<I64>a(n),b(n),c(n),d(n);for(auto*p:{&a,&b,&c,&d})for(auto&x:*p)cin>>x;cout<<four_lists(a,b,c,d,t)<<'\n';}