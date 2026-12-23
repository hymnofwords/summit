#include "hungarian.hpp"
#include <iostream>
int main(){int n,m;std::cin>>n>>m;Matrix a(n,std::vector<I64>(m));for(auto &r:a)for(I64 &x:r)std::cin>>x;auto ans=hungarian(a);if(!ans){std::cout<<"IMPOSSIBLE\n";return 0;}if(!valid_certificate(a,*ans))return 2;auto hi=maximum_assignment(a);std::cout<<ans->cost<<' '<<hi->cost<<'\n';}
