#include "components.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;Graph g(n);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}auto c=tarjan(g);std::vector<int>a(c.count);for(int u:c.id)++a[u];for(int u:c.id)std::cout<<a[u]<<' ';std::cout<<'\n';}
