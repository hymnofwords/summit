#include "stable.hpp"
#include <iostream>
int main(){int n;std::cin>>n;Preferences a(n,std::vector<int>(n)),b=a;for(auto &p:a)for(int &x:p)std::cin>>x;for(auto &p:b)for(int &x:p)std::cin>>x;auto m=deferred(a,b);for(int x:m)std::cout<<x<<' ';std::cout<<'\n';}
