#include <bits/stdc++.h>
#include "range.hpp"
using namespace std;
int main(){int n,q;cin>>n>>q;vector<I64>a(n);for(auto&x:a)cin>>x;Fenwick f(n);f.build(a);while(q--){int op;I64 k;cin>>op>>k;if(op==1){I64 d;cin>>d;f.add(static_cast<int>(k),d);}else cout<<f.kth(k)<<'\n';}}