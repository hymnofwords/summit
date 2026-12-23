#include "stable.hpp"
#include <iostream>
int main(){int n;std::cin>>n;Preferences a(n,std::vector<int>(n)),b=a;for(auto &p:a)for(int &x:p)std::cin>>x;for(auto &p:b)for(int &x:p)std::cin>>x;std::vector<int>m(n);for(int &x:m)std::cin>>x;std::cout<<(stable(a,b,m)?"YES":"NO")<<'\n';}
