#include <algorithm>
#include <iostream>
int main(){
 int n;std::cin>>n;long long best=0,ending=0,x;
 while(n--){std::cin>>x;ending=std::max(0LL,ending+x);best=std::max(best,ending);}
 std::cout<<best<<'\n';
}
