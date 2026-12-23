#include "components.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;std::vector<I64>w(n);for(auto &x:w)std::cin>>x;Graph g(n);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}std::cout<<max_collect(g,w)<<'\n';}
