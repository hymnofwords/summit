#include "components.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,q;std::cin>>n>>q;std::vector<int>next(n);for(int &u:next)std::cin>>u;auto f=describe(next);Jumps j(next);for(int u,v; q--;){std::cin>>u>>v;std::cout<<distance_to(f,j,u,v)<<'\n';}}
