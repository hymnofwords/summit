#include <iostream>
#include "search.hpp"
int main(){
 int l,r,c,n;std::cin>>l>>r>>c>>n;
 std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
 auto f=[c](I64 x){return (x-c)*(x-c);};
 auto g=[c](double x){return (x-c)*(x-c);};
 std::cout<<discrete_convex_min(l,r,f)<<' '<<ternary_integer(l,r,f)<<' '
 <<std::llround(ternary_real(l,r,g))<<' '<<std::llround(golden(l,r,g))<<' '<<absolute_cost(a)<<'\n';
}