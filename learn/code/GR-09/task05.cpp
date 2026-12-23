#include "routes.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int s;std::cin>>s;auto p=knight_tour(8,8,s);if(!p){std::cout<<"NO\n";return 0;}for(int u:*p)std::cout<<u<<' ';std::cout<<'\n';}
