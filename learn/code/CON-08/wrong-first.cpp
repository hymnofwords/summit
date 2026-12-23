#include <algorithm>
#include <iostream>
int main(){
 int n;std::cin>>n;long long x;std::cin>>x;long long best=x,ending=x;
 for(int i=1;i<n;++i){std::cin>>x;ending+=x;best=std::max(best,ending);}
 std::cout<<best<<'\n';
}
