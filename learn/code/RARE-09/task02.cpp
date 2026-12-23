#include "hungarian.hpp"
#include <iostream>
int main(){int n,m;std::cin>>n>>m;Matrix a(n,std::vector<I64>(m));for(auto &r:a)for(auto &x:r)std::cin>>x;auto s=maximum_assignment(a);if(s)std::cout<<s->cost<<'\n';else std::cout<<"IMPOSSIBLE\n";}
