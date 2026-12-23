#include "components.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;Graph g(n);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}auto c=kosaraju(g);std::vector<int>a(c.count,n);for(int u=0;u<n;++u)a[c.id[u]]=std::min(a[c.id[u]],u);for(int u=0;u<n;++u)std::cout<<a[c.id[u]]<<' ';std::cout<<'\n';}
