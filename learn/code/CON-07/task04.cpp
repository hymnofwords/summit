#include <bits/stdc++.h>
#include "snippets.hpp"
using namespace std;
int main(){int n,m;cin>>n>>m;vector<vector<Edge>>g(n);for(int i=0,u,v;i<m;++i){I64 w;cin>>u>>v>>w;g[u].push_back({v,w});}auto d=distances(g,0);cout<<(d[n-1]==INF?-1:d[n-1])<<'\n';}