#include "components.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);std::uint64_t m,a,b,x;std::cin>>m>>a>>b>>x;auto [u,l]=brent([&](auto v){return (a*v+b)%m;},x);std::cout<<u<<' '<<l<<'\n';}
