#include "hall.hpp"
#include <iostream>
int main(){int l,r,m,k;std::cin>>l>>r>>m;Graph g(l);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}std::cin>>k;std::vector<int>s(k);for(int &u:s)std::cin>>u;std::cout<<(valid_bottleneck(g,r,s)?"YES":"NO")<<'\n';}
