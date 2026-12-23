#include <algorithm>
#include <iostream>
int main(){
 int n;std::cin>>n;long long x;std::cin>>x;long long best=x;
 for(int i=1;i<n;++i){std::cin>>x;best=std::max(best,x);}
 std::cout<<best<<'\n';
}
