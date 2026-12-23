#include "stable.hpp"
#include <iostream>
int main(){
 int n;std::cin>>n;Preferences a(n,std::vector<int>(n)),b=a;
 for(auto &row:a)for(int &x:row)std::cin>>x;
 for(auto &row:b)for(int &x:row)std::cin>>x;
 auto p=deferred(a,b),q=inverse(deferred(b,a));
 if(!stable(a,b,p)||!stable(a,b,q))return 2;
 for(int x:p)std::cout<<x<<' ';
 for(int x:q)std::cout<<x<<' ';
 std::cout<<unique_stable(a,b)<<'\n';
}
