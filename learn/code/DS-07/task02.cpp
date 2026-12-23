#include <bits/stdc++.h>
#include "range.hpp"
using namespace std;
int main(){int n,q;cin>>n>>q;vector<I64>a(n);for(auto&x:a)cin>>x;Fenwick f(n);f.build(a);while(q--){int op,l;I64 r;cin>>op>>l>>r;if(op==1)f.add(l,r);else cout<<f.range(l,static_cast<int>(r))<<'\n';}}