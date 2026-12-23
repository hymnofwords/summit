#include <bits/stdc++.h>
#include "snippets.hpp"
using namespace std;
int main(){int n,m;cin>>n>>m;DSU d(n);for(int i=0,u,v;i<m;++i){cin>>u>>v;d.join(u,v);}int count=0;for(int i=0;i<n;++i)count+=d.find(i)==d.find(0);cout<<count<<'\n';}