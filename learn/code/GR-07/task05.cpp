#include "components.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n;std::cin>>n;std::vector<int>next(n);for(int &u:next)std::cin>>u;auto f=describe(next);for(int u=0;u<n;++u)std::cout<<f.depth[u]+f.length[u]<<' ';std::cout<<'\n';}
