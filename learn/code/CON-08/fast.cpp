#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
long long maximum_subarray(const std::vector<long long>& a) {
    long long ending=a[0],best=a[0];
    for(std::size_t i=1;i<a.size();++i) {
        ending=std::max(a[i],ending+a[i]);
        best=std::max(best,ending);
    }
    return best;
}
// [endregion]
int main(){int n;std::cin>>n;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;std::cout<<maximum_subarray(a)<<'\n';}
