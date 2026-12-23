#include <iostream>
#include "meet.hpp"
int main(){
 int n;I64 t;std::cin>>n>>t;std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
 std::cout<<subset_exists(a,t)<<' '<<subset_count(a,t)<<' '<<subset_between(a,t-2,t+2)<<'\n';
 std::cout<<four_lists(a,a,a,a,t)<<'\n';
}