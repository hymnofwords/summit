#include "hungarian.hpp"
#include <iostream>
int main(){int n,m;std::cin>>n>>m;Matrix a(n,std::vector<I64>(m));for(auto &r:a)for(auto &x:r)std::cin>>x;auto s=hungarian(a);if(!s){std::cout<<"IMPOSSIBLE\n";return 0;}std::cout<<s->cost;for(int j:s->column)std::cout<<' '<<j;std::cout<<'\n';}
